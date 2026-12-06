#include <tamtypes.h>
#include <string.h>

#include <ultra64.h>
#include <PR/abi.h>
#include <PR/sptask.h>

#include "sistema/sistema_ps2.h"

/* Microcodigo de audio de la N64 (aspMain, primera version de la ABI de libaudio) ejecutado en
 * el EE. La DMEM se guarda con las muestras en el orden nativo: lo que se carga de la RAM son o
 * muestras que este mismo codigo guardo, o bytes ADPCM, o tablas ya convertidas al cargar el
 * banco de sonidos.
 *
 * Los bucles de cada comando tienen un camino rapido para el caso normal, en el que el bufer entero
 * cabe en la DMEM sin dar la vuelta: punteros directos, filtros desenrollados y, en el mezclador,
 * ganancias fijas mientras las rampas de volumen no se mueven. Si un bufer da la vuelta se usa el
 * camino general, que enmascara cada acceso como el RSP. Los dos dan las mismas muestras. */

#define BYTES_DMEM      8192
#define MASCARA_DMEM    (BYTES_DMEM - 1)
#define BASE_DMEM       0x5C0
#define ENTRADAS_TABLA  128
#define MAX_INTERCALADO 512

/* Tabla de interpolacion de 4 puntos del remuestreo (64 fases); viene de los datos del
 * microcodigo y se copia al paquete al construirlo. */
extern u8 _tablaremuestreoSegmentRomStart[];

typedef struct {
    s32 valor;
    s32 objetivo;
    s32 paso;
} Rampa;

/* Los bufers empiezan dentro de la DMEM (el desplazamiento se enmascara) pero los bucles avanzan
 * hasta la cantidad del comando, que es de 16 bits: en el RSP las direcciones dan la vuelta dentro
 * de la DMEM y aqui seguirian por la memoria que hay detras. El margen recoge esos excesos (un
 * evento con un tiempo fuera de rango hace que la libreria pida bloques de varios KB). */
#define MARGEN_DMEM     0x10000
static u8 dmem[BYTES_DMEM + MARGEN_DMEM] __attribute__((aligned(16)));
static s16 tabla_remuestreo[64 * 4];
static int tabla_cargada;
#ifdef GE_DEBUG
static int avisado_exceso;
#endif

static struct {
    u32 segmentos[16];
    u16 entrada;
    u16 salida;
    u16 cantidad;
    u16 seco_derecha;
    u16 humedo_izquierda;
    u16 humedo_derecha;
    s16 volumen[2];
    s16 objetivo[2];
    s32 velocidad[2];
    s16 seco;
    s16 humedo;
    u32 bucle;
    s16 libro[ENTRADAS_TABLA];
} abi;

static inline s32 saturar16(s32 v)
{
    if (v < -32768) {
        return -32768;
    }
    if (v > 32767) {
        return 32767;
    }
    return v;
}

static inline s16 *muestra(u32 desplazamiento)
{
    return (s16 *) (dmem + (desplazamiento & (BYTES_DMEM - 2)));
}

/* Un bufer de `bytes` que empieza en `desplazamiento` (ya enmascarado) cabe sin dar la vuelta. */
static inline int cabe(u32 desplazamiento, u32 bytes)
{
    return desplazamiento + bytes <= BYTES_DMEM;
}

static inline u32 alinear(u32 v, u32 a)
{
    return (v + a - 1) & ~(a - 1);
}

static inline void *direccion(u32 segmentada)
{
    return (void *) (abi.segmentos[(segmentada >> 24) & 0xF] + (segmentada & 0x00FFFFFF));
}

#if defined(GE_DEV) && defined(_EE)
static void autoprueba_mmi(void);
#endif

static void cargar_tabla(void)
{
    u8 crudo[sizeof(tabla_remuestreo)];
    u32 i;

    osPiRawStartDma(OS_READ, (u32) _tablaremuestreoSegmentRomStart, crudo, sizeof(crudo));
    for (i = 0; i < 64 * 4; i++) {
        tabla_remuestreo[i] = (s16) ((crudo[i * 2] << 8) | crudo[i * 2 + 1]);
    }
    tabla_cargada = 1;
#if defined(GE_DEV) && defined(_EE)
    autoprueba_mmi();
#endif
}

