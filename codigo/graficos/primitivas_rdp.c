#include <tamtypes.h>
#include <string.h>

#include <ultra64.h>
#include <PR/gbi.h>

#include "graficos/estado_gbi.h"
#include "graficos/combinador_color.h"
#include "graficos/memoria_texturas.h"
#include "graficos/cache_texturas.h"
#include "graficos/vi_ps2.h"
#include "depuracion/medidor_rendimiento.h"

/* Rasterizacion: los triangulos que salen del RSP se proyectan a pixeles del GS y se juntan en
 * lotes con el mismo estado; al cambiar el estado el lote se dibuja con las pasadas del plan del
 * combinador. Los rectangulos (texturados y de relleno) se dibujan como sprites. */

#define MAX_LOTE            512
#define W_MINIMO            1e-5f
#define Z_MAXIMA_GS         16777215.0f
#define Z_MAXIMA_N64        1023.0f
#define Z_MAXIMA_PRIMITIVA  32767.0f
#define TT_IA16             3

typedef struct {
    float x, y;
    u32 z;
    float s, t, q;      /* texeles divididos por w y 1/w */
    u8 sombra[4];
} VerticeLote;

typedef struct {
    int valida;
    TexturaGs normal;
    TexturaGs blanca;
    int hay_normal;
    int hay_blanca;
} TexturasPlan;

EstadoRdp rdp;

extern s32 z_buffer;

static VerticeLote lote[MAX_LOTE * 3];
static int triangulos_lote;
static PlanCombinador plan_triangulos;
static TexturasPlan texturas_triangulos;
static int plan_valido;
static int cuadro_abierto;

/* Todo lo que lee combinador_compilar: si no cambio desde el ultimo plan de triangulos, el plan (y
 * el estado del combinador que usa al colorear los vertices) sigue sirviendo. Los rectangulos
 * compilan sus propios planes y lo invalidan. */
#define PALABRAS_CLAVE_PLAN 15

static u32 clave_plan[PALABRAS_CLAVE_PLAN];
static int clave_plan_valida;

/* Lo que decide la proyeccion de un vertice aparte del viewport y la escala (que la invalidan
 * directamente): el tile de render, la perspectiva y el desplazamiento y el sesgo del plan. */
#define PALABRAS_CLAVE_PROYECCION 4

static u32 clave_proyeccion[PALABRAS_CLAVE_PROYECCION];

/* Un vertice del bufer del RSP suele estar en varios triangulos: su proyeccion se guarda con la
 * version del estado que la determina (modos, tile, plan, viewport) y se reutiliza mientras no
 * cambie. Cargar o modificar el vertice pone su version a 0. */
static u32 version_proyeccion = 1;

static void nueva_version_proyeccion(void)
{
    if (++version_proyeccion == 0) {
        int i;

        for (i = 0; i < MAX_VERTICES_RSP; i++) {
            rsp.vertices[i].version_proyeccion = 0;
        }
        version_proyeccion = 1;
    }
}

void rdp_reiniciar(void)
{
    memset(&rdp, 0, sizeof(rdp));
    rdp.tijera[2] = 320 << 2;
    rdp.tijera[3] = 240 << 2;
    rdp.escala_x = (float) GS_ANCHO / 320.0f;
    rdp.escala_y = (float) GS_ALTO / 240.0f;
    rdp.buffer_gs = -1;
    triangulos_lote = 0;
    plan_valido = 0;
    clave_plan_valida = 0;
    memset(clave_proyeccion, 0xFF, sizeof(clave_proyeccion));
    cuadro_abierto = 0;
}

int rdp_cuadro_abierto(void)
{
    return cuadro_abierto;
}

/* Todo lo que se envia al GS va dentro de un cuadro: si la lista no fijo aun la imagen de color se
 * dibuja en el buffer que no esta en pantalla. */
static void asegurar_cuadro(void)
{
    if (!cuadro_abierto) {
        if (rdp.buffer_gs < 0) {
            rdp.buffer_gs = vi_buffer_para_imagen(0);
        }
        gs_comenzar_cuadro(rdp.buffer_gs);
        cache_texturas_comenzar_cuadro();
        cuadro_abierto = 1;
    }
}

