#include <tamtypes.h>
#include <string.h>
#include <gs_gp.h>

#include <ultra64.h>
#include <PR/gbi.h>

#include "graficos/combinador_color.h"

/* Bits de los modos del RDP que usa la traduccion. */
#define MODO_FORZAR_MEZCLA  0x4000
#define MODO_Z_COMPARAR     0x0010
#define MODO_Z_ACTUALIZAR   0x0020
#define MODO_COBERTURA_ALFA 0x1000
#define MODO_Z_DECAL        (3 << 10)
#define MASCARA_MODO_Z      (3 << 10)

#define CICLO_1             0
#define CICLO_2             1
#define CICLO_COPIA         2
#define CICLO_RELLENO       3

#define BL_CLR_IN           0
#define BL_CLR_MEM          1
#define BL_CLR_BL           2
#define BL_CLR_FOG          3
#define BL_A_IN             0
#define BL_A_FOG            1
#define BL_A_SHADE          2
#define BL_A_CERO           3
#define BL_1MA              0
#define BL_A_MEM            1
#define BL_UNO              2

#define ZTST_SIEMPRE        1
#define ZTST_MAYOR_IGUAL    2
#define ATST_MAYOR_IGUAL    5

#define ALFA_BORDE_TEXTURA  0x20
#define ALFA_TRAMADO        0x40
#define SESGO_DECAL         0x100

enum {
    F_CERO,
    F_UNO,
    F_COMBINADO,
    F_COMBINADO_ALFA,
    F_TEXEL,
    F_TEXEL_ALFA,
    F_PRIM,
    F_PRIM_ALFA,
    F_SOMBRA,
    F_SOMBRA_ALFA,
    F_ENTORNO,
    F_ENTORNO_ALFA,
    F_PRIM_LOD,
    F_RUIDO
};

/* Presencia de terminos para el analisis estructural. */
#define P_T  1
#define P_A  2
#define P_TA 4
#define P_C  8

typedef struct {
    float t, a, ta, c;
} Forma;

typedef struct {
    u8 a, b, c, d;
} Ecuacion;

static Ecuacion ecuaciones[2][2];   /* [ciclo][0 RGB, 1 alfa] */
static int num_ciclos;
static float primitivo[4];
static float entorno[4];
static float primitivo_lod;
static Forma constante[4];

/* Colores ya calculados para un plan y una pasada segun la sombra del vertice. Los vertices se
 * comparten entre triangulos y muchas sombras se repiten, asi que la ecuacion del combinador se
 * evalua casi una vez por vertice distinto en vez de una por esquina de triangulo. */
#define BITS_MEMORIA_COLOR     8
#define ENTRADAS_MEMORIA_COLOR (1 << BITS_MEMORIA_COLOR)

typedef struct {
    u32 clave;              /* identidad del plan * MAX_PASADAS + pasada; 0 si esta vacia */
    u32 sombra;
    u8 r, g, b, a;
} ColorRecordado;

static ColorRecordado memoria_color[ENTRADAS_MEMORIA_COLOR];

/* Todo lo que decide el color de un vertice a partir de su sombra. Los juegos alternan unos pocos
 * estados del combinador: cada firma distinta reciente conserva su identidad entre compilaciones
 * y con ella los colores ya recordados. */
#define FIRMAS_RECORDADAS 32

typedef struct {
    u32 combinador_w0;
    u32 combinador_w1;
    u8 primitivo[4];
    u8 entorno[4];
    u8 primitivo_lod;
    u8 ciclos;
    u8 forma_rgb;
    u8 banderas;
} FirmaColor;

static FirmaColor firmas[FIRMAS_RECORDADAS];
static u32 identidades[FIRMAS_RECORDADAS];
static u32 siguiente_firma;
static u32 ultima_identidad;

