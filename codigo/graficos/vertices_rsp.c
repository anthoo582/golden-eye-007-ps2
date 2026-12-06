#include <tamtypes.h>
#include <string.h>
#include <math.h>

#include <ultra64.h>
#include <PR/gbi.h>

#include "graficos/estado_gbi.h"

/* Parte geometrica del microcodigo: matrices, transformacion e iluminacion de vertices, niebla,
 * generacion de coordenadas de textura y recorte de triangulos contra el plano cercano y la
 * banda de guarda del GS. */

#define MAX_POLIGONO       16
#define W_MINIMO           1e-5f
#define MARGEN_GUARDA      64.0f
#define ORIGEN_GS_X        (2048.0f - GS_ANCHO / 2)
#define ORIGEN_GS_Y        (2048.0f - GS_ALTO / 2)
#define LIMITE_GS          4096.0f

EstadoRsp rsp;

static inline void multiplicar(float r[4][4], float a[4][4], float b[4][4])
{
    float t[4][4];
    int i;

    for (i = 0; i < 4; i++) {
        t[i][0] = a[i][0] * b[0][0] + a[i][1] * b[1][0] + a[i][2] * b[2][0] + a[i][3] * b[3][0];
        t[i][1] = a[i][0] * b[0][1] + a[i][1] * b[1][1] + a[i][2] * b[2][1] + a[i][3] * b[3][1];
        t[i][2] = a[i][0] * b[0][2] + a[i][1] * b[1][2] + a[i][2] * b[2][2] + a[i][3] * b[3][2];
        t[i][3] = a[i][0] * b[0][3] + a[i][1] * b[1][3] + a[i][2] * b[2][3] + a[i][3] * b[3][3];
    }
    memcpy(r, t, sizeof(t));
}

static void identidad(float m[4][4])
{
    memset(m, 0, sizeof(float) * 16);
    m[0][0] = m[1][1] = m[2][2] = m[3][3] = 1.0f;
}

/* Mtx del N64: ocho palabras con las partes enteras y ocho con las fracciones, dos elementos de
 * 16 bits por palabra (el primero en la mitad alta). */
static void leer_matriz(const u32 *palabras, float m[4][4])
{
    int k;

    for (k = 0; k < 16; k++) {
        u32 entera = palabras[k >> 1];
        u32 fraccion = palabras[8 + (k >> 1)];
        s32 v;

        if (k & 1) {
            v = (s32) ((entera << 16) | (fraccion & 0xFFFF));
        } else {
            v = (s32) ((entera & 0xFFFF0000) | (fraccion >> 16));
        }
        m[k >> 2][k & 3] = (float) v * (1.0f / 65536.0f);
    }
}

void rsp_reiniciar(void)
{
    int i;

    memset(&rsp, 0, sizeof(rsp));
    for (i = 0; i < MAX_PILA_MODELO; i++) {
        identidad(rsp.modelo[i]);
    }
    identidad(rsp.proyeccion);
    rsp.textura_escala_s = 1.0f;
    rsp.textura_escala_t = 1.0f;
    rsp.num_luces = 1;
    rsp.vista_escala[0] = 160.0f;
    rsp.vista_escala[1] = -120.0f;
    rsp.vista_escala[2] = 511.0f;
    rsp.vista_traslado[0] = 160.0f;
    rsp.vista_traslado[1] = 120.0f;
    rsp.vista_traslado[2] = 511.0f;
}

void rsp_invalidar_luces(void)
{
    rsp.luces_validas = 0;
}

void rsp_cargar_matriz(u32 direccion, u32 parametros)
{
    float m[4][4];
    const u32 *palabras = (const u32 *) direccion_rsp(direccion);

    /* Con una direccion mala se usa la identidad: el PUSH sigue haciendose para que el POPMTX
     * que lo acompania no saque la matriz del padre. */
    if (datos_rsp_validos(palabras, sizeof(Mtx))) {
        leer_matriz(palabras, m);
    } else {
        identidad(m);
    }
    if (parametros & G_MTX_PROJECTION) {
        if (parametros & G_MTX_LOAD) {
            memcpy(rsp.proyeccion, m, sizeof(m));
        } else {
            multiplicar(rsp.proyeccion, m, rsp.proyeccion);
        }
    } else {
        int p = rsp.profundidad_modelo;

        if ((parametros & G_MTX_PUSH) && p < MAX_PILA_MODELO - 1) {
            memcpy(rsp.modelo[p + 1], rsp.modelo[p], sizeof(m));
            rsp.profundidad_modelo = ++p;
        }
        if (parametros & G_MTX_LOAD) {
            memcpy(rsp.modelo[p], m, sizeof(m));
        } else {
            multiplicar(rsp.modelo[p], m, rsp.modelo[p]);
        }
        rsp.luces_validas = 0;
    }
    rsp.mvp_valida = 0;
}