void rdp_terminar_cuadro(void)
{
    rdp_vaciar();
    if (cuadro_abierto) {
#ifdef GE_DEBUG
        panel_rendimiento_dibujar();
#endif
        gs_terminar_cuadro();
        cuadro_abierto = 0;
    }
}

/* Un cambio de estado cierra el lote y obliga a revisar el plan. Las proyecciones guardadas solo se
 * descartan si cambia algo de lo que dependen (preparar_plan lo comprueba). */
void rdp_cambio_estado(void)
{
    if (triangulos_lote > 0) {
        rdp_vaciar();
    }
    plan_valido = 0;
}

/* El viewport no cambia el plan pero si la proyeccion. */
void rdp_cambio_vista(void)
{
    nueva_version_proyeccion();
}

void rdp_fijar_tijera(u32 w0, u32 w1)
{
    u32 x0 = (w0 >> 12) & 0xFFF;
    u32 y0 = w0 & 0xFFF;
    u32 x1 = (w1 >> 12) & 0xFFF;
    u32 y1 = w1 & 0xFFF;

    if (x0 == rdp.tijera[0] && y0 == rdp.tijera[1] && x1 == rdp.tijera[2] && y1 == rdp.tijera[3]) {
        return;
    }
    rdp_cambio_estado();
    rdp.tijera[0] = x0;
    rdp.tijera[1] = y0;
    rdp.tijera[2] = x1;
    rdp.tijera[3] = y1;
}

void rdp_fijar_imagen_color(u32 w0, u32 w1)
{
    u32 direccion = (u32) direccion_rsp(w1);
    u32 ancho = (w0 & 0xFFF) + 1;

    rdp_cambio_estado();
    rdp.imagen_color = direccion;
    rdp.imagen_color_ancho = ancho;
    if (direccion == (u32) z_buffer || direccion == rdp.imagen_z) {
        rdp.destino_es_z = 1;
        return;
    }
    rdp.destino_es_z = 0;
    rdp.escala_x = (float) GS_ANCHO / (float) ancho;
    rdp.escala_y = (float) GS_ALTO / ((float) ancho * 0.75f);
    nueva_version_proyeccion();
    if (!cuadro_abierto) {
        rdp.buffer_gs = vi_buffer_para_imagen(direccion);
    } else {
        vi_buffer_para_imagen(direccion);
    }
}

static int tlut_ia16(void)
{
    return ((rdp.modo_h >> G_MDSFT_TEXTLUT) & 3) == TT_IA16;
}

static void obtener_texturas(const PlanCombinador *plan, int tile, TexturasPlan *t)
{
    int i;

    t->hay_normal = 0;
    t->hay_blanca = 0;
    for (i = 0; i < plan->pasadas; i++) {
        if (plan->pasada[i].textura == TEXTURA_NORMAL && !t->hay_normal) {
            t->hay_normal = cache_texturas_obtener(tile, tlut_ia16(), 0, &t->normal);
        } else if (plan->pasada[i].textura == TEXTURA_BLANCA && !t->hay_blanca) {
            t->hay_blanca = cache_texturas_obtener(tile, tlut_ia16(), 1, &t->blanca);
        }
    }
    t->valida = 1;
}

static inline int palabras_iguales(const u32 *a, const u32 *b, int n)
{
    int i;

    for (i = 0; i < n; i++) {
        if (a[i] != b[i]) {
            return 0;
        }
    }
    return 1;
}

static void construir_clave_plan(u32 *k, int con_z)
{
    k[0] = rdp.modo_h;
    k[1] = rdp.modo_l;
    k[2] = rdp.combinador_w0;
    k[3] = rdp.combinador_w1;
    memcpy(&k[4], rdp.primitivo, 4);
    memcpy(&k[5], rdp.entorno, 4);
    memcpy(&k[6], rdp.niebla, 4);
    memcpy(&k[7], rdp.mezcla, 4);
    k[8] = (u32) rdp.primitivo_lod | ((u32) con_z << 8);
    k[9] = rdp.tijera[0];
    k[10] = rdp.tijera[1];
    k[11] = rdp.tijera[2];
    k[12] = rdp.tijera[3];
    memcpy(&k[13], &rdp.escala_x, 4);
    memcpy(&k[14], &rdp.escala_y, 4);
}