static u32 identidad_plan(const PlanCombinador *plan)
{
    FirmaColor f;
    u32 i;

    memset(&f, 0, sizeof(f));
    f.combinador_w0 = rdp.combinador_w0;
    f.combinador_w1 = rdp.combinador_w1;
    memcpy(f.primitivo, rdp.primitivo, 4);
    memcpy(f.entorno, rdp.entorno, 4);
    f.primitivo_lod = rdp.primitivo_lod;
    f.ciclos = (u8) num_ciclos;
    f.forma_rgb = (u8) plan->forma_rgb;
    f.banderas = (u8) ((plan->alfa_textura != 0) | ((plan->translucido != 0) << 1));
    for (i = 0; i < FIRMAS_RECORDADAS; i++) {
        if (identidades[i] != 0 && memcmp(&firmas[i], &f, sizeof(f)) == 0) {
            return identidades[i];
        }
    }
    if (++ultima_identidad >= 0xFFFFFFFFu / MAX_PASADAS) {
        memset(memoria_color, 0, sizeof(memoria_color));
        memset(identidades, 0, sizeof(identidades));
        ultima_identidad = 1;
    }
    i = siguiente_firma++ % FIRMAS_RECORDADAS;
    firmas[i] = f;
    identidades[i] = ultima_identidad;
    return ultima_identidad;
}

static u8 fuente_rgb_a(u32 v)
{
    static const u8 tabla[8] = { F_COMBINADO, F_TEXEL, F_TEXEL, F_PRIM, F_SOMBRA, F_ENTORNO, F_UNO, F_RUIDO };

    return v < 8 ? tabla[v] : F_CERO;
}

static u8 fuente_rgb_b(u32 v)
{
    static const u8 tabla[8] = { F_COMBINADO, F_TEXEL, F_TEXEL, F_PRIM, F_SOMBRA, F_ENTORNO, F_CERO, F_CERO };

    return v < 8 ? tabla[v] : F_CERO;
}

static u8 fuente_rgb_c(u32 v)
{
    static const u8 tabla[16] = { F_COMBINADO, F_TEXEL,      F_TEXEL,      F_PRIM,       F_SOMBRA,
                                  F_ENTORNO,   F_UNO,        F_COMBINADO_ALFA, F_TEXEL_ALFA, F_TEXEL_ALFA,
                                  F_PRIM_ALFA, F_SOMBRA_ALFA, F_ENTORNO_ALFA, F_CERO,       F_PRIM_LOD,
                                  F_CERO };

    return v < 16 ? tabla[v] : F_CERO;
}

static u8 fuente_rgb_d(u32 v)
{
    static const u8 tabla[8] = { F_COMBINADO, F_TEXEL, F_TEXEL, F_PRIM, F_SOMBRA, F_ENTORNO, F_UNO, F_CERO };

    return tabla[v & 7];
}

static u8 fuente_alfa_abd(u32 v)
{
    static const u8 tabla[8] = { F_COMBINADO, F_TEXEL, F_TEXEL, F_PRIM, F_SOMBRA, F_ENTORNO, F_UNO, F_CERO };

    return tabla[v & 7];
}

static u8 fuente_alfa_c(u32 v)
{
    static const u8 tabla[8] = { F_CERO, F_TEXEL, F_TEXEL, F_PRIM, F_SOMBRA, F_ENTORNO, F_PRIM_LOD, F_CERO };

    return tabla[v & 7];
}