void rsp_sacar_matriz(void)
{
    if (rsp.profundidad_modelo > 0) {
        rsp.profundidad_modelo--;
        rsp.mvp_valida = 0;
        rsp.luces_validas = 0;
    }
}

void rsp_cambiar_viewport(const Vp_t *vista)
{
    rsp.vista_escala[0] = (float) vista->vscale[0] * 0.25f;
    rsp.vista_escala[1] = -(float) vista->vscale[1] * 0.25f;
    rsp.vista_escala[2] = (float) vista->vscale[2];
    rsp.vista_traslado[0] = (float) vista->vtrans[0] * 0.25f;
    rsp.vista_traslado[1] = (float) vista->vtrans[1] * 0.25f;
    rsp.vista_traslado[2] = (float) vista->vtrans[2];
    rdp_cambio_vista();
}

/* Mayor |x/w| (y |y/w|) que sigue dentro del rango de coordenadas del GS. */
static void calcular_guarda(void)
{
    float sx = fabsf(rsp.vista_escala[0] * rdp.escala_x);
    float sy = fabsf(rsp.vista_escala[1] * rdp.escala_y);
    float cx = rsp.vista_traslado[0] * rdp.escala_x;
    float cy = rsp.vista_traslado[1] * rdp.escala_y;
    float izquierda = cx + ORIGEN_GS_X - MARGEN_GUARDA;
    float derecha = LIMITE_GS - ORIGEN_GS_X - cx - MARGEN_GUARDA;
    float arriba = cy + ORIGEN_GS_Y - MARGEN_GUARDA;
    float abajo = LIMITE_GS - ORIGEN_GS_Y - cy - MARGEN_GUARDA;

    if (sx < 1.0f) {
        sx = 1.0f;
    }
    if (sy < 1.0f) {
        sy = 1.0f;
    }
    rsp.guarda_x = ((izquierda < derecha) ? izquierda : derecha) / sx;
    rsp.guarda_y = ((arriba < abajo) ? arriba : abajo) / sy;
    if (rsp.guarda_x < 1.0f) {
        rsp.guarda_x = 1.0f;
    }
    if (rsp.guarda_y < 1.0f) {
        rsp.guarda_y = 1.0f;
    }
}

static void normalizar(float v[3])
{
    float l = v[0] * v[0] + v[1] * v[1] + v[2] * v[2];

    if (l > 1e-12f) {
        l = 1.0f / sqrtf(l);
        v[0] *= l;
        v[1] *= l;
        v[2] *= l;
    }
}

/* Lleva una direccion del espacio de la vista al del modelo con la traspuesta de la matriz. */
static void direccion_a_modelo(const s8 d[3], float salida[3])
{
    float (*m)[4] = rsp.modelo[rsp.profundidad_modelo];
    float x = (float) d[0];
    float y = (float) d[1];
    float z = (float) d[2];

    salida[0] = m[0][0] * x + m[0][1] * y + m[0][2] * z;
    salida[1] = m[1][0] * x + m[1][1] * y + m[1][2] * z;
    salida[2] = m[2][0] * x + m[2][1] * y + m[2][2] * z;
    normalizar(salida);
}

static void preparar_luces(void)
{
    int i;

    for (i = 0; i < rsp.num_luces && i < MAX_LUCES; i++) {
        direccion_a_modelo(rsp.luces[i].direccion, rsp.luces_modelo[i]);
    }
    direccion_a_modelo(rsp.mirar[0], rsp.mirar_modelo[0]);
    direccion_a_modelo(rsp.mirar[1], rsp.mirar_modelo[1]);
    rsp.luces_validas = 1;
}

