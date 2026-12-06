#include <stdio.h>
#include <string.h>

#include <ultra64.h>
#include <PR/gbi.h>
#include <gs_gp.h>

#include "graficos/combinador_color.h"

/* Pruebas de la traduccion del combinador y del blender del RDP a pasadas del GS con los modos
 * que usa el juego. */

EstadoRsp rsp;
EstadoRdp rdp;

#define ZBUF_SIN_ESCRITURA 0x1000ull
#define ZBUF_CON_ESCRITURA 0x1001ull

u64 gs_registro_zbuf(int escribir)
{
    return escribir ? ZBUF_CON_ESCRITURA : ZBUF_SIN_ESCRITURA;
}

static int fallos;

#define COMPROBAR(c, ...)                                         \
    do {                                                          \
        if (!(c)) {                                               \
            printf("FALLO %s:%d: ", __FILE__, __LINE__);          \
            printf(__VA_ARGS__);                                  \
            printf("\n");                                         \
            fallos++;                                             \
        }                                                         \
    } while (0)

#define CAMPO_TEST_ATE(t)    ((u32) ((t) & 1))
#define CAMPO_TEST_AREF(t)   ((u32) (((t) >> 4) & 0xFF))
#define CAMPO_TEST_ZTST(t)   ((u32) (((t) >> 17) & 3))
#define CAMPO_ALPHA_A(a)     ((u32) ((a) & 3))
#define CAMPO_ALPHA_B(a)     ((u32) (((a) >> 2) & 3))
#define CAMPO_ALPHA_C(a)     ((u32) (((a) >> 4) & 3))
#define CAMPO_ALPHA_D(a)     ((u32) (((a) >> 6) & 3))
#define CAMPO_ALPHA_FIX(a)   ((u32) (((a) >> 32) & 0xFF))

static void reiniciar_rdp(u32 modo_h, u32 modo_l, const Gfx *combinador)
{
    memset(&rdp, 0, sizeof(rdp));
    rdp.modo_h = modo_h;
    rdp.modo_l = modo_l;
    rdp.combinador_w0 = combinador->words.w0;
    rdp.combinador_w1 = combinador->words.w1;
    rdp.tijera[2] = 320 << 2;
    rdp.tijera[3] = 240 << 2;
    rdp.escala_x = 2.0f;
    rdp.escala_y = 448.0f / 240.0f;
}

static void prueba_sombra(void)
{
    Gfx g;
    PlanCombinador plan;
    VerticeGs v;
    static const u8 sombra[4] = { 10, 20, 30, 255 };

    gDPSetCombineMode(&g, G_CC_SHADE, G_CC_SHADE);
    reiniciar_rdp(G_CYC_1CYCLE, G_RM_OPA_SURF | G_RM_OPA_SURF2, &g);
    combinador_compilar(&plan, 0, 0);
    COMPROBAR(plan.pasadas == 1 && plan.forma_rgb == FORMA_COLOR, "sombra: pasadas %d forma %d", plan.pasadas,
              plan.forma_rgb);
    COMPROBAR(plan.pasada[0].textura == TEXTURA_NINGUNA, "sombra: textura %d", plan.pasada[0].textura);
    COMPROBAR(plan.usa_sombra, "sombra: no usa la sombra");
    COMPROBAR((plan.pasada[0].gs.prim & GS_PRIM_ABE) == 0, "sombra opaca con mezcla");
    COMPROBAR(CAMPO_TEST_ZTST(plan.pasada[0].gs.test) == 1, "sombra sin Z: ztst %u",
              CAMPO_TEST_ZTST(plan.pasada[0].gs.test));
    combinador_color(&plan, 0, sombra, &v);
    COMPROBAR(v.r == 10 && v.g == 20 && v.b == 30 && v.a == 0x80, "sombra: color %u %u %u %u", v.r, v.g, v.b, v.a);
}