/* Suma de x[k] * y[n - 1 - k] (producto con la segunda serie invertida). */
static inline s32 producto_invertido(u32 n, const s16 *x, const s16 *y)
{
    s32 acumulado = 0;

    y += n;
    while (n-- > 0) {
        acumulado += (s32) *(x++) * (s32) *(--y);
    }
    return acumulado;
}

/* Ocho salidas de un filtro con dos muestras anteriores (l1, l2) y la entrada c[] pasada por los
 * coeficientes k[] en orden inverso: lo comparten el ADPCM (desplazamiento 11, entrada << 11) y el
 * filtro de polos (desplazamiento 14, entrada * ganancia). */
#define SUMA_FILTRO(i, base)                                                                          \
    ((base) + a[i] * l1 + b[i] * l2 + ((i) > 0 ? k[0] * c[(i) - 1] : 0) + ((i) > 1 ? k[1] * c[(i) - 2] : 0) + \
     ((i) > 2 ? k[2] * c[(i) - 3] : 0) + ((i) > 3 ? k[3] * c[(i) - 4] : 0) + ((i) > 4 ? k[4] * c[(i) - 5] : 0) + \
     ((i) > 5 ? k[5] * c[(i) - 6] : 0) + ((i) > 6 ? k[6] * c[(i) - 7] : 0))

static inline void ocho_adpcm(const s16 *a, const s16 *b, const s16 *k, const s32 *c, s32 l1, s32 l2, s16 *d)
{
    d[0] = (s16) saturar16(SUMA_FILTRO(0, c[0] << 11) >> 11);
    d[1] = (s16) saturar16(SUMA_FILTRO(1, c[1] << 11) >> 11);
    d[2] = (s16) saturar16(SUMA_FILTRO(2, c[2] << 11) >> 11);
    d[3] = (s16) saturar16(SUMA_FILTRO(3, c[3] << 11) >> 11);
    d[4] = (s16) saturar16(SUMA_FILTRO(4, c[4] << 11) >> 11);
    d[5] = (s16) saturar16(SUMA_FILTRO(5, c[5] << 11) >> 11);
    d[6] = (s16) saturar16(SUMA_FILTRO(6, c[6] << 11) >> 11);
    d[7] = (s16) saturar16(SUMA_FILTRO(7, c[7] << 11) >> 11);
}

static inline void ocho_polos(const s16 *a, const s16 *b, const s16 *k, const s32 *c, s32 g, s32 l1, s32 l2, s16 *d)
{
    d[0] = (s16) saturar16(SUMA_FILTRO(0, c[0] * g) >> 14);
    d[1] = (s16) saturar16(SUMA_FILTRO(1, c[1] * g) >> 14);
    d[2] = (s16) saturar16(SUMA_FILTRO(2, c[2] * g) >> 14);
    d[3] = (s16) saturar16(SUMA_FILTRO(3, c[3] * g) >> 14);
    d[4] = (s16) saturar16(SUMA_FILTRO(4, c[4] * g) >> 14);
    d[5] = (s16) saturar16(SUMA_FILTRO(5, c[5] * g) >> 14);
    d[6] = (s16) saturar16(SUMA_FILTRO(6, c[6] * g) >> 14);
    d[7] = (s16) saturar16(SUMA_FILTRO(7, c[7] * g) >> 14);
}