static inline u8 saturar(float v)
{
    if (v <= 0.0f) {
        return 0;
    }
    if (v >= 255.0f) {
        return 255;
    }
    return (u8) (v + 0.5f);
}

static void iluminar(VerticeRsp *d, const Vtx_tn *v)
{
    const LuzRsp *ambiente = &rsp.luces[rsp.num_luces < MAX_LUCES ? rsp.num_luces : MAX_LUCES];
    float n[3];
    float r = ambiente->color[0];
    float g = ambiente->color[1];
    float b = ambiente->color[2];
    int i;

    n[0] = (float) v->n[0] * (1.0f / 127.0f);
    n[1] = (float) v->n[1] * (1.0f / 127.0f);
    n[2] = (float) v->n[2] * (1.0f / 127.0f);
    for (i = 0; i < rsp.num_luces && i < MAX_LUCES; i++) {
        const float *l = rsp.luces_modelo[i];
        float intensidad = n[0] * l[0] + n[1] * l[1] + n[2] * l[2];

        if (intensidad > 0.0f) {
            r += rsp.luces[i].color[0] * intensidad;
            g += rsp.luces[i].color[1] * intensidad;
            b += rsp.luces[i].color[2] * intensidad;
        }
    }
    d->r = saturar(r);
    d->g = saturar(g);
    d->b = saturar(b);
    d->a = v->a;

    if (rsp.modo_geometria & G_TEXTURE_GEN) {
        float x;
        float y;

        normalizar(n);
        x = n[0] * rsp.mirar_modelo[0][0] + n[1] * rsp.mirar_modelo[0][1] + n[2] * rsp.mirar_modelo[0][2];
        y = n[0] * rsp.mirar_modelo[1][0] + n[1] * rsp.mirar_modelo[1][1] + n[2] * rsp.mirar_modelo[1][2];
        if (rsp.modo_geometria & G_TEXTURE_GEN_LINEAR) {
            if (x < -1.0f) {
                x = -1.0f;
            } else if (x > 1.0f) {
                x = 1.0f;
            }
            if (y < -1.0f) {
                y = -1.0f;
            } else if (y > 1.0f) {
                y = 1.0f;
            }
            d->s = acosf(-x) * (32768.0f / 3.14159265f) * rsp.textura_escala_s;
            d->t = acosf(-y) * (32768.0f / 3.14159265f) * rsp.textura_escala_t;
        } else {
            d->s = (x + 1.0f) * 16384.0f * rsp.textura_escala_s;
            d->t = (y + 1.0f) * 16384.0f * rsp.textura_escala_t;
        }
    }
}

static inline u16 codigos_recorte(const VerticeRsp *v)
{
    u16 c = 0;
    float gx = rsp.guarda_x * v->w;
    float gy = rsp.guarda_y * v->w;

    if (v->z < -v->w) {
        c |= RECORTE_CERCA;
    }
    if (v->x > gx) {
        c |= RECORTE_GUARDA_X_MAS;
    }
    if (v->x < -gx) {
        c |= RECORTE_GUARDA_X_MEN;
    }
    if (v->y > gy) {
        c |= RECORTE_GUARDA_Y_MAS;
    }
    if (v->y < -gy) {
        c |= RECORTE_GUARDA_Y_MEN;
    }
    if (v->x > v->w) {
        c |= RECORTE_X_MAS;
    }
    if (v->x < -v->w) {
        c |= RECORTE_X_MEN;
    }
    if (v->y > v->w) {
        c |= RECORTE_Y_MAS;
    }
    if (v->y < -v->w) {
        c |= RECORTE_Y_MEN;
    }
    if (v->z > v->w) {
        c |= RECORTE_LEJOS;
    }
    return c;
}

/* Posicion del vertice por la MVP: (x, y, z, 1) * M, con M por filas (la fila 3 es la traslacion).
 * En el EE lo hace la VU0 en modo macro: la posicion s16 pasa a palabras con PEXTLH y PSRAW, a
 * coma flotante con VITOF0 y se multiplica con una instruccion por fila; el resultado (x, y, z, w)
 * se guarda de una vez en el vertice, alineado a 16. La VU0 no la usa ninguna otra parte del
 * juego, asi que no hace falta guardar sus registros. */