/* Ciclo 0 y ciclo 1 del combinador; en modo de un ciclo el RDP usa el segundo. */
static void decodificar_combinador(void)
{
    u32 w0 = rdp.combinador_w0;
    u32 w1 = rdp.combinador_w1;
    Ecuacion c0[2];
    Ecuacion c1[2];

    c0[0].a = fuente_rgb_a((w0 >> 20) & 0xF);
    c0[0].c = fuente_rgb_c((w0 >> 15) & 0x1F);
    c0[1].a = fuente_alfa_abd((w0 >> 12) & 7);
    c0[1].c = fuente_alfa_c((w0 >> 9) & 7);
    c1[0].a = fuente_rgb_a((w0 >> 5) & 0xF);
    c1[0].c = fuente_rgb_c(w0 & 0x1F);
    c0[0].b = fuente_rgb_b((w1 >> 28) & 0xF);
    c1[0].b = fuente_rgb_b((w1 >> 24) & 0xF);
    c1[1].a = fuente_alfa_abd((w1 >> 21) & 7);
    c1[1].c = fuente_alfa_c((w1 >> 18) & 7);
    c0[0].d = fuente_rgb_d((w1 >> 15) & 7);
    c0[1].b = fuente_alfa_abd((w1 >> 12) & 7);
    c0[1].d = fuente_alfa_abd((w1 >> 9) & 7);
    c1[0].d = fuente_rgb_d((w1 >> 6) & 7);
    c1[1].b = fuente_alfa_abd((w1 >> 3) & 7);
    c1[1].d = fuente_alfa_abd(w1 & 7);

    if (((rdp.modo_h >> G_MDSFT_CYCLETYPE) & 3) == CICLO_2) {
        memcpy(ecuaciones[0], c0, sizeof(c0));
        memcpy(ecuaciones[1], c1, sizeof(c1));
        num_ciclos = 2;
    } else {
        memcpy(ecuaciones[0], c1, sizeof(c1));
        num_ciclos = 1;
    }
}

static inline Forma valor(u8 f, int k, const Forma *combinado, const float *sombra)
{
    Forma r = { 0.0f, 0.0f, 0.0f, 0.0f };

    switch (f) {
        case F_UNO:
            r.c = 1.0f;
            break;
        case F_COMBINADO:
            r = combinado[k];
            break;
        case F_COMBINADO_ALFA:
            r = combinado[3];
            break;
        case F_TEXEL:
            if (k < 3) {
                r.t = 1.0f;
            } else {
                r.a = 1.0f;
            }
            break;
        case F_TEXEL_ALFA:
            r.a = 1.0f;
            break;
        case F_PRIM:
            r.c = primitivo[k];
            break;
        case F_PRIM_ALFA:
            r.c = primitivo[3];
            break;
        case F_SOMBRA:
            r.c = sombra[k];
            break;
        case F_SOMBRA_ALFA:
            r.c = sombra[3];
            break;
        case F_ENTORNO:
            r.c = entorno[k];
            break;
        case F_ENTORNO_ALFA:
            r.c = entorno[3];
            break;
        case F_PRIM_LOD:
            r.c = primitivo_lod;
            break;
        case F_RUIDO:
            r.c = 0.5f;
            break;
        default:
            break;
    }
    return r;
}

/* (A - B) * C + D. Los productos de dos terminos de textura se aproximan: T*T por T, Ta*Ta por
 * Ta, y lo que multiplica a T*Ta se queda en T*Ta. */
static inline Forma ecuacion(Forma x, Forma y, Forma m, Forma d)
{
    Forma r;
    Forma s;

    s.t = x.t - y.t;
    s.a = x.a - y.a;
    s.ta = x.ta - y.ta;
    s.c = x.c - y.c;
    r.c = s.c * m.c;
    r.t = s.t * m.c + m.t * s.c + s.t * m.t;
    r.a = s.a * m.c + m.a * s.c + s.a * m.a;
    r.ta = s.ta * m.c + m.ta * s.c + s.t * m.a + s.a * m.t + s.ta * (m.t + m.a + m.ta) + m.ta * (s.t + s.a);
    r.t += d.t;
    r.a += d.a;
    r.ta += d.ta;
    r.c += d.c;
    return r;
}

static void evaluar(const float *sombra, Forma *salida)
{
    Forma combinado[4];
    Forma nuevo[4];
    int ciclo;
    int k;

    memset(combinado, 0, sizeof(combinado));
    for (ciclo = 0; ciclo < num_ciclos; ciclo++) {
        for (k = 0; k < 4; k++) {
            const Ecuacion *e = &ecuaciones[ciclo][k == 3];

            nuevo[k] = ecuacion(valor(e->a, k, combinado, sombra), valor(e->b, k, combinado, sombra),
                                valor(e->c, k, combinado, sombra), valor(e->d, k, combinado, sombra));
        }
        memcpy(combinado, nuevo, sizeof(nuevo));
    }
    memcpy(salida, combinado, sizeof(combinado));
}