static void adpcm(u32 marcas, u32 estado)
{
    s16 ultimo[16];
    u32 cuenta = alinear(abi.cantidad, 32);
    u32 salida = abi.salida;
    u32 entrada = abi.entrada;
    u32 i;

    if (marcas & A_INIT) {
        memset(ultimo, 0, sizeof(ultimo));
    } else {
        memcpy(ultimo, (marcas & A_LOOP) ? (void *) abi.bucle : direccion(estado), sizeof(ultimo));
    }
    if (cabe(salida & (BYTES_DMEM - 2), 32 + cuenta) && cabe(entrada & MASCARA_DMEM, (cuenta / 32) * 9)) {
        const u8 *e = dmem + (entrada & MASCARA_DMEM);
        s16 *o = muestra(salida);
        u32 cuadros = cuenta / 32;

        memcpy(o, ultimo, sizeof(ultimo));
        o += 16;
        while (cuadros-- > 0) {
            u32 codigo = *e++;
            u32 escala = codigo >> 4;
            u32 derecha = escala < 12 ? 12 - escala : 0;
            const s16 *libro1 = &abi.libro[(codigo & 0xF) << 4];
            const s16 *libro2 = libro1 + 8;
            s32 c[16];

            for (i = 0; i < 8; i++) {
                u32 b = e[i];

                c[i * 2] = (s16) ((b & 0xF0) << 8) >> derecha;
                c[i * 2 + 1] = (s16) ((b & 0x0F) << 12) >> derecha;
            }
            e += 8;
            ocho_adpcm(libro1, libro2, libro2, c, o[-2], o[-1], o);
            ocho_adpcm(libro1, libro2, libro2, c + 8, o[6], o[7], o + 8);
            o += 16;
        }
        memcpy(direccion(estado), o - 16, sizeof(ultimo));
        return;
    }
    for (i = 0; i < 16; i++, salida += 2) {
        *muestra(salida) = ultimo[i];
    }
    while (cuenta != 0) {
        u8 codigo = dmem[entrada++ & MASCARA_DMEM];
        u32 escala = codigo >> 4;
        u32 derecha = escala < 12 ? 12 - escala : 0;
        const s16 *libro1 = &abi.libro[(codigo & 0xF) << 4];
        const s16 *libro2 = libro1 + 8;
        s16 cuadro[16];
        int mitad;

        for (i = 0; i < 8; i++) {
            u8 b = dmem[entrada++ & MASCARA_DMEM];

            cuadro[i * 2] = (s16) ((s16) ((b & 0xF0) << 8) >> derecha);
            cuadro[i * 2 + 1] = (s16) ((s16) ((b & 0x0F) << 12) >> derecha);
        }
        for (mitad = 0; mitad < 2; mitad++) {
            const s16 *origen = cuadro + mitad * 8;
            s16 l1 = mitad == 0 ? ultimo[14] : ultimo[6];
            s16 l2 = mitad == 0 ? ultimo[15] : ultimo[7];
            s16 *destino = ultimo + mitad * 8;

            for (i = 0; i < 8; i++) {
                s32 acumulado = (s32) origen[i] << 11;

                acumulado += libro1[i] * l1 + libro2[i] * l2 + producto_invertido(i, libro2, origen);
                destino[i] = (s16) saturar16(acumulado >> 11);
            }
        }
        for (i = 0; i < 16; i++, salida += 2) {
            *muestra(salida) = ultimo[i];
        }
        cuenta -= 32;
    }
    memcpy(direccion(estado), ultimo, sizeof(ultimo));
}

static void remuestrear(u32 marcas, u32 tono, u32 estado)
{
    s16 *guardado = (s16 *) direccion(estado);
    u32 cuenta = alinear(abi.cantidad, 16) >> 1;
    u32 posicion = (abi.entrada >> 1) - 4;
    u32 posicion_salida = abi.salida >> 1;
    u32 acumulado_tono;
    u32 k;

    if (marcas & A_INIT) {
        for (k = 0; k < 4; k++) {
            *muestra((posicion + k) * 2) = 0;
        }
        acumulado_tono = 0;
    } else {
        for (k = 0; k < 4; k++) {
            *muestra((posicion + k) * 2) = guardado[k];
        }
        acumulado_tono = (u16) guardado[4];
    }
    if (cuenta > 0) {
        u64 avance = ((u64) acumulado_tono + (u64) (cuenta - 1) * tono) >> 16;

        if ((u64) posicion * 2 + (avance + 4) * 2 <= BYTES_DMEM && (u64) posicion_salida * 2 + cuenta * 2 <= BYTES_DMEM) {
            const s16 *e = (const s16 *) dmem + posicion;
            s16 *o = (s16 *) dmem + posicion_salida;
            s16 *fin = o + cuenta;

            while (o < fin) {
                const s16 *t = &tabla_remuestreo[(acumulado_tono & 0xFC00) >> 8];

                *o++ = (s16) saturar16((e[0] * t[0] + e[1] * t[1] + e[2] * t[2] + e[3] * t[3]) >> 15);
                acumulado_tono += tono;
                e += acumulado_tono >> 16;
                acumulado_tono &= 0xFFFF;
            }
            posicion = (u32) (e - (const s16 *) dmem);
            cuenta = 0;
        }
    }
    while (cuenta-- > 0) {
        const s16 *t = &tabla_remuestreo[(acumulado_tono & 0xFC00) >> 8];
        s32 suma = *muestra(posicion * 2) * t[0] + *muestra((posicion + 1) * 2) * t[1] +
                   *muestra((posicion + 2) * 2) * t[2] + *muestra((posicion + 3) * 2) * t[3];

        *muestra(posicion_salida * 2) = (s16) saturar16(suma >> 15);
        posicion_salida++;
        acumulado_tono += tono;
        posicion += acumulado_tono >> 16;
        acumulado_tono &= 0xFFFF;
    }
    for (k = 0; k < 4; k++) {
        guardado[k] = *muestra((posicion + k) * 2);
    }
    guardado[4] = (s16) acumulado_tono;
}