static inline void transformar(const float m[4][4], const Vtx_t *v, VerticeRsp *d)
{
#ifdef _EE
    __asm__ __volatile__(
        "lqc2     $vf1, 0x00(%0)\n"
        "lqc2     $vf2, 0x10(%0)\n"
        "lqc2     $vf3, 0x20(%0)\n"
        "lqc2     $vf4, 0x30(%0)\n"
        "ld       $8, 0(%1)\n"
        "pextlh   $8, $8, $0\n"
        "psraw    $8, $8, 16\n"
        "qmtc2    $8, $vf5\n"
        "vitof0   $vf5, $vf5\n"
        "vmulaw   $ACC, $vf4, $vf0\n"
        "vmaddax  $ACC, $vf1, $vf5\n"
        "vmadday  $ACC, $vf2, $vf5\n"
        "vmaddz   $vf6, $vf3, $vf5\n"
        "sqc2     $vf6, 0x00(%2)\n"
        :
        : "r"(m), "r"(v), "r"(d)
        : "$8", "memory");
#else
    float x = (float) v->ob[0];
    float y = (float) v->ob[1];
    float z = (float) v->ob[2];

    d->x = x * m[0][0] + y * m[1][0] + z * m[2][0] + m[3][0];
    d->y = x * m[0][1] + y * m[1][1] + z * m[2][1] + m[3][1];
    d->z = x * m[0][2] + y * m[1][2] + z * m[2][2] + m[3][2];
    d->w = x * m[0][3] + y * m[1][3] + z * m[2][3] + m[3][3];
#endif
}

/* La banda de guarda depende del viewport y de la escala del framebuffer: se recalcula solo si
 * cambian. */
static void revisar_guarda(void)
{
    static float entradas[6] = { -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f };

    if (entradas[0] != rsp.vista_escala[0] || entradas[1] != rsp.vista_escala[1] ||
        entradas[2] != rsp.vista_traslado[0] || entradas[3] != rsp.vista_traslado[1] || entradas[4] != rdp.escala_x ||
        entradas[5] != rdp.escala_y) {
        entradas[0] = rsp.vista_escala[0];
        entradas[1] = rsp.vista_escala[1];
        entradas[2] = rsp.vista_traslado[0];
        entradas[3] = rsp.vista_traslado[1];
        entradas[4] = rdp.escala_x;
        entradas[5] = rdp.escala_y;
        calcular_guarda();
    }
}

void rsp_cargar_vertices(u32 direccion, u32 cantidad, u32 primero)
{
    const Vtx *origen = (const Vtx *) direccion_rsp(direccion);
    u32 i;
    int luz = (rsp.modo_geometria & G_LIGHTING) != 0;
    int niebla = (rsp.modo_geometria & G_FOG) != 0;
    float escala_s = rsp.textura_escala_s;
    float escala_t = rsp.textura_escala_t;
    float niebla_multiplicador = (float) rsp.niebla_multiplicador;
    float niebla_desplazamiento = (float) rsp.niebla_desplazamiento;

    if (!rsp.mvp_valida) {
        multiplicar(rsp.mvp, rsp.modelo[rsp.profundidad_modelo], rsp.proyeccion);
        rsp.mvp_valida = 1;
    }
    if (luz && !rsp.luces_validas) {
        preparar_luces();
    }
    revisar_guarda();
    /* Vertices en una direccion mala (un modelo sin datos): quedan detras del plano cercano y
     * fuera de la pantalla para que sus triangulos se descarten o se recorten. */
    if (!datos_rsp_validos(origen, cantidad * sizeof(Vtx))) {
        for (i = 0; i < cantidad && primero + i < MAX_VERTICES_RSP; i++) {
            VerticeRsp *d = &rsp.vertices[primero + i];

            memset(d, 0, sizeof(*d));
            d->z = -2.0f;
            d->w = 1.0f;
            d->recorte = RECORTE_PANTALLA | RECORTE_CERCA;
        }
        estadisticas_gbi.vertices += cantidad;
        return;
    }
    for (i = 0; i < cantidad && primero + i < MAX_VERTICES_RSP; i++) {
        const Vtx_t *v = &origen[i].v;
        VerticeRsp *d = &rsp.vertices[primero + i];

        transformar(rsp.mvp, v, d);
        d->s = (float) v->tc[0] * escala_s;
        d->t = (float) v->tc[1] * escala_t;
        if (luz) {
            iluminar(d, &origen[i].n);
        } else {
            d->r = v->cn[0];
            d->g = v->cn[1];
            d->b = v->cn[2];
            d->a = v->cn[3];
        }
        if (niebla) {
            float w = (d->w > W_MINIMO) ? d->w : W_MINIMO;
            float f = (d->z / w) * niebla_multiplicador + niebla_desplazamiento;

            d->a = saturar(f);
        }
        d->recorte = codigos_recorte(d);
        d->version_proyeccion = 0;
    }
    estadisticas_gbi.vertices += cantidad;
}