static void revisar_proyeccion(void)
{
    const Tile *t = &estado_tmem.tiles[rsp.textura_tile & 7];
    u32 k[PALABRAS_CLAVE_PROYECCION];

    k[0] = (u32) t->shifts | ((u32) t->shiftt << 8) | ((u32) rsp.textura_tile << 16) |
           (((rdp.modo_h >> G_MDSFT_TEXTPERSP) & 1) << 24);
    k[1] = (u32) t->uls | ((u32) t->ult << 16);
    memcpy(&k[2], &plan_triangulos.desplazamiento_texel, 4);
    k[3] = plan_triangulos.sesgo_z;
    if (!palabras_iguales(k, clave_proyeccion, PALABRAS_CLAVE_PROYECCION)) {
        memcpy(clave_proyeccion, k, sizeof(k));
        nueva_version_proyeccion();
    }
}

static void preparar_plan(void)
{
    u32 clave[PALABRAS_CLAVE_PLAN];
    int con_z;

    if (plan_valido) {
        return;
    }
    asegurar_cuadro();
    con_z = (rsp.modo_geometria & G_ZBUFFER) != 0;
    construir_clave_plan(clave, con_z);
    if (!clave_plan_valida || !palabras_iguales(clave, clave_plan, PALABRAS_CLAVE_PLAN)) {
        combinador_compilar(&plan_triangulos, con_z, 0);
        memcpy(clave_plan, clave, sizeof(clave));
        clave_plan_valida = 1;
    }
    obtener_texturas(&plan_triangulos, rsp.textura_tile, &texturas_triangulos);
    revisar_proyeccion();
    plan_valido = 1;
}

/* Coordenada de textura en texeles del tile: desplazamiento de nivel (shift) y origen del tile. */
static inline float texel_tile(float c, u32 desplazamiento, u16 origen)
{
    if (desplazamiento > 0 && desplazamiento <= 10) {
        c *= 1.0f / (float) (1 << desplazamiento);
    } else if (desplazamiento > 10) {
        c *= (float) (1 << (16 - desplazamiento));
    }
    return c - (float) origen * 0.25f;
}

static inline u32 z_gs(float zn, u32 sesgo)
{
    float z;
    u32 r;

    if (zn < 0.0f) {
        zn = 0.0f;
    } else if (zn > 1.0f) {
        zn = 1.0f;
    }
    z = (1.0f - zn) * Z_MAXIMA_GS;
    r = (u32) z + sesgo;
    return r > 0xFFFFFF ? 0xFFFFFF : r;
}

static void calcular_proyeccion(const VerticeRsp *v, ProyeccionRsp *p)
{
    const Tile *tile = &estado_tmem.tiles[rsp.textura_tile & 7];
    float w = v->w > W_MINIMO ? v->w : W_MINIMO;
    float iw = 1.0f / w;
    float xs = v->x * iw * rsp.vista_escala[0] + rsp.vista_traslado[0];
    float ys = v->y * iw * rsp.vista_escala[1] + rsp.vista_traslado[1];
    float zs = v->z * iw * rsp.vista_escala[2] + rsp.vista_traslado[2];
    float s;
    float t;

    p->x = xs * rdp.escala_x;
    p->y = ys * rdp.escala_y;
    p->z = z_gs(zs * (1.0f / Z_MAXIMA_N64), plan_triangulos.sesgo_z);
    s = texel_tile(v->s * (1.0f / 32.0f), tile->shifts, tile->uls) + plan_triangulos.desplazamiento_texel;
    t = texel_tile(v->t * (1.0f / 32.0f), tile->shiftt, tile->ult) + plan_triangulos.desplazamiento_texel;
    if ((rdp.modo_h >> G_MDSFT_TEXTPERSP) & 1) {
        p->s = s * iw;
        p->t = t * iw;
        p->q = iw;
    } else {
        p->s = s;
        p->t = t;
        p->q = 1.0f;
    }
}