static inline s16 paso_rampa(Rampa *r)
{
    int alcanzado;

    r->valor += r->paso;
    alcanzado = (r->paso <= 0) ? (r->valor <= r->objetivo) : (r->valor >= r->objetivo);
    if (alcanzado) {
        r->valor = r->objetivo;
        r->paso = 0;
    }
    return (s16) (r->valor >> 16);
}

/* (volumen * nivel + 0x4000) >> 15 con dos s16 solo puede pasar de 32767 por arriba. */
static inline s32 ganancia(s32 volumen, s32 nivel)
{
    s32 g = (volumen * nivel + 0x4000) >> 15;

    return g > 32767 ? 32767 : g;
}

/* s[i] = sat16(s[i] + ((m[i] * g) >> 15)) para i < n. */
static void sumar_escalado_c(s16 *s, const s16 *m, s32 g, u32 n)
{
    u32 i;

    for (i = 0; i < n; i++) {
        s[i] = (s16) saturar16(s[i] + ((m[i] * g) >> 15));
    }
}

#ifdef _EE
/* Lo mismo con las instrucciones multimedia del EE, de 8 en 8 (n multiplo de 8 y los dos bufers
 * alineados a 16 bytes). PMULTH deja los productos pares en el destino y los impares en HI/LO
 * (PMFHL.UW); |m * g| < 2^30 con g entre -32767 y 32767, asi que cada producto desplazado cabe en
 * 16 bits y PINTEH los vuelve a intercalar en orden antes de la suma con saturacion (PADDSH). */
static void sumar_escalado(s16 *s, const s16 *m, s32 g, u32 n)
{
    s32 restantes = (s32) n;

    __asm__ __volatile__(
        ".set push\n"
        ".set noreorder\n"
        "pcpyh    $8, %3\n"
        "pcpyld   $8, $8, $8\n"
        "1:\n"
        "lq       $9, 0(%1)\n"
        "lq       $12, 0(%0)\n"
        "pmulth   $10, $9, $8\n"
        "pmfhl.uw $11\n"
        "psraw    $10, $10, 15\n"
        "psraw    $11, $11, 15\n"
        "pinteh   $10, $11, $10\n"
        "paddsh   $12, $12, $10\n"
        "sq       $12, 0(%0)\n"
        "addiu    %2, %2, -8\n"
        "addiu    %1, %1, 16\n"
        "bgtz     %2, 1b\n"
        "addiu    %0, %0, 16\n"
        ".set pop\n"
        : "+r"(s), "+r"(m), "+r"(restantes)
        : "r"(g)
        : "$8", "$9", "$10", "$11", "$12", "hi", "lo", "memory");
}
#else
#define sumar_escalado sumar_escalado_c
#endif