static void prueba_modular(void)
{
    Gfx g;
    PlanCombinador plan;
    VerticeGs v;
    static const u8 sombra[4] = { 255, 128, 0, 255 };

    gDPSetCombineMode(&g, G_CC_MODULATERGBA, G_CC_MODULATERGBA);
    reiniciar_rdp(G_CYC_1CYCLE | G_TF_BILERP, G_RM_ZB_OPA_SURF | G_RM_ZB_OPA_SURF2, &g);
    combinador_compilar(&plan, 1, 0);
    COMPROBAR(plan.pasadas == 1 && plan.forma_rgb == FORMA_MODULAR, "modular: pasadas %d forma %d", plan.pasadas,
              plan.forma_rgb);
    COMPROBAR(plan.pasada[0].textura == TEXTURA_NORMAL && plan.pasada[0].tcc, "modular: textura %d tcc %d",
              plan.pasada[0].textura, plan.pasada[0].tcc);
    COMPROBAR(plan.pasada[0].gs.prim & GS_PRIM_TME, "modular sin TME");
    COMPROBAR(plan.filtro && plan.desplazamiento_texel == 0.5f, "modular: filtro %d", plan.filtro);
    COMPROBAR(CAMPO_TEST_ZTST(plan.pasada[0].gs.test) == 2, "modular: ztst %u",
              CAMPO_TEST_ZTST(plan.pasada[0].gs.test));
    COMPROBAR(plan.pasada[0].gs.zbuf == ZBUF_CON_ESCRITURA, "modular: zbuf %llx",
              (unsigned long long) plan.pasada[0].gs.zbuf);
    combinador_color(&plan, 0, sombra, &v);
    COMPROBAR(v.r == 128 && v.g == 64 && v.b == 0 && v.a == 0x80, "modular: color %u %u %u %u", v.r, v.g, v.b, v.a);
}

static void prueba_decal(void)
{
    Gfx g;
    PlanCombinador plan;
    VerticeGs v;
    static const u8 sombra[4] = { 1, 2, 3, 4 };

    gDPSetCombineMode(&g, G_CC_DECALRGBA, G_CC_DECALRGBA);
    reiniciar_rdp(G_CYC_1CYCLE, G_RM_AA_ZB_TEX_EDGE | G_RM_AA_ZB_TEX_EDGE2, &g);
    combinador_compilar(&plan, 1, 0);
    COMPROBAR(plan.forma_rgb == FORMA_MODULAR && !plan.usa_sombra, "decal: forma %d sombra %d", plan.forma_rgb,
              plan.usa_sombra);
    COMPROBAR(CAMPO_TEST_ATE(plan.pasada[0].gs.test) && CAMPO_TEST_AREF(plan.pasada[0].gs.test) == 0x20,
              "borde de textura: ate %u aref %u", CAMPO_TEST_ATE(plan.pasada[0].gs.test),
              CAMPO_TEST_AREF(plan.pasada[0].gs.test));
    combinador_color(&plan, 0, sombra, &v);
    COMPROBAR(v.r == 128 && v.g == 128 && v.b == 128 && v.a == 0x80, "decal: color %u %u %u %u", v.r, v.g, v.b, v.a);
}

static void prueba_mezcla_textura(void)
{
    Gfx g;
    PlanCombinador plan;
    VerticeGs v;
    static const u8 sombra[4] = { 200, 100, 50, 255 };

    gDPSetCombineMode(&g, G_CC_BLENDRGBA, G_CC_BLENDRGBA);
    reiniciar_rdp(G_CYC_1CYCLE, G_RM_OPA_SURF | G_RM_OPA_SURF2, &g);
    combinador_compilar(&plan, 0, 0);
    COMPROBAR(plan.forma_rgb == FORMA_MEZCLAR && plan.pasadas == 2, "mezcla: forma %d pasadas %d", plan.forma_rgb,
              plan.pasadas);
    COMPROBAR(plan.pasada[0].textura == TEXTURA_NINGUNA && plan.pasada[1].textura == TEXTURA_NORMAL,
              "mezcla: texturas %d %d", plan.pasada[0].textura, plan.pasada[1].textura);
    COMPROBAR((plan.pasada[1].gs.prim & (GS_PRIM_ABE | GS_PRIM_TME)) == (GS_PRIM_ABE | GS_PRIM_TME),
              "mezcla: segunda pasada sin ABE/TME");
    COMPROBAR(CAMPO_ALPHA_A(plan.pasada[1].gs.alpha) == 0 && CAMPO_ALPHA_B(plan.pasada[1].gs.alpha) == 1 &&
                  CAMPO_ALPHA_C(plan.pasada[1].gs.alpha) == 0 && CAMPO_ALPHA_D(plan.pasada[1].gs.alpha) == 1,
              "mezcla: ALPHA %llx", (unsigned long long) plan.pasada[1].gs.alpha);
    combinador_color(&plan, 0, sombra, &v);
    COMPROBAR(v.r == 200 && v.g == 100 && v.b == 50, "mezcla base: %u %u %u", v.r, v.g, v.b);
    combinador_color(&plan, 1, sombra, &v);
    COMPROBAR(v.r == 128 && v.g == 128 && v.b == 128 && v.a == 0x80, "mezcla textura: %u %u %u %u", v.r, v.g, v.b,
              v.a);
}