static inline u8 presencia(u8 f, int k, const u8 *combinado)
{
    switch (f) {
        case F_CERO:
            return 0;
        case F_COMBINADO:
            return combinado[k];
        case F_COMBINADO_ALFA:
            return combinado[3];
        case F_TEXEL:
            return (k < 3) ? P_T : P_A;
        case F_TEXEL_ALFA:
            return P_A;
        default:
            return P_C;
    }
}

static inline u8 producto_presencia(u8 x, u8 y)
{
    u8 r = 0;

    if ((x & P_C) && (y & P_C)) {
        r |= P_C;
    }
    if (((x & P_T) && (y & (P_C | P_T))) || ((y & P_T) && (x & P_C))) {
        r |= P_T;
    }
    if (((x & P_A) && (y & (P_C | P_A))) || ((y & P_A) && (x & P_C))) {
        r |= P_A;
    }
    if (((x & P_TA) && y) || ((y & P_TA) && x) || ((x & P_T) && (y & P_A)) || ((x & P_A) && (y & P_T))) {
        r |= P_TA;
    }
    return r;
}

static void analizar(u8 *salida, int *usa_sombra)
{
    u8 combinado[4] = { 0, 0, 0, 0 };
    u8 nuevo[4];
    int ciclo;
    int k;

    *usa_sombra = 0;
    for (ciclo = 0; ciclo < num_ciclos; ciclo++) {
        for (k = 0; k < 4; k++) {
            const Ecuacion *e = &ecuaciones[ciclo][k == 3];
            u8 diferencia = presencia(e->a, k, combinado) | presencia(e->b, k, combinado);

            nuevo[k] = producto_presencia(diferencia, presencia(e->c, k, combinado)) | presencia(e->d, k, combinado);
            if (e->a == F_SOMBRA || e->b == F_SOMBRA || e->c == F_SOMBRA || e->d == F_SOMBRA || e->c == F_SOMBRA_ALFA) {
                *usa_sombra = 1;
            }
        }
        memcpy(combinado, nuevo, sizeof(nuevo));
    }
    memcpy(salida, combinado, sizeof(combinado));
}

/* Etapa de niebla del blender (primer ciclo en modo de dos ciclos). */
static int analizar_niebla(u32 ml)
{
    u32 p = (ml >> 30) & 3;
    u32 a = (ml >> 26) & 3;
    u32 m = (ml >> 22) & 3;
    u32 b = (ml >> 18) & 3;

    if (b != BL_1MA) {
        return NIEBLA_NINGUNA;
    }
    if (p == BL_CLR_FOG && m == BL_CLR_IN) {
        if (a == BL_A_SHADE) {
            return NIEBLA_SOMBRA;
        }
        if (a == BL_A_FOG) {
            return NIEBLA_CONSTANTE;
        }
    }
    if (p == BL_CLR_IN && m == BL_CLR_FOG && a == BL_A_SHADE) {
        return NIEBLA_SOMBRA_INVERSA;
    }
    return NIEBLA_NINGUNA;
}