#if defined(GE_DEV) && defined(_EE)
/* Comprueba en la consola (o el emulador) que la version MMI da lo mismo que la de C. */
static void autoprueba_mmi(void)
{
    static s16 a[256] __attribute__((aligned(16)));
    static s16 b[256] __attribute__((aligned(16)));
    static s16 m[256] __attribute__((aligned(16)));
    u32 semilla = 0x1234567u;
    int fallos = 0;
    int prueba;

    for (prueba = 0; prueba < 256; prueba++) {
        u32 n = 8 * (1 + prueba % 32);
        s32 g;
        u32 i;

        for (i = 0; i < 256; i++) {
            semilla = semilla * 1103515245u + 12345u;
            a[i] = b[i] = (s16) (semilla >> 9);
            semilla = semilla * 1103515245u + 12345u;
            m[i] = (prueba % 5 == 0) ? ((i & 1) ? -32768 : 32767) : (s16) (semilla >> 9);
        }
        semilla = semilla * 1103515245u + 12345u;
        g = (prueba % 7 == 0) ? ((prueba & 8) ? 32767 : -32767) : (s16) (semilla >> 9);
        if (g == -32768) {
            g = -32767;
        }
        sumar_escalado(a, m, g, n);
        sumar_escalado_c(b, m, g, n);
        if (memcmp(a, b, sizeof(a)) != 0) {
            fallos++;
        }
    }
    registrar("audio: autoprueba MMI %s (%d de 256 distintas)", fallos ? "FALLO" : "bien", fallos);
}
#endif

static inline int alineado16(const void *p)
{
    return ((u32) p & 15) == 0;
}

static inline int separados(const s16 *a, const s16 *b, u32 n)
{
    return a + n <= b || b + n <= a;
}

/* Suma con saturacion de una muestra escalada a cada salida, con las ganancias fijas. Si los
 * bufers estan alineados y no se pisan, cada salida se procesa entera con MMI (con la entrada
 * y las salidas separadas el orden no cambia el resultado). */
static void mezclar_fijo(s16 **salidas, u32 n, const s16 *entrada, u32 desde, u32 hasta, const s32 *g)
{
    s16 *s0 = salidas[0];
    s16 *s1 = salidas[1];
    s32 g0 = g[0];
    s32 g1 = g[1];
    u32 cantidad = hasta - desde;
    u32 i;
    u32 j;
    int rapido = alineado16(entrada + desde);

    for (i = 0; i < n && rapido; i++) {
        rapido = alineado16(salidas[i] + desde) && separados(salidas[i] + desde, entrada + desde, cantidad);
        for (j = 0; j < i && rapido; j++) {
            rapido = separados(salidas[i] + desde, salidas[j] + desde, cantidad);
        }
    }
    if (rapido) {
        for (i = 0; i < n; i++) {
            sumar_escalado(salidas[i] + desde, entrada + desde, g[i], cantidad);
        }
        return;
    }
    if (n == 2) {
        for (i = desde; i < hasta; i++) {
            s32 m = entrada[i];

            s0[i] = (s16) saturar16(s0[i] + ((m * g0) >> 15));
            s1[i] = (s16) saturar16(s1[i] + ((m * g1) >> 15));
        }
    } else {
        s16 *s2 = salidas[2];
        s16 *s3 = salidas[3];
        s32 g2 = g[2];
        s32 g3 = g[3];

        for (i = desde; i < hasta; i++) {
            s32 m = entrada[i];

            s0[i] = (s16) saturar16(s0[i] + ((m * g0) >> 15));
            s1[i] = (s16) saturar16(s1[i] + ((m * g1) >> 15));
            s2[i] = (s16) saturar16(s2[i] + ((m * g2) >> 15));
            s3[i] = (s16) saturar16(s3[i] + ((m * g3) >> 15));
        }
    }
}

/* Mezclador con envolvente exponencial: reparte la entrada en las salidas seca y humeda de
 * cada lado. El estado (40 s16) guarda las rampas entre llamadas. */