static void prueba_relleno(void)
{
    Gfx g;
    PlanCombinador plan;
    VerticeGs v;
    static const u8 sombra[4] = { 0, 0, 0, 0 };

    gDPSetCombineMode(&g, G_CC_SHADE, G_CC_SHADE);
    reiniciar_rdp(G_CYC_FILL, 0, &g);
    rdp.relleno = (u32) GPACK_RGBA5551(255, 0, 255, 1) << 16 | GPACK_RGBA5551(255, 0, 255, 1);
    combinador_compilar(&plan, 0, 1);
    COMPROBAR(plan.color_fijo == 2 && plan.pasadas == 1, "relleno: fijo %d pasadas %d", plan.color_fijo,
              plan.pasadas);
    combinador_color(&plan, 0, sombra, &v);
    COMPROBAR(v.r == 255 && v.g == 0 && v.b == 255 && v.a == 0x80, "relleno: %u %u %u %u", v.r, v.g, v.b, v.a);
}

static void prueba_translucido(void)
{
    Gfx g;
    PlanCombinador plan;
    VerticeGs v;
    static const u8 sombra[4] = { 255, 255, 255, 128 };

    gDPSetCombineMode(&g, G_CC_SHADE, G_CC_SHADE);
    reiniciar_rdp(G_CYC_1CYCLE, G_RM_XLU_SURF | G_RM_XLU_SURF2, &g);
    combinador_compilar(&plan, 0, 0);
    COMPROBAR(plan.translucido && (plan.pasada[0].gs.prim & GS_PRIM_ABE), "translucido sin mezcla");
    COMPROBAR(CAMPO_ALPHA_A(plan.pasada[0].gs.alpha) == 0 && CAMPO_ALPHA_B(plan.pasada[0].gs.alpha) == 1 &&
                  CAMPO_ALPHA_C(plan.pasada[0].gs.alpha) == 0 && CAMPO_ALPHA_D(plan.pasada[0].gs.alpha) == 1,
              "translucido: ALPHA %llx", (unsigned long long) plan.pasada[0].gs.alpha);
    combinador_color(&plan, 0, sombra, &v);
    COMPROBAR(v.a == 64, "translucido: alfa %u", v.a);
}

static void prueba_niebla(void)
{
    Gfx g;
    PlanCombinador plan;
    VerticeGs v;
    static const u8 sombra[4] = { 100, 100, 100, 55 };

    gDPSetCombineMode(&g, G_CC_MODULATERGBA, G_CC_PASS2);
    reiniciar_rdp(G_CYC_2CYCLE, G_RM_FOG_SHADE_A | G_RM_AA_ZB_OPA_SURF2, &g);
    rdp.niebla[0] = 10;
    rdp.niebla[1] = 20;
    rdp.niebla[2] = 30;
    combinador_compilar(&plan, 1, 0);
    COMPROBAR(plan.niebla == NIEBLA_SOMBRA, "niebla: %d", plan.niebla);
    COMPROBAR(plan.pasada[0].gs.prim & GS_PRIM_FGE, "niebla sin FGE");
    COMPROBAR(plan.pasada[0].gs.fogcol == (u64) (GS_SET_FOGCOL(10, 20, 30)), "niebla: color %llx",
              (unsigned long long) plan.pasada[0].gs.fogcol);
    COMPROBAR(plan.forma_rgb == FORMA_MODULAR, "niebla: forma %d", plan.forma_rgb);
    combinador_color(&plan, 0, sombra, &v);
    COMPROBAR(v.niebla == 200, "niebla: factor %u", v.niebla);
}