static void proyectar(const VerticeRsp *v, VerticeLote *p)
{
    ProyeccionRsp calculada;
    const ProyeccionRsp *r = &calculada;

    if (v >= rsp.vertices && v < rsp.vertices + MAX_VERTICES_RSP) {
        VerticeRsp *propio = &rsp.vertices[v - rsp.vertices];

        if (propio->version_proyeccion != version_proyeccion) {
            calcular_proyeccion(propio, &propio->proyeccion);
            propio->version_proyeccion = version_proyeccion;
        }
        r = &propio->proyeccion;
    } else {
        calcular_proyeccion(v, &calculada);
    }
    p->x = r->x;
    p->y = r->y;
    p->z = r->z;
    p->s = r->s;
    p->t = r->t;
    p->q = r->q;
    p->sombra[0] = v->r;
    p->sombra[1] = v->g;
    p->sombra[2] = v->b;
    p->sombra[3] = v->a;
}

void rdp_triangulo(const VerticeRsp *a, const VerticeRsp *b, const VerticeRsp *c)
{
    VerticeLote *p;

    preparar_plan();
    if (triangulos_lote >= MAX_LOTE) {
        rdp_vaciar();
    }
    p = &lote[triangulos_lote * 3];
    proyectar(a, &p[0]);
    proyectar(b, &p[1]);
    proyectar(c, &p[2]);
    triangulos_lote++;
}

/* Registros de textura de una pasada; devuelve 0 si la pasada necesita una textura que no hay. */
static int estado_pasada(const PlanCombinador *plan, const TexturasPlan *t, int pasada, EstadoGs *e,
                         float *inverso_ancho, float *inverso_alto)
{
    const PasadaGs *p = &plan->pasada[pasada];
    const TexturaGs *textura = NULL;

    *e = p->gs;
    if (p->textura == TEXTURA_NORMAL && t->hay_normal) {
        textura = &t->normal;
    } else if (p->textura == TEXTURA_BLANCA && t->hay_blanca) {
        textura = &t->blanca;
    } else if (p->textura != TEXTURA_NINGUNA) {
        e->prim &= ~GS_PRIM_TME;
        return pasada == 0;
    }
    if (textura != NULL) {
        e->tex0 = textura->tex0 | ((u64) (p->tcc != 0) << 34) | ((u64) (p->decal ? 1 : 0) << 35);
        e->clamp = textura->clamp;
        *inverso_ancho = 1.0f / (float) textura->ancho;
        *inverso_alto = 1.0f / (float) textura->alto;
    }
    return 1;
}

static inline void vertice_gs(const PlanCombinador *plan, int pasada, const VerticeLote *v, float ia, float il,
                              VerticeGs *o)
{
    o->x = v->x;
    o->y = v->y;
    o->z = v->z;
    o->s = v->s * ia;
    o->t = v->t * il;
    o->q = v->q;
    combinador_color(plan, pasada, v->sombra, o);
}

void rdp_vaciar(void)
{
    int pasada;
    int i;

    if (triangulos_lote == 0) {
        return;
    }
    MEDIR_INICIO(MEDIDA_LOTES);
    for (pasada = 0; pasada < plan_triangulos.pasadas; pasada++) {
        EstadoGs e;
        float ia = 1.0f;
        float il = 1.0f;

        if (!estado_pasada(&plan_triangulos, &texturas_triangulos, pasada, &e, &ia, &il)) {
            continue;
        }
        if (pasada > 0) {
            estadisticas_gbi.pasadas_extra += triangulos_lote;
        }
        gs_aplicar_estado(&e);
        for (i = 0; i < triangulos_lote; i++) {
            VerticeGs v[3];

            vertice_gs(&plan_triangulos, pasada, &lote[i * 3 + 0], ia, il, &v[0]);
            vertice_gs(&plan_triangulos, pasada, &lote[i * 3 + 1], ia, il, &v[1]);
            vertice_gs(&plan_triangulos, pasada, &lote[i * 3 + 2], ia, il, &v[2]);
            gs_triangulo(&v[0], &v[1], &v[2]);
        }
    }
    triangulos_lote = 0;
    MEDIR_FIN(MEDIDA_LOTES);
}