static void mezclador_envolvente(u32 marcas, u32 estado)
{
    s16 *guardado = (s16 *) direccion(estado);
    const s16 *entrada = muestra(abi.entrada);
    s16 *salidas[4];
    u32 n = (marcas & A_AUX) ? 4 : 2;
    Rampa rampas[2];
    s32 secuencia[2];
    s32 velocidad[2];
    s32 seco = abi.seco;
    s32 humedo = abi.humedo;
    u32 posicion = 0;
    u32 total = alinear(abi.cantidad, 16) >> 1;
    int k;

    salidas[0] = muestra(abi.salida);
    salidas[1] = muestra(abi.seco_derecha);
    salidas[2] = muestra(abi.humedo_izquierda);
    salidas[3] = muestra(abi.humedo_derecha);
    if (marcas & A_INIT) {
        for (k = 0; k < 2; k++) {
            rampas[k].valor = (s32) abi.volumen[k] << 16;
            rampas[k].objetivo = (s32) abi.objetivo[k] << 16;
            velocidad[k] = abi.velocidad[k];
            secuencia[k] = (s32) abi.volumen[k] * abi.velocidad[k];
        }
    } else {
        humedo = guardado[0];
        seco = guardado[2];
        memcpy(&rampas[0].objetivo, &guardado[4], 4);
        memcpy(&rampas[1].objetivo, &guardado[6], 4);
        memcpy(&velocidad[0], &guardado[8], 4);
        memcpy(&velocidad[1], &guardado[10], 4);
        memcpy(&secuencia[0], &guardado[12], 4);
        memcpy(&secuencia[1], &guardado[14], 4);
        memcpy(&rampas[0].valor, &guardado[16], 4);
        memcpy(&rampas[1].valor, &guardado[18], 4);
    }
    rampas[0].paso = rampas[0].objetivo - rampas[0].valor;
    rampas[1].paso = rampas[1].objetivo - rampas[1].valor;

    while (posicion < total) {
        u32 x;

        if (rampas[0].paso == 0 && rampas[1].paso == 0) {
            /* Rampas quietas: el primer paso a lo sumo lleva el valor al objetivo y despues ya no
             * cambia, asi que el resto del bufer usa las mismas ganancias. */
            s32 izquierda = paso_rampa(&rampas[0]);
            s32 derecha = paso_rampa(&rampas[1]);
            s32 g[4];

            g[0] = ganancia(izquierda, seco);
            g[1] = ganancia(derecha, seco);
            g[2] = ganancia(izquierda, humedo);
            g[3] = ganancia(derecha, humedo);
            mezclar_fijo(salidas, n, entrada, posicion, total, g);
            break;
        }
        for (k = 0; k < 2; k++) {
            if (rampas[k].paso != 0) {
                secuencia[k] = (s32) (((s64) secuencia[k] * (s64) velocidad[k]) >> 16);
                rampas[k].paso = (secuencia[k] - rampas[k].valor) >> 3;
            }
        }
        for (x = 0; x < 8; x++, posicion++) {
            s32 izquierda = paso_rampa(&rampas[0]);
            s32 derecha = paso_rampa(&rampas[1]);
            s32 m = entrada[posicion];
            s32 g0 = ganancia(izquierda, seco);
            s32 g1 = ganancia(derecha, seco);

            salidas[0][posicion] = (s16) saturar16(salidas[0][posicion] + ((m * g0) >> 15));
            salidas[1][posicion] = (s16) saturar16(salidas[1][posicion] + ((m * g1) >> 15));
            if (n == 4) {
                s32 g2 = ganancia(izquierda, humedo);
                s32 g3 = ganancia(derecha, humedo);

                salidas[2][posicion] = (s16) saturar16(salidas[2][posicion] + ((m * g2) >> 15));
                salidas[3][posicion] = (s16) saturar16(salidas[3][posicion] + ((m * g3) >> 15));
            }
        }
    }

    guardado[0] = (s16) humedo;
    guardado[2] = (s16) seco;
    memcpy(&guardado[4], &rampas[0].objetivo, 4);
    memcpy(&guardado[6], &rampas[1].objetivo, 4);
    memcpy(&guardado[8], &velocidad[0], 4);
    memcpy(&guardado[10], &velocidad[1], 4);
    memcpy(&guardado[12], &secuencia[0], 4);
    memcpy(&guardado[14], &secuencia[1], 4);
    memcpy(&guardado[16], &rampas[0].valor, 4);
    memcpy(&guardado[18], &rampas[1].valor, 4);
}