/* Etapa de mezcla con el framebuffer. Devuelve si hay mezcla y deja el registro ALPHA. */
static int analizar_mezcla(PlanCombinador *plan, u32 p, u32 a, u32 m, u32 b, int forzar, u64 *alfa)
{
    u32 fijo = 0x80;
    u32 c_fuente = 0;

    /* Visualizacion de la cobertura del antialias (opcion de depuracion): el GS no guarda
     * cobertura, asi que no hay nada que mostrar. */
    if (p == BL_CLR_IN && a == BL_A_CERO && m == BL_CLR_BL && b == BL_A_MEM) {
        plan->omitir = 1;
        return 0;
    }
    if (!forzar) {
        return 0;
    }
    if (a == BL_A_FOG) {
        c_fuente = 2;
        fijo = (rdp.niebla[3] + 1) >> 1;
    } else if (a == BL_A_CERO) {
        c_fuente = 2;
        fijo = 0;
    }
    if (p == BL_CLR_IN && m == BL_CLR_MEM) {
        if (b == BL_UNO) {
            *alfa = GS_SET_ALPHA(0, 2, c_fuente, 1, fijo);
            return 1;
        }
        if (b == BL_1MA || b == BL_A_MEM) {
            *alfa = GS_SET_ALPHA(0, 1, c_fuente, 1, fijo);
            plan->translucido = (c_fuente == 0);
            return 1;
        }
        return 0;
    }
    if (p == BL_CLR_MEM && m == BL_CLR_IN && b == BL_1MA) {
        *alfa = GS_SET_ALPHA(1, 0, c_fuente, 0, fijo);
        plan->translucido = (c_fuente == 0);
        return 1;
    }
    return 0;
}

static u64 registro_tijera(void)
{
    s32 x0 = (s32) ((float) rdp.tijera[0] * 0.25f * rdp.escala_x);
    s32 y0 = (s32) ((float) rdp.tijera[1] * 0.25f * rdp.escala_y);
    s32 x1 = (s32) ((float) rdp.tijera[2] * 0.25f * rdp.escala_x + 0.999f) - 1;
    s32 y1 = (s32) ((float) rdp.tijera[3] * 0.25f * rdp.escala_y + 0.999f) - 1;

    if (x0 < 0) {
        x0 = 0;
    }
    if (y0 < 0) {
        y0 = 0;
    }
    if (x1 > GS_ANCHO - 1) {
        x1 = GS_ANCHO - 1;
    }
    if (y1 > GS_ALTO - 1) {
        y1 = GS_ALTO - 1;
    }
    if (x1 < x0) {
        x1 = x0;
    }
    if (y1 < y0) {
        y1 = y0;
    }
    return GS_SET_SCISSOR(x0, x1, y0, y1);
}

static void estado_base(EstadoGs *e, int filtro)
{
    memset(e, 0, sizeof(*e));
    e->tex1 = GS_SET_TEX1(0, 0, filtro, filtro, 0, 0, 0);
    e->fogcol = GS_SET_FOGCOL(rdp.niebla[0], rdp.niebla[1], rdp.niebla[2]);
    e->scissor = registro_tijera();
    e->texa = GS_SET_TEXA(0x00, 0, 0x80);
    e->dither = 1;
    e->prim = GS_PRIM_IIP;
}

static void clasificar(PlanCombinador *plan)
{
    u8 mascara[4];
    u8 rgb;
    int usa_sombra;

    analizar(mascara, &usa_sombra);
    plan->usa_sombra = usa_sombra;
    rgb = mascara[0] | mascara[1] | mascara[2];
    plan->alfa_textura = (mascara[3] & (P_A | P_T)) != 0;
    if (rgb & P_TA) {
        plan->forma_rgb = FORMA_MEZCLAR;
    } else if (rgb & (P_T | P_A)) {
        plan->forma_rgb = (rgb & P_C) ? FORMA_MODULAR_SUMAR : FORMA_MODULAR;
    } else {
        plan->forma_rgb = FORMA_COLOR;
    }
    if (!usa_sombra) {
        static const float blanco[4] = { 1.0f, 1.0f, 1.0f, 1.0f };

        evaluar(blanco, constante);
        if (plan->forma_rgb == FORMA_MODULAR_SUMAR && constante[0].c == 0.0f && constante[1].c == 0.0f &&
            constante[2].c == 0.0f) {
            plan->forma_rgb = FORMA_MODULAR;
        }
    }
}