int rsp_lista_fuera(u32 primero, u32 ultimo)
{
    u32 comun = RECORTE_PANTALLA | RECORTE_CERCA;
    u32 i;

    for (i = primero; i <= ultimo && i < MAX_VERTICES_RSP; i++) {
        comun &= rsp.vertices[i].recorte;
        if (comun == 0) {
            return 0;
        }
    }
    return comun != 0;
}

static inline void interpolar(VerticeRsp *r, const VerticeRsp *a, const VerticeRsp *b, float t)
{
    r->x = a->x + (b->x - a->x) * t;
    r->y = a->y + (b->y - a->y) * t;
    r->z = a->z + (b->z - a->z) * t;
    r->w = a->w + (b->w - a->w) * t;
    r->s = a->s + (b->s - a->s) * t;
    r->t = a->t + (b->t - a->t) * t;
    r->r = (u8) ((float) a->r + ((float) b->r - (float) a->r) * t + 0.5f);
    r->g = (u8) ((float) a->g + ((float) b->g - (float) a->g) * t + 0.5f);
    r->b = (u8) ((float) a->b + ((float) b->b - (float) a->b) * t + 0.5f);
    r->a = (u8) ((float) a->a + ((float) b->a - (float) a->a) * t + 0.5f);
    r->version_proyeccion = 0;
}

/* Distancia con signo a cada plano de recorte (positiva dentro). */
static inline float distancia_plano(const VerticeRsp *v, int plano)
{
    switch (plano) {
        case 0:
            return v->z + v->w;
        case 1:
            return rsp.guarda_x * v->w - v->x;
        case 2:
            return rsp.guarda_x * v->w + v->x;
        case 3:
            return rsp.guarda_y * v->w - v->y;
        default:
            return rsp.guarda_y * v->w + v->y;
    }
}

static int recortar_plano(VerticeRsp *entrada, int n, VerticeRsp *salida, int plano)
{
    int resultado = 0;
    int i;

    for (i = 0; i < n; i++) {
        const VerticeRsp *a = &entrada[i];
        const VerticeRsp *b = &entrada[(i + 1) % n];
        float da = distancia_plano(a, plano);
        float db = distancia_plano(b, plano);

        if (da >= 0.0f) {
            salida[resultado++] = *a;
        }
        if ((da >= 0.0f) != (db >= 0.0f) && resultado < MAX_POLIGONO) {
            interpolar(&salida[resultado++], a, b, da / (da - db));
        }
        if (resultado >= MAX_POLIGONO) {
            break;
        }
    }
    return resultado;
}

static void dibujar_recortado(const VerticeRsp *a, const VerticeRsp *b, const VerticeRsp *c, u16 planos)
{
    VerticeRsp poligono[2][MAX_POLIGONO];
    int actual = 0;
    int n = 3;
    int plano;
    int i;

    poligono[0][0] = *a;
    poligono[0][1] = *b;
    poligono[0][2] = *c;
    for (plano = 0; plano < 5 && n >= 3; plano++) {
        if (!(planos & (1u << plano))) {
            continue;
        }
        n = recortar_plano(poligono[actual], n, poligono[actual ^ 1], plano);
        actual ^= 1;
    }
    if (n < 3) {
        return;
    }
    if (!(rsp.modo_geometria & G_SHADING_SMOOTH)) {
        for (i = 0; i < n; i++) {
            poligono[actual][i].r = a->r;
            poligono[actual][i].g = a->g;
            poligono[actual][i].b = a->b;
            poligono[actual][i].a = a->a;
        }
    }
    for (i = 1; i + 1 < n; i++) {
        rdp_triangulo(&poligono[actual][0], &poligono[actual][i], &poligono[actual][i + 1]);
    }
    estadisticas_gbi.triangulos_recortados++;
}