/* Filtro de dos polos usado por la reverberacion. */
static void filtro_polos(u32 marcas, u32 ganancia_filtro, u32 estado)
{
    s16 *guardado = (s16 *) direccion(estado);
    s16 *destino = muestra(abi.salida);
    u32 entrada = abi.entrada;
    s32 cuenta = (s32) alinear(abi.cantidad, 16);
    s32 g = (s16) ganancia_filtro;
    const s16 *h1 = abi.libro;
    s16 h2[8];
    s16 h2_anterior[8];
    s32 l1;
    s32 l2;
    u32 i;

    if (abi.cantidad == 0) {
        return;
    }
    if (marcas & A_INIT) {
        l1 = 0;
        l2 = 0;
    } else {
        l1 = guardado[2];
        l2 = guardado[3];
    }
    for (i = 0; i < 8; i++) {
        h2_anterior[i] = abi.libro[8 + i];
        h2[i] = (s16) (((s32) abi.libro[8 + i] * g) >> 14);
        abi.libro[8 + i] = h2[i];
    }
    if (cabe(entrada & (BYTES_DMEM - 2), (u32) cuenta)) {
        const s16 *e = muestra(entrada);

        do {
            s32 c[8];

            for (i = 0; i < 8; i++) {
                c[i] = e[i];
            }
            e += 8;
            ocho_polos(h1, h2_anterior, h2, c, g, l1, l2, destino);
            l1 = destino[6];
            l2 = destino[7];
            destino += 8;
            cuenta -= 16;
        } while (cuenta > 0);
    } else {
        do {
            s16 cuadro[8];

            for (i = 0; i < 8; i++, entrada += 2) {
                cuadro[i] = *muestra(entrada);
            }
            for (i = 0; i < 8; i++) {
                s32 acumulado = cuadro[i] * g;

                acumulado += h1[i] * l1 + h2_anterior[i] * l2 + producto_invertido(i, h2, cuadro);
                destino[i] = (s16) saturar16(acumulado >> 14);
            }
            l1 = destino[6];
            l2 = destino[7];
            destino += 8;
            cuenta -= 16;
        } while (cuenta > 0);
    }
    memcpy(guardado, destino - 4, 8);
}

static void mezclar(s16 g, u32 entrada, u32 salida)
{
    s16 *d = muestra(salida);
    const s16 *o = muestra(entrada);
    u32 n = alinear(abi.cantidad, 32) >> 1;
    s32 ganancia_mezcla = g;

    /* Con g = -32768 un producto desplazado puede valer 32768, que no cabe en 16 bits. */
    if (g != -32768 && alineado16(d) && alineado16(o) && (d == o || separados(d, o, n))) {
        sumar_escalado(d, o, ganancia_mezcla, n);
        return;
    }
    while (n-- > 0) {
        *d = (s16) saturar16(*d + ((*o * ganancia_mezcla) >> 15));
        d++;
        o++;
    }
}

static void intercalar(u32 izquierda, u32 derecha)
{
    s16 *d = muestra(abi.salida);
    const s16 *l = muestra(izquierda);
    const s16 *r = muestra(derecha);
    s16 copia_l[MAX_INTERCALADO];
    s16 copia_r[MAX_INTERCALADO];
    u32 n = alinear(abi.cantidad, 16) >> 1;
    u32 i;

    if (abi.cantidad == 0) {
        return;
    }
    if (n > MAX_INTERCALADO) {
        n = MAX_INTERCALADO;
    }
    memcpy(copia_l, l, n * 2);
    memcpy(copia_r, r, n * 2);
    for (i = 0; i < n; i++) {
        d[i * 2] = copia_l[i];
        d[i * 2 + 1] = copia_r[i];
    }
}

static void fijar_volumen(u32 w0, u32 w1)
{
    u32 marcas = (w0 >> 16) & 0xFF;

    if (marcas & A_AUX) {
        abi.seco = (s16) w0;
        abi.humedo = (s16) w1;
    } else {
        int lado = (marcas & A_LEFT) ? 0 : 1;

        if (marcas & A_VOL) {
            abi.volumen[lado] = (s16) w0;
        } else {
            abi.objetivo[lado] = (s16) w0;
            abi.velocidad[lado] = (s32) w1;
        }
    }
}