static u32 z_primitiva(void)
{
    return z_gs((float) rdp.primitivo_z * (1.0f / Z_MAXIMA_PRIMITIVA), 0);
}

/* Pixeles que cubre un rectangulo del RDP: en uno y dos ciclos las filas y columnas enteras de
 * [ul, lr) (lr = 16.75 dibuja solo la fila 16); en copia y relleno el borde inferior derecho se
 * incluye. Hay que redondear antes de escalar al GS: el fondo del menu son 299 rectangulos de una
 * fila con lr = fila + 0.75 y, escalados sin redondear, dejaban un hueco entre cada dos. */
static inline float techo(float v)
{
    float e = (float) (s32) v;

    return (e < v) ? e + 1.0f : e;
}

static inline float suelo(float v)
{
    float e = (float) (s32) v;

    return (e > v) ? e - 1.0f : e;
}

static void pixeles_rectangulo(u32 ciclo, float *x0, float *y0, float *x1, float *y1)
{
    if (ciclo >= 2) {
        *x0 = suelo(*x0);
        *y0 = suelo(*y0);
        *x1 = suelo(*x1) + 1.0f;
        *y1 = suelo(*y1) + 1.0f;
    } else {
        *x0 = techo(*x0);
        *y0 = techo(*y0);
        *x1 = techo(*x1);
        *y1 = techo(*y1);
    }
}

/* Rectangulo texturado (TEXRECT y TEXRECTFLIP): esquinas en 10.2, s y t en 10.5 en la esquina
 * superior izquierda y pendientes en 5.10 por pixel. */
void rdp_rectangulo_textura(u32 w0, u32 w1, u32 st, u32 dsdt, int girado)
{
    PlanCombinador plan;
    TexturasPlan texturas;
    u32 ciclo = (rdp.modo_h >> G_MDSFT_CYCLETYPE) & 3;
    int tile = (int) ((w1 >> 24) & 7);
    const Tile *t = &estado_tmem.tiles[tile];
    float x0 = (float) ((w1 >> 12) & 0xFFF) * 0.25f;
    float y0 = (float) (w1 & 0xFFF) * 0.25f;
    float x1 = (float) ((w0 >> 12) & 0xFFF) * 0.25f;
    float y1 = (float) (w0 & 0xFFF) * 0.25f;
    float s0 = (float) (s16) (st >> 16) * (1.0f / 32.0f);
    float t0 = (float) (s16) (st & 0xFFFF) * (1.0f / 32.0f);
    float dsdx = (float) (s16) (dsdt >> 16) * (1.0f / 1024.0f);
    float dtdy = (float) (s16) (dsdt & 0xFFFF) * (1.0f / 1024.0f);
    int con_z = (rdp.modo_l & G_ZS_PRIM) != 0;
    u8 sombra[4] = { 0, 0, 0, 0 };
    int pasada;

    rdp_vaciar();
    asegurar_cuadro();
    pixeles_rectangulo(ciclo, &x0, &y0, &x1, &y1);
    if (ciclo == 2) {
        dsdx *= 0.25f;
    }
    if (x1 <= x0 || y1 <= y0) {
        return;
    }
    combinador_compilar(&plan, con_z, 1);
    obtener_texturas(&plan, tile, &texturas);
    plan_valido = 0;
    clave_plan_valida = 0;

    s0 = texel_tile(s0, t->shifts, t->uls) + plan.desplazamiento_texel;
    t0 = texel_tile(t0, t->shiftt, t->ult) + plan.desplazamiento_texel;

    for (pasada = 0; pasada < plan.pasadas; pasada++) {
        EstadoGs e;
        float ia = 1.0f;
        float il = 1.0f;
        VerticeGs v[4];
        float ancho = x1 - x0;
        float alto = y1 - y0;
        int i;

        if (!estado_pasada(&plan, &texturas, pasada, &e, &ia, &il)) {
            continue;
        }
        gs_aplicar_estado(&e);
        for (i = 0; i < 4; i++) {
            float fx = (i & 1) ? 1.0f : 0.0f;
            float fy = (i & 2) ? 1.0f : 0.0f;
            float s;
            float tt;

            if (girado) {
                s = s0 + fy * alto * dsdx;
                tt = t0 + fx * ancho * dtdy;
            } else {
                s = s0 + fx * ancho * dsdx;
                tt = t0 + fy * alto * dtdy;
            }
            v[i].x = (x0 + fx * ancho) * rdp.escala_x;
            v[i].y = (y0 + fy * alto) * rdp.escala_y;
            v[i].z = con_z ? z_primitiva() : 0;
            v[i].s = s * ia;
            v[i].t = tt * il;
            v[i].q = 1.0f;
            combinador_color(&plan, pasada, sombra, &v[i]);
        }
        if (girado) {
            gs_triangulo(&v[0], &v[1], &v[2]);
            gs_triangulo(&v[1], &v[3], &v[2]);
        } else {
            gs_sprite(&v[0], &v[3]);
        }
    }
    estadisticas_gbi.rectangulos++;
}