static void prueba_suma_entorno(void)
{
    Gfx g;
    PlanCombinador plan;
    VerticeGs v;
    static const u8 sombra[4] = { 255, 255, 255, 255 };

    gDPSetCombineLERP(&g, TEXEL0, 0, SHADE, ENVIRONMENT, 0, 0, 0, SHADE, TEXEL0, 0, SHADE, ENVIRONMENT, 0, 0, 0,
                      SHADE);
    reiniciar_rdp(G_CYC_1CYCLE, G_RM_OPA_SURF | G_RM_OPA_SURF2, &g);
    rdp.entorno[0] = 64;
    rdp.entorno[1] = 0;
    rdp.entorno[2] = 0;
    combinador_compilar(&plan, 0, 0);
    COMPROBAR(plan.forma_rgb == FORMA_MODULAR_SUMAR && plan.pasadas == 2, "suma: forma %d pasadas %d",
              plan.forma_rgb, plan.pasadas);
    COMPROBAR(CAMPO_ALPHA_B(plan.pasada[1].gs.alpha) == 2 && CAMPO_ALPHA_D(plan.pasada[1].gs.alpha) == 1,
              "suma: ALPHA %llx", (unsigned long long) plan.pasada[1].gs.alpha);
    combinador_color(&plan, 1, sombra, &v);
    COMPROBAR(v.r == 64 && v.g == 0 && v.b == 0, "suma: entorno %u %u %u", v.r, v.g, v.b);
}

static void prueba_umbral_alfa(void)
{
    Gfx g;
    PlanCombinador plan;

    gDPSetCombineMode(&g, G_CC_MODULATERGBA, G_CC_MODULATERGBA);
    reiniciar_rdp(G_CYC_1CYCLE, G_AC_THRESHOLD | G_RM_ZB_OPA_SURF | G_RM_ZB_OPA_SURF2, &g);
    rdp.mezcla[3] = 0x7F;
    combinador_compilar(&plan, 1, 0);
    COMPROBAR(CAMPO_TEST_ATE(plan.pasada[0].gs.test) && CAMPO_TEST_AREF(plan.pasada[0].gs.test) == 0x40,
              "umbral: ate %u aref %u", CAMPO_TEST_ATE(plan.pasada[0].gs.test),
              CAMPO_TEST_AREF(plan.pasada[0].gs.test));
}

/* La memoria de colores no puede devolver el resultado de un plan anterior con la misma sombra. */
static void prueba_memoria_color(void)
{
    Gfx g;
    PlanCombinador plan;
    VerticeGs v;
    static const u8 sombra[4] = { 200, 100, 50, 255 };

    gDPSetCombineMode(&g, G_CC_SHADE, G_CC_SHADE);
    reiniciar_rdp(G_CYC_1CYCLE, G_RM_OPA_SURF | G_RM_OPA_SURF2, &g);
    combinador_compilar(&plan, 0, 0);
    combinador_color(&plan, 0, sombra, &v);
    combinador_color(&plan, 0, sombra, &v);
    COMPROBAR(v.r == 200 && v.g == 100 && v.b == 50, "memoria: color repetido %u %u %u", v.r, v.g, v.b);

    gDPSetCombineLERP(&g, SHADE, 0, PRIMITIVE, 0, 0, 0, 0, SHADE, SHADE, 0, PRIMITIVE, 0, 0, 0, 0, SHADE);
    reiniciar_rdp(G_CYC_1CYCLE, G_RM_OPA_SURF | G_RM_OPA_SURF2, &g);
    rdp.primitivo[0] = rdp.primitivo[1] = rdp.primitivo[2] = 0x80;
    rdp.primitivo[3] = 0xFF;
    combinador_compilar(&plan, 0, 0);
    combinador_color(&plan, 0, sombra, &v);
    COMPROBAR(v.r == 100 && v.g == 50 && v.b == 25, "memoria: color de otro plan %u %u %u", v.r, v.g, v.b);

    {
        PlanCombinador otro;
        u32 identidad = plan.identidad;

        combinador_compilar(&otro, 0, 0);
        COMPROBAR(otro.identidad == identidad, "memoria: el mismo estado cambia de identidad");
        rdp.primitivo[0] = 0x40;
        combinador_compilar(&otro, 0, 0);
        COMPROBAR(otro.identidad != identidad, "memoria: otro color primitivo con la misma identidad");
        combinador_color(&otro, 0, sombra, &v);
        COMPROBAR(v.r == 50 && v.g == 50 && v.b == 25, "memoria: color con el primitivo nuevo %u %u %u", v.r, v.g,
                  v.b);
    }
}

int main(void)
{
    prueba_sombra();
    prueba_memoria_color();
    prueba_modular();
    prueba_decal();
    prueba_mezcla_textura();
    prueba_relleno();
    prueba_translucido();
    prueba_niebla();
    prueba_suma_entorno();
    prueba_umbral_alfa();
    printf("prueba_combinador: %s\n", fallos ? "FALLOS" : "bien");
    return fallos != 0;
}