static void fijar_bufer(u32 w0, u32 w1)
{
    u32 marcas = (w0 >> 16) & 0xFF;

    if (marcas & A_AUX) {
        abi.seco_derecha = (u16) (w0 + BASE_DMEM);
        abi.humedo_izquierda = (u16) ((w1 >> 16) + BASE_DMEM);
        abi.humedo_derecha = (u16) (w1 + BASE_DMEM);
    } else {
        abi.entrada = (u16) (w0 + BASE_DMEM);
        abi.salida = (u16) ((w1 >> 16) + BASE_DMEM);
        abi.cantidad = (u16) w1;
#ifdef GE_DEBUG
        if (abi.cantidad > BYTES_DMEM && !avisado_exceso) {
            avisado_exceso = 1;
            registrar("audio: SETBUFF de %u bytes, mas que la DMEM (%08x %08x)", (unsigned) abi.cantidad,
                      (unsigned) w0, (unsigned) w1);
        }
#endif
    }
}

void ejecutar_tarea_audio(OSTask *tarea)
{
    const u32 *lista = (const u32 *) tarea->t.data_ptr;
    u32 comandos = tarea->t.data_size / 8;
    u32 i;

    if (!tabla_cargada) {
        cargar_tabla();
    }
    /* Cada tarea arranca el microcodigo desde cero. */
    memset(&abi, 0, sizeof(abi));
    for (i = 0; i < comandos; i++) {
        u32 w0 = lista[i * 2];
        u32 w1 = lista[i * 2 + 1];

        switch (w0 >> 24) {
            case A_SPNOOP:
                break;
            case A_ADPCM:
                adpcm((w0 >> 16) & 0xFF, w1);
                break;
            case A_CLEARBUFF:
                if ((u16) w1 != 0) {
                    memset(dmem + (((w0 & 0xFFFF) + BASE_DMEM) & MASCARA_DMEM), 0, alinear(w1 & 0xFFFF, 16));
                }
                break;
            case A_ENVMIXER:
                mezclador_envolvente((w0 >> 16) & 0xFF, w1);
                break;
            case A_LOADBUFF:
                if (abi.cantidad != 0) {
                    memcpy(dmem + (abi.entrada & ~3u), (const u8 *) ((u32) direccion(w1) & ~3u), alinear(abi.cantidad, 4));
                }
                break;
            case A_RESAMPLE:
                remuestrear((w0 >> 16) & 0xFF, (w0 & 0xFFFF) << 1, w1);
                break;
            case A_SAVEBUFF:
                if (abi.cantidad != 0) {
                    memcpy((u8 *) ((u32) direccion(w1) & ~3u), dmem + (abi.salida & ~3u), alinear(abi.cantidad, 4));
                }
                break;
            case A_SEGMENT:
                abi.segmentos[(w1 >> 24) & 0xF] = w1 & 0x00FFFFFF;
                break;
            case A_SETBUFF:
                fijar_bufer(w0, w1);
                break;
            case A_SETVOL:
                fijar_volumen(w0, w1);
                break;
            case A_DMEMMOVE:
                if ((u16) w1 != 0) {
                    memmove(dmem + (((w1 >> 16) + BASE_DMEM) & MASCARA_DMEM),
                            dmem + (((w0 & 0xFFFF) + BASE_DMEM) & MASCARA_DMEM), alinear(w1 & 0xFFFF, 16));
                }
                break;
            case A_LOADADPCM: {
                u32 bytes = alinear(w0 & 0xFFFF, 8);

                if (bytes > sizeof(abi.libro)) {
                    bytes = sizeof(abi.libro);
                }
                memcpy(abi.libro, direccion(w1), bytes);
                break;
            }
            case A_MIXER:
                mezclar((s16) w0, (w1 >> 16) + BASE_DMEM, (w1 & 0xFFFF) + BASE_DMEM);
                break;
            case A_INTERLEAVE:
                intercalar((w1 >> 16) + BASE_DMEM, (w1 & 0xFFFF) + BASE_DMEM);
                break;
            case A_POLEF:
                filtro_polos((w0 >> 16) & 0xFF, w0 & 0xFFFF, w1);
                break;
            case A_SETLOOP:
                abi.bucle = (u32) direccion(w1);
                break;
            default:
                registrar("audio: comando desconocido %08x", (unsigned) w0);
                break;
        }
    }
}