/* FILLRECT: borra la Z si la imagen de color es el Z-buffer; si no, rellena con el color de
 * relleno (modo FILL) o con el combinador (modos de uno y dos ciclos). */
void rdp_rectangulo_relleno(u32 w0, u32 w1)
{
    u32 ciclo = (rdp.modo_h >> G_MDSFT_CYCLETYPE) & 3;
    float x0 = (float) ((w1 >> 12) & 0xFFF) * 0.25f;
    float y0 = (float) (w1 & 0xFFF) * 0.25f;
    float x1 = (float) ((w0 >> 12) & 0xFFF) * 0.25f;
    float y1 = (float) (w0 & 0xFFF) * 0.25f;
    PlanCombinador plan;
    u8 sombra[4] = { 0, 0, 0, 0 };

    rdp_vaciar();
    asegurar_cuadro();
    pixeles_rectangulo(ciclo, &x0, &y0, &x1, &y1);
    if (x1 <= x0 || y1 <= y0) {
        return;
    }
    if (rdp.destino_es_z) {
        float filas = 0.0f;

        if (rdp.imagen_color_ancho != 0 && rdp.imagen_color >= rdp.imagen_z) {
            filas = (float) ((rdp.imagen_color - rdp.imagen_z) / (rdp.imagen_color_ancho * 2));
        }
        gs_limpiar_z((int) (x0 * rdp.escala_x), (int) ((y0 + filas) * rdp.escala_y), (int) (x1 * rdp.escala_x + 0.999f),
                     (int) ((y1 + filas) * rdp.escala_y + 0.999f));
        plan_valido = 0;
        estadisticas_gbi.rectangulos++;
        return;
    }
    combinador_compilar(&plan, 0, 1);
    plan_valido = 0;
    clave_plan_valida = 0;
    if (plan.pasadas > 0) {
        EstadoGs e = plan.pasada[0].gs;
        VerticeGs a;
        VerticeGs b;

        /* Un rectangulo de relleno no tiene coordenadas de textura: solo cuenta el color. */
        e.prim &= ~GS_PRIM_TME;
        gs_aplicar_estado(&e);
        memset(&a, 0, sizeof(a));
        a.x = x0 * rdp.escala_x;
        a.y = y0 * rdp.escala_y;
        a.q = 1.0f;
        combinador_color(&plan, 0, sombra, &a);
        b = a;
        b.x = x1 * rdp.escala_x;
        b.y = y1 * rdp.escala_y;
        gs_sprite(&a, &b);
    }
    estadisticas_gbi.rectangulos++;
}