/* Signo de la orientacion en pantalla: determinante de (x, y, w) de los tres vertices. */
static inline float orientacion(const VerticeRsp *a, const VerticeRsp *b, const VerticeRsp *c)
{
    return a->x * (b->y * c->w - c->y * b->w) - a->y * (b->x * c->w - c->x * b->w) + a->w * (b->x * c->y - c->x * b->y);
}

void rsp_triangulo(u32 ia, u32 ib, u32 ic)
{
    const VerticeRsp *a;
    const VerticeRsp *b;
    const VerticeRsp *c;
    u16 todos;
    u16 alguno;
    u32 cara = rsp.modo_geometria & G_CULL_BOTH;

    if (ia >= MAX_VERTICES_RSP || ib >= MAX_VERTICES_RSP || ic >= MAX_VERTICES_RSP) {
        return;
    }
    a = &rsp.vertices[ia];
    b = &rsp.vertices[ib];
    c = &rsp.vertices[ic];
    estadisticas_gbi.triangulos++;

    todos = a->recorte & b->recorte & c->recorte;
    if (todos & (RECORTE_PANTALLA | RECORTE_CERCA | RECORTE_GUARDA)) {
        estadisticas_gbi.triangulos_descartados++;
        return;
    }
    if (cara) {
        float o = orientacion(a, b, c);

        if (((cara & G_CULL_BACK) && o <= 0.0f) || ((cara & G_CULL_FRONT) && o >= 0.0f)) {
            estadisticas_gbi.triangulos_descartados++;
            return;
        }
    }
    alguno = (a->recorte | b->recorte | c->recorte) & (RECORTE_CERCA | RECORTE_GUARDA);
    if (alguno) {
        dibujar_recortado(a, b, c, alguno);
        return;
    }
    if (!(rsp.modo_geometria & G_SHADING_SMOOTH)) {
        VerticeRsp vb = *b;
        VerticeRsp vc = *c;

        vb.r = vc.r = a->r;
        vb.g = vc.g = a->g;
        vb.b = vc.b = a->b;
        vb.a = vc.a = a->a;
        rdp_triangulo(a, &vb, &vc);
        return;
    }
    rdp_triangulo(a, b, c);
}

/* Linea 3D: un cuadrilatero con el ancho pedido en pixeles, perpendicular a la linea en pantalla. */
void rsp_linea(u32 ia, u32 ib, u32 ancho)
{
    VerticeRsp q[4];
    const VerticeRsp *a;
    const VerticeRsp *b;
    float dx;
    float dy;
    float l;
    float mitad = ((float) ancho + 1.0f) * 0.5f;
    float nx;
    float ny;

    if (ia >= MAX_VERTICES_RSP || ib >= MAX_VERTICES_RSP) {
        return;
    }
    a = &rsp.vertices[ia];
    b = &rsp.vertices[ib];
    if (a->w < W_MINIMO || b->w < W_MINIMO) {
        return;
    }
    dx = (b->x / b->w - a->x / a->w) * rsp.vista_escala[0];
    dy = (b->y / b->w - a->y / a->w) * -rsp.vista_escala[1];
    l = sqrtf(dx * dx + dy * dy);
    if (l < 1e-6f) {
        return;
    }
    nx = -dy / l * mitad / rsp.vista_escala[0];
    ny = dx / l * mitad / -rsp.vista_escala[1];
    q[0] = *a;
    q[1] = *a;
    q[2] = *b;
    q[3] = *b;
    q[0].x += nx * a->w;
    q[0].y += ny * a->w;
    q[1].x -= nx * a->w;
    q[1].y -= ny * a->w;
    q[2].x -= nx * b->w;
    q[2].y -= ny * b->w;
    q[3].x += nx * b->w;
    q[3].y += ny * b->w;
    rdp_triangulo(&q[0], &q[1], &q[2]);
    rdp_triangulo(&q[0], &q[2], &q[3]);
}