void combinador_compilar(PlanCombinador *plan, int con_z, int rectangulo)
{
    u32 ml = rdp.modo_l;
    u32 ciclo = (rdp.modo_h >> G_MDSFT_CYCLETYPE) & 3;
    u32 filtro_n64 = (rdp.modo_h >> G_MDSFT_TEXTFILT) & 3;
    u32 ac = ml & 3;
    EstadoGs base;
    u64 alfa = 0;
    int mezcla = 0;
    int ate = 0;
    u32 aref = 0;
    int ztst = ZTST_SIEMPRE;
    int escribir_z = 0;
    int i;

    memset(plan, 0, sizeof(*plan));
    plan->ciclo = (int) ciclo;
    plan->filtro = (filtro_n64 != 0) && ciclo != CICLO_COPIA;
    plan->desplazamiento_texel = plan->filtro ? 0.5f : 0.0f;
    (void) rectangulo;

    for (i = 0; i < 4; i++) {
        primitivo[i] = rdp.primitivo[i] * (1.0f / 255.0f);
        entorno[i] = rdp.entorno[i] * (1.0f / 255.0f);
    }
    primitivo_lod = rdp.primitivo_lod * (1.0f / 255.0f);

    estado_base(&base, plan->filtro);

    if (ciclo == CICLO_RELLENO) {
        plan->color_fijo = 2;
        base.test = GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, ZTST_SIEMPRE);
        base.zbuf = gs_registro_zbuf(0);
        plan->pasadas = 1;
        plan->pasada[0].gs = base;
        return;
    }
    if (ciclo == CICLO_COPIA) {
        if (ac != G_AC_NONE) {
            u32 r = ((u32) rdp.mezcla[3] + 1) >> 1;

            base.test = GS_SET_TEST(1, ATST_MAYOR_IGUAL, r ? r : 1, 0, 0, 0, 1, ZTST_SIEMPRE);
        } else {
            base.test = GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, ZTST_SIEMPRE);
        }
        base.zbuf = gs_registro_zbuf(0);
        base.prim |= GS_PRIM_TME;
        plan->pasadas = 1;
        plan->pasada[0].textura = TEXTURA_NORMAL;
        plan->pasada[0].tcc = 1;
        plan->pasada[0].decal = 1;
        plan->pasada[0].gs = base;
        plan->forma_rgb = FORMA_MODULAR;
        plan->alfa_textura = 1;
        return;
    }

    decodificar_combinador();
    clasificar(plan);

    if (ciclo == CICLO_2) {
        plan->niebla = analizar_niebla(ml);
        mezcla = analizar_mezcla(plan, (ml >> 28) & 3, (ml >> 24) & 3, (ml >> 20) & 3, (ml >> 16) & 3,
                                 (ml & MODO_FORZAR_MEZCLA) != 0, &alfa);
    } else {
        mezcla = analizar_mezcla(plan, (ml >> 30) & 3, (ml >> 26) & 3, (ml >> 22) & 3, (ml >> 18) & 3,
                                 (ml & MODO_FORZAR_MEZCLA) != 0, &alfa);
    }
    if (plan->usa_sombra) {
        plan->identidad = identidad_plan(plan);
    }

    if (ml & MODO_COBERTURA_ALFA) {
        ate = 1;
        aref = ALFA_BORDE_TEXTURA;
    } else if (ac == G_AC_THRESHOLD) {
        aref = ((u32) rdp.mezcla[3] + 1) >> 1;
        ate = aref != 0;
    } else if (ac == G_AC_DITHER) {
        ate = 1;
        aref = ALFA_TRAMADO;
    }
    if (con_z) {
        ztst = (ml & MODO_Z_COMPARAR) ? ZTST_MAYOR_IGUAL : ZTST_SIEMPRE;
        escribir_z = (ml & MODO_Z_ACTUALIZAR) != 0;
        if ((ml & MASCARA_MODO_Z) == MODO_Z_DECAL) {
            plan->sesgo_z = SESGO_DECAL;
        }
    }

    base.test = GS_SET_TEST(ate, ATST_MAYOR_IGUAL, aref, 0, 0, 0, 1, ztst);
    base.zbuf = gs_registro_zbuf(escribir_z);
    if (mezcla) {
        base.alpha = alfa;
        base.prim |= GS_PRIM_ABE;
    }
    if (plan->niebla != NIEBLA_NINGUNA) {
        base.prim |= GS_PRIM_FGE;
    }

    plan->pasadas = 1;
    plan->pasada[0].gs = base;
    if (plan->omitir) {
        plan->pasadas = 0;
        return;
    }
    if (plan->color_fijo) {
        return;
    }
    switch (plan->forma_rgb) {
        case FORMA_COLOR:
            if (plan->alfa_textura) {
                plan->pasada[0].textura = TEXTURA_BLANCA;
                plan->pasada[0].tcc = 1;
                plan->pasada[0].gs.prim |= GS_PRIM_TME;
            }
            break;
        case FORMA_MODULAR:
            plan->pasada[0].textura = TEXTURA_NORMAL;
            plan->pasada[0].tcc = plan->alfa_textura;
            plan->pasada[0].gs.prim |= GS_PRIM_TME;
            break;
        case FORMA_MODULAR_SUMAR: {
            EstadoGs *s = &plan->pasada[1].gs;

            plan->pasada[0].textura = TEXTURA_NORMAL;
            plan->pasada[0].tcc = plan->alfa_textura;
            plan->pasada[0].gs.prim |= GS_PRIM_TME;
            *s = base;
            s->alpha = GS_SET_ALPHA(0, 2, plan->translucido ? 0 : 2, 1, 0x80);
            s->prim |= GS_PRIM_ABE;
            s->zbuf = gs_registro_zbuf(0);
            s->test = GS_SET_TEST(ate, ATST_MAYOR_IGUAL, aref, 0, 0, 0, 1, con_z ? ZTST_MAYOR_IGUAL : ZTST_SIEMPRE);
            s->fogcol = GS_SET_FOGCOL(0, 0, 0);
            plan->pasadas = 2;
            break;
        }
        default: {
            EstadoGs *s = &plan->pasada[1].gs;

            *s = base;
            s->alpha = GS_SET_ALPHA(0, 1, 0, 1, 0);
            s->prim |= GS_PRIM_ABE | GS_PRIM_TME;
            s->zbuf = gs_registro_zbuf(0);
            s->test = GS_SET_TEST(ate, ATST_MAYOR_IGUAL, aref, 0, 0, 0, 1, con_z ? ZTST_MAYOR_IGUAL : ZTST_SIEMPRE);
            plan->pasada[1].textura = TEXTURA_NORMAL;
            plan->pasada[1].tcc = 1;
            plan->pasadas = 2;
            break;
        }
    }
}

static inline u8 a_byte(float v)
{
    if (v <= 0.0f) {
        return 0;
    }
    if (v >= 255.0f) {
        return 255;
    }
    return (u8) (v + 0.5f);
}

static inline u8 a_alfa_gs(float v)
{
    if (v <= 0.0f) {
        return 0;
    }
    if (v >= 1.0f) {
        return 0x80;
    }
    return (u8) (v * 128.0f + 0.5f);
}

static void color_forma(const PlanCombinador *plan, int pasada, const Forma *c, VerticeGs *o);

void combinador_color(const PlanCombinador *plan, int pasada, const u8 *v, VerticeGs *o)
{
    switch (plan->niebla) {
        case NIEBLA_SOMBRA:
            o->niebla = (u8) (255 - v[3]);
            break;
        case NIEBLA_SOMBRA_INVERSA:
            o->niebla = v[3];
            break;
        case NIEBLA_CONSTANTE:
            o->niebla = (u8) (255 - rdp.niebla[3]);
            break;
        default:
            o->niebla = 255;
            break;
    }

    if (plan->color_fijo) {
        const u8 *color = rdp.mezcla;
        u8 relleno[4];

        if (plan->color_fijo == 2) {
            u32 p = rdp.relleno >> 16;

            relleno[0] = (u8) (((p >> 11) & 0x1F) * 255 / 31);
            relleno[1] = (u8) (((p >> 6) & 0x1F) * 255 / 31);
            relleno[2] = (u8) (((p >> 1) & 0x1F) * 255 / 31);
            relleno[3] = 255;
            color = relleno;
        }
        o->r = color[0];
        o->g = color[1];
        o->b = color[2];
        o->a = 0x80;
        return;
    }
    if (plan->ciclo == CICLO_COPIA) {
        o->r = o->g = o->b = 0x80;
        o->a = 0x80;
        return;
    }

    if (plan->usa_sombra) {
        u32 sombra_rgba = (u32) v[0] | ((u32) v[1] << 8) | ((u32) v[2] << 16) | ((u32) v[3] << 24);
        u32 clave = plan->identidad * MAX_PASADAS + (u32) pasada;
        ColorRecordado *m = &memoria_color[((sombra_rgba ^ (clave * 0x9E3779B9u)) * 0x9E3779B1u) >> (32 - BITS_MEMORIA_COLOR)];
        float sombra[4];
        Forma f[4];

        if (m->clave == clave && m->sombra == sombra_rgba) {
            o->r = m->r;
            o->g = m->g;
            o->b = m->b;
            o->a = m->a;
            return;
        }
        sombra[0] = v[0] * (1.0f / 255.0f);
        sombra[1] = v[1] * (1.0f / 255.0f);
        sombra[2] = v[2] * (1.0f / 255.0f);
        sombra[3] = v[3] * (1.0f / 255.0f);
        evaluar(sombra, f);
        color_forma(plan, pasada, f, o);
        m->clave = clave;
        m->sombra = sombra_rgba;
        m->r = o->r;
        m->g = o->g;
        m->b = o->b;
        m->a = o->a;
        return;
    }
    color_forma(plan, pasada, constante, o);
}

/* Color y alfa del GS a partir de la forma evaluada (terminos de textura y constante). */
static void color_forma(const PlanCombinador *plan, int pasada, const Forma *c, VerticeGs *o)
{
    switch (plan->forma_rgb) {
        case FORMA_COLOR:
            if (plan->pasada[0].textura == TEXTURA_BLANCA) {
                o->r = a_byte(c[0].c * 128.0f);
                o->g = a_byte(c[1].c * 128.0f);
                o->b = a_byte(c[2].c * 128.0f);
                o->a = a_alfa_gs(c[3].a);
            } else {
                o->r = a_byte(c[0].c * 255.0f);
                o->g = a_byte(c[1].c * 255.0f);
                o->b = a_byte(c[2].c * 255.0f);
                o->a = a_alfa_gs(c[3].c);
            }
            return;
        case FORMA_MODULAR:
        case FORMA_MODULAR_SUMAR:
            if (pasada == 0) {
                o->r = a_byte((c[0].t + c[0].a) * 128.0f);
                o->g = a_byte((c[1].t + c[1].a) * 128.0f);
                o->b = a_byte((c[2].t + c[2].a) * 128.0f);
                o->a = plan->alfa_textura ? a_alfa_gs(c[3].a) : a_alfa_gs(c[3].c);
            } else {
                o->r = a_byte(c[0].c * 255.0f);
                o->g = a_byte(c[1].c * 255.0f);
                o->b = a_byte(c[2].c * 255.0f);
                o->a = plan->alfa_textura ? a_alfa_gs(c[3].a) : a_alfa_gs(c[3].c);
            }
            return;
        default:
            if (pasada == 0) {
                o->r = a_byte(c[0].c * 255.0f);
                o->g = a_byte(c[1].c * 255.0f);
                o->b = a_byte(c[2].c * 255.0f);
                o->a = a_alfa_gs(c[3].c + (plan->alfa_textura ? c[3].a : 0.0f));
            } else {
                o->r = a_byte((c[0].ta + c[0].t) * 128.0f);
                o->g = a_byte((c[1].ta + c[1].t) * 128.0f);
                o->b = a_byte((c[2].ta + c[2].t) * 128.0f);
                o->a = plan->translucido ? a_alfa_gs(c[3].c + c[3].a) : 0x80;
            }
            return;
    }
}
