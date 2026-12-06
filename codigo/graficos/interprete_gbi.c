#include <tamtypes.h>
#include <string.h>

#include <ultra64.h>
#include <PR/gbi.h>
#include <PR/sptask.h>

#include "graficos/interprete_gbi.h"
#include "graficos/estado_gbi.h"
#include "graficos/memoria_texturas.h"
#include "graficos/cache_texturas.h"
#include "graficos/vi_ps2.h"
#include "sistema/sistema_ps2.h"
#include "depuracion/medidor_rendimiento.h"

/* Bucle de comandos del microcodigo F3D de GoldenEye. Los comandos del RSP actualizan matrices,
 * vertices y luces (vertices_rsp.c); los del RDP, el estado de dibujo (primitivas_rdp.c). */

#define CMD_SPNOOP          0x00
#define CMD_MTX             0x01
#define CMD_MOVEMEM         0x03
#define CMD_VTX             0x04
#define CMD_DL              0x06
#define CMD_TRI4            0xB1
#define CMD_RDPHALF_CONT    0xB2
#define CMD_RDPHALF_2       0xB3
#define CMD_RDPHALF_1       0xB4
#define CMD_LINE3D          0xB5
#define CMD_CLEARGEOMETRY   0xB6
#define CMD_SETGEOMETRY     0xB7
#define CMD_ENDDL           0xB8
#define CMD_SETOTHERMODE_L  0xB9
#define CMD_SETOTHERMODE_H  0xBA
#define CMD_TEXTURE         0xBB
#define CMD_MOVEWORD        0xBC
#define CMD_POPMTX          0xBD
#define CMD_CULLDL          0xBE
#define CMD_TRI1            0xBF

#define MV_VIEWPORT         0x80
#define MV_LOOKATY          0x82
#define MV_LOOKATX          0x84
#define MV_L0               0x86
#define MV_L7               0x94
#define MV_MATRIX_2         0x98
#define MV_MATRIX_1         0x9E

#define MW_MATRIX           0x00
#define MW_NUMLIGHT         0x02
#define MW_SEGMENT          0x06
#define MW_FOG              0x08
#define MW_LIGHTCOL         0x0A
#define MW_POINTS           0x0C

#define BYTES_VERTICE_RSP   40
#define MAX_COMANDOS_TAREA  (4 * 1024 * 1024)

EstadisticasGbi estadisticas_gbi;

static u32 matriz_forzada[16];

static void color_rdp(u8 *destino, u32 w1)
{
    destino[0] = (u8) (w1 >> 24);
    destino[1] = (u8) (w1 >> 16);
    destino[2] = (u8) (w1 >> 8);
    destino[3] = (u8) w1;
}

static void leer_luz(const u8 *luz, LuzRsp *destino)
{
    const Light_t *l = (const Light_t *) luz;

    destino->color[0] = l->col[0];
    destino->color[1] = l->col[1];
    destino->color[2] = l->col[2];
    destino->direccion[0] = l->dir[0];
    destino->direccion[1] = l->dir[1];
    destino->direccion[2] = l->dir[2];
}

/* gSPForceMatrix: la MVP llega en cuatro trozos de 16 bytes y sustituye a la calculada. */
static void forzar_matriz(u32 indice, const u32 *datos)
{
    u32 trozo;
    int i;

    if (indice == MV_MATRIX_1) {
        trozo = 0;
    } else {
        trozo = ((indice - MV_MATRIX_2) >> 1) + 1;
    }
    memcpy(&matriz_forzada[trozo * 4], datos, 16);
    if (trozo != 3) {
        return;
    }
    for (i = 0; i < 16; i++) {
        u32 entera = matriz_forzada[i >> 1];
        u32 fraccion = matriz_forzada[8 + (i >> 1)];
        s32 v = (i & 1) ? (s32) ((entera << 16) | (fraccion & 0xFFFF)) : (s32) ((entera & 0xFFFF0000) | (fraccion >> 16));

        rsp.mvp[i >> 2][i & 3] = (float) v * (1.0f / 65536.0f);
    }
    rsp.mvp_valida = 1;
}

static void mover_memoria(u32 indice, u32 direccion)
{
    const u8 *p = (const u8 *) direccion_rsp(direccion);

    /* Viewport, luces, LookAt y trozos de matriz ocupan 16 bytes. */
    if (!datos_rsp_validos(p, 16)) {
        return;
    }
    if (indice == MV_VIEWPORT) {
        rsp_cambiar_viewport((const Vp_t *) p);
    } else if (indice == MV_LOOKATX || indice == MV_LOOKATY) {
        LuzRsp l;

        leer_luz(p, &l);
        memcpy(rsp.mirar[indice == MV_LOOKATX ? 0 : 1], l.direccion, 3);
        rsp_invalidar_luces();
    } else if (indice >= MV_L0 && indice <= MV_L7) {
        leer_luz(p, &rsp.luces[(indice - MV_L0) >> 1]);
        rsp_invalidar_luces();
    } else if (indice >= MV_MATRIX_2 && indice <= MV_MATRIX_1) {
        forzar_matriz(indice, (const u32 *) p);
    }
}

/* G_MW_MATRIX cambia dos elementos de la MVP: partes enteras en los primeros 32 bytes y
 * fracciones en los siguientes. */
static void cambiar_elementos_matriz(u32 desplazamiento, u32 dato)
{
    int fraccion = desplazamiento >= 32;
    int elemento = (int) ((desplazamiento & 31) >> 1);
    int i;

    for (i = 0; i < 2; i++) {
        float *m = &rsp.mvp[(elemento + i) >> 2][(elemento + i) & 3];
        s32 fijo = (s32) (*m * 65536.0f);
        u32 mitad = i == 0 ? (dato >> 16) : (dato & 0xFFFF);

        if (fraccion) {
            fijo = (s32) (((u32) fijo & 0xFFFF0000) | mitad);
        } else {
            fijo = (s32) ((mitad << 16) | ((u32) fijo & 0xFFFF));
        }
        *m = (float) fijo * (1.0f / 65536.0f);
    }
}

static void cambiar_vertice(u32 desplazamiento, u32 dato)
{
    u32 indice = desplazamiento / BYTES_VERTICE_RSP;
    u32 campo = desplazamiento % BYTES_VERTICE_RSP;
    VerticeRsp *v;

    if (indice >= MAX_VERTICES_RSP) {
        return;
    }
    v = &rsp.vertices[indice];
    v->version_proyeccion = 0;
    switch (campo) {
        case G_MWO_POINT_RGBA:
            v->r = (u8) (dato >> 24);
            v->g = (u8) (dato >> 16);
            v->b = (u8) (dato >> 8);
            v->a = (u8) dato;
            break;
        case G_MWO_POINT_ST:
            v->s = (float) (s16) (dato >> 16);
            v->t = (float) (s16) (dato & 0xFFFF);
            break;
        case G_MWO_POINT_XYSCREEN: {
            float w = v->w > 1e-5f ? v->w : 1e-5f;
            float xs = (float) (s16) (dato >> 16) * 0.25f;
            float ys = (float) (s16) (dato & 0xFFFF) * 0.25f;

            v->x = (xs - rsp.vista_traslado[0]) / rsp.vista_escala[0] * w;
            v->y = (ys - rsp.vista_traslado[1]) / rsp.vista_escala[1] * w;
            break;
        }
        case G_MWO_POINT_ZSCREEN: {
            float w = v->w > 1e-5f ? v->w : 1e-5f;
            float zs = (float) (s32) dato * (1.0f / 65536.0f);

            v->z = (zs - rsp.vista_traslado[2]) / rsp.vista_escala[2] * w;
            break;
        }
        default:
            break;
    }
}

static void mover_palabra(u32 indice, u32 desplazamiento, u32 dato)
{
    switch (indice) {
        case MW_MATRIX:
            cambiar_elementos_matriz(desplazamiento, dato);
            break;
        case MW_NUMLIGHT: {
            s32 n = (s32) ((dato - 0x80000000u) >> 5) - 1;

            rsp.num_luces = n < 0 ? 0 : (n > MAX_LUCES ? MAX_LUCES : n);
            rsp_invalidar_luces();
            break;
        }
        case MW_SEGMENT:
            rsp.segmentos[(desplazamiento >> 2) & 0xF] = dato;
            break;
        case MW_FOG:
            rsp.niebla_multiplicador = (s16) (dato >> 16);
            rsp.niebla_desplazamiento = (s16) (dato & 0xFFFF);
            break;
        case MW_LIGHTCOL: {
            u32 n = desplazamiento >> 5;

            if (n <= MAX_LUCES && !(desplazamiento & 4)) {
                rsp.luces[n].color[0] = (u8) (dato >> 24);
                rsp.luces[n].color[1] = (u8) (dato >> 16);
                rsp.luces[n].color[2] = (u8) (dato >> 8);
            }
            break;
        }
        case MW_POINTS:
            cambiar_vertice(desplazamiento, dato);
            break;
        default:
            break;
    }
}

/* Los comandos de estado solo cierran el lote y rehacen el plan si cambian algo: las listas del
 * juego repiten mucho el mismo estado (cada material vuelve a fijar el color primitivo, el tile y
 * los modos) y cada cambio corta el lote de triangulos. */
static void fijar_tile(u32 w0, u32 w1)
{
    Tile *t = &estado_tmem.tiles[(w1 >> 24) & 7];
    Tile n = *t;

    n.formato = (u8) ((w0 >> 21) & 7);
    n.tamanio = (u8) ((w0 >> 19) & 3);
    n.linea = (u16) ((w0 >> 9) & 0x1FF);
    n.tmem = (u16) (w0 & 0x1FF);
    n.paleta = (u8) ((w1 >> 20) & 0xF);
    n.cmt = (u8) ((w1 >> 18) & 3);
    n.maskt = (u8) ((w1 >> 14) & 0xF);
    n.shiftt = (u8) ((w1 >> 10) & 0xF);
    n.cms = (u8) ((w1 >> 8) & 3);
    n.masks = (u8) ((w1 >> 4) & 0xF);
    n.shifts = (u8) (w1 & 0xF);
    if (n.formato != t->formato || n.tamanio != t->tamanio || n.linea != t->linea || n.tmem != t->tmem ||
        n.paleta != t->paleta || n.cmt != t->cmt || n.maskt != t->maskt || n.shiftt != t->shiftt || n.cms != t->cms ||
        n.masks != t->masks || n.shifts != t->shifts) {
        rdp_cambio_estado();
        *t = n;
    }
}

static void fijar_tamanio_tile(u32 w0, u32 w1)
{
    Tile *t = &estado_tmem.tiles[(w1 >> 24) & 7];
    u16 uls = (u16) ((w0 >> 12) & 0xFFF);
    u16 ult = (u16) (w0 & 0xFFF);
    u16 lrs = (u16) ((w1 >> 12) & 0xFFF);
    u16 lrt = (u16) (w1 & 0xFFF);

    if (uls != t->uls || ult != t->ult || lrs != t->lrs || lrt != t->lrt) {
        rdp_cambio_estado();
        t->uls = uls;
        t->ult = ult;
        t->lrs = lrs;
        t->lrt = lrt;
    }
}

static inline u32 modo_cambiado(u32 modo, u32 w0, u32 w1)
{
    u32 desplazamiento = (w0 >> 8) & 0xFF;
    u32 longitud = w0 & 0xFF;
    u32 mascara = (longitud >= 32) ? 0xFFFFFFFFu : (((1u << longitud) - 1) << desplazamiento);

    return (modo & ~mascara) | (w1 & mascara);
}

static inline void fijar_palabra(u32 *destino, u32 valor)
{
    if (*destino != valor) {
        rdp_cambio_estado();
        *destino = valor;
    }
}

static inline void fijar_color(u8 *destino, u32 w1)
{
    if ((u32) destino[0] != (w1 >> 24) || (u32) destino[1] != ((w1 >> 16) & 0xFF) ||
        (u32) destino[2] != ((w1 >> 8) & 0xFF) || (u32) destino[3] != (w1 & 0xFF)) {
        rdp_cambio_estado();
        color_rdp(destino, w1);
    }
}

static void triangulos_4(u32 w0, u32 w1)
{
    int i;

    for (i = 0; i < 4; i++) {
        u32 x = (w1 >> (i * 8)) & 0xF;
        u32 y = (w1 >> (i * 8 + 4)) & 0xF;
        u32 z = (w0 >> (i * 4)) & 0xF;

        if (x == 0 && y == 0 && z == 0) {
            continue;
        }
        rsp_triangulo(x, y, z);
    }
}

/* Una rama fuera de los datos (gSPDisplayList(NULL) de un modelo sin lista secundaria) leeria
 * basura o fallaria en el EE. */
static int lista_valida(const u32 *pc)
{
    return datos_rsp_validos(pc, 8) && ((u32) pc & 7) == 0;
}

#ifdef GE_DEBUG

/* Ultimas ramas de la tarea (origen y destino) para localizar una lista corrupta. */
#define RAMAS_RECORDADAS 8
static const u32 *origenes_rama[RAMAS_RECORDADAS];
static u32 destinos_rama[RAMAS_RECORDADAS];
static u32 cuenta_ramas;
static u32 ramas_invalidas;

static void recordar_rama(const u32 *origen, u32 destino)
{
    origenes_rama[cuenta_ramas % RAMAS_RECORDADAS] = origen;
    destinos_rama[cuenta_ramas % RAMAS_RECORDADAS] = destino;
    cuenta_ramas++;
}

static void mostrar_ramas(u32 inicio)
{
    u32 i;
    u32 n = cuenta_ramas < RAMAS_RECORDADAS ? cuenta_ramas : RAMAS_RECORDADAS;

    registrar("GBI: tarea %08x, ultimas %u ramas:", (unsigned) inicio, (unsigned) n);
    for (i = cuenta_ramas - n; i < cuenta_ramas; i++) {
        registrar("GBI:   %p -> %08x", origenes_rama[i % RAMAS_RECORDADAS], (unsigned) destinos_rama[i % RAMAS_RECORDADAS]);
    }
}
#endif

static void interpretar(u32 inicio)
{
    const u32 *pila[MAX_PILA_LISTAS];
    int profundidad = 0;
    const u32 *pc = (const u32 *) direccion_rsp(inicio);

#ifdef GE_DEBUG
    cuenta_ramas = 0;
#endif
    if (!lista_valida(pc)) {
#ifdef GE_DEBUG
        registrar("GBI: tarea con la lista fuera de los datos (%08x)", (unsigned) inicio);
#endif
        return;
    }
    u32 limite = MAX_COMANDOS_TAREA;
    u32 ultima_rama = inicio;
    const u32 *destino_rama = pc;
    const u32 *origen_rama = pc;

    estadisticas_gbi.listas++;
    while (limite-- > 0) {
        const u32 *pc_comando = pc;
        u32 w0 = pc[0];
        u32 w1 = pc[1];

        pc += 2;
        estadisticas_gbi.comandos++;
        switch (w0 >> 24) {
            case CMD_SPNOOP:
            case G_NOOP:
            case G_RDPLOADSYNC:
            case G_RDPPIPESYNC:
            case G_RDPTILESYNC:
            case G_RDPFULLSYNC:
            case G_SETKEYGB:
            case G_SETKEYR:
            case G_SETCONVERT:
            case CMD_RDPHALF_CONT:
                break;
            case CMD_MTX:
                MEDIR_INICIO(MEDIDA_MATRICES);
                rsp_cargar_matriz(w1, (w0 >> 16) & 0xFF);
                MEDIR_FIN(MEDIDA_MATRICES);
                break;
            case CMD_MOVEMEM:
                mover_memoria((w0 >> 16) & 0xFF, w1);
                break;
            case CMD_VTX:
                MEDIR_INICIO(MEDIDA_VERTICES);
                rsp_cargar_vertices(w1, ((w0 >> 20) & 0xF) + 1, (w0 >> 16) & 0xF);
                MEDIR_FIN(MEDIDA_VERTICES);
                break;
            case CMD_DL: {
                const u32 *destino = (const u32 *) direccion_rsp(w1);
                int llamada = ((w0 >> 16) & 0xFF) == G_DL_PUSH;

#ifdef GE_DEBUG
                recordar_rama(pc_comando, w1);
#endif
                if (!lista_valida(destino)) {
#ifdef GE_DEBUG
                    if (ramas_invalidas++ == 0) {
                        registrar("GBI: rama fuera de los datos desde %p (%08x %08x, segmento %u = %08x)", pc_comando,
                                  (unsigned) w0, (unsigned) w1, (unsigned) ((w1 >> 24) & 0xF),
                                  (unsigned) rsp.segmentos[(w1 >> 24) & 0xF]);
                        mostrar_ramas(inicio);
                    }
#endif
                    /* Una llamada se ignora; un salto sin retorno termina la lista actual. */
                    if (llamada) {
                        break;
                    }
                    if (profundidad == 0) {
                        return;
                    }
                    pc = pila[--profundidad];
                    break;
                }
                if (llamada) {
                    if (profundidad >= MAX_PILA_LISTAS) {
                        registrar("GBI: pila de listas llena");
                        break;
                    }
                    pila[profundidad++] = pc;
                    estadisticas_gbi.listas++;
                }
                pc = destino;
                ultima_rama = w1;
                destino_rama = pc;
                origen_rama = pc_comando;
                break;
            }
            case CMD_TRI4:
                MEDIR_INICIO(MEDIDA_TRIANGULOS);
                triangulos_4(w0, w1);
                MEDIR_FIN(MEDIDA_TRIANGULOS);
                break;
            case CMD_TRI1:
                MEDIR_INICIO(MEDIDA_TRIANGULOS);
                rsp_triangulo(((w1 >> 16) & 0xFF) / 10, ((w1 >> 8) & 0xFF) / 10, (w1 & 0xFF) / 10);
                MEDIR_FIN(MEDIDA_TRIANGULOS);
                break;
            case CMD_LINE3D:
                rsp_linea(((w1 >> 16) & 0xFF) / 10, ((w1 >> 8) & 0xFF) / 10, w1 & 0xFF);
                break;
            case CMD_CULLDL:
                if (!rsp_lista_fuera((w0 & 0xFFFF) / BYTES_VERTICE_RSP, w1 / BYTES_VERTICE_RSP)) {
                    break;
                }
                /* fallthrough */
            case CMD_ENDDL:
                if (profundidad == 0) {
                    return;
                }
                pc = pila[--profundidad];
                break;
            case CMD_POPMTX:
                rsp_sacar_matriz();
                break;
            case CMD_MOVEWORD:
                mover_palabra(w0 & 0xFF, (w0 >> 8) & 0xFFFF, w1);
                break;
            case CMD_TEXTURE: {
                float escala_s = (float) ((w1 >> 16) & 0xFFFF) * (1.0f / 65536.0f);
                float escala_t = (float) (w1 & 0xFFFF) * (1.0f / 65536.0f);
                u8 niveles = (u8) (((w0 >> 11) & 7) + 1);
                u8 tile = (u8) ((w0 >> 8) & 7);
                u8 activa = (u8) (w0 & 0xFF);

                /* La escala se aplica al cargar los vertices y no cambia el plan. */
                rsp.textura_escala_s = escala_s;
                rsp.textura_escala_t = escala_t;
                if (niveles != rsp.textura_niveles || tile != rsp.textura_tile || activa != rsp.textura_activa) {
                    rdp_cambio_estado();
                    rsp.textura_niveles = niveles;
                    rsp.textura_tile = tile;
                    rsp.textura_activa = activa;
                }
                break;
            }
            case CMD_SETOTHERMODE_H:
                fijar_palabra(&rdp.modo_h, modo_cambiado(rdp.modo_h, w0, w1));
                break;
            case CMD_SETOTHERMODE_L:
                fijar_palabra(&rdp.modo_l, modo_cambiado(rdp.modo_l, w0, w1));
                break;
            case CMD_SETGEOMETRY:
                fijar_palabra(&rsp.modo_geometria, rsp.modo_geometria | w1);
                break;
            case CMD_CLEARGEOMETRY:
                fijar_palabra(&rsp.modo_geometria, rsp.modo_geometria & ~w1);
                break;
            case CMD_RDPHALF_1:
                rsp.rdp_mitad_1 = w1;
                break;
            case CMD_RDPHALF_2:
                rsp.rdp_mitad_2 = w1;
                break;
            case G_TEXRECT:
            case G_TEXRECTFLIP:
                MEDIR_INICIO(MEDIDA_RECTANGULOS);
                rdp_rectangulo_textura(w0, w1, pc[1], pc[3], (w0 >> 24) == G_TEXRECTFLIP);
                MEDIR_FIN(MEDIDA_RECTANGULOS);
                pc += 4;
                break;
            case G_SETSCISSOR:
                rdp_fijar_tijera(w0, w1);
                break;
            case G_SETPRIMDEPTH:
                rdp.primitivo_z = (u16) (w1 >> 16);
                break;
            case G_RDPSETOTHERMODE:
                if (rdp.modo_h != (w0 & 0x00FFFFFF) || rdp.modo_l != w1) {
                    rdp_cambio_estado();
                    rdp.modo_h = w0 & 0x00FFFFFF;
                    rdp.modo_l = w1;
                }
                break;
            case G_LOADTLUT:
                rdp_cambio_estado();
                MEDIR_INICIO(MEDIDA_TMEM);
                tmem_cargar_tlut((int) ((w1 >> 24) & 7), (w0 >> 12) & 0xFFF, w0 & 0xFFF, (w1 >> 12) & 0xFFF, w1 & 0xFFF);
                MEDIR_FIN(MEDIDA_TMEM);
                break;
            case G_SETTILESIZE:
                fijar_tamanio_tile(w0, w1);
                break;
            case G_LOADBLOCK:
                rdp_cambio_estado();
                MEDIR_INICIO(MEDIDA_TMEM);
                tmem_cargar_bloque((int) ((w1 >> 24) & 7), (w0 >> 12) & 0xFFF, w0 & 0xFFF, (w1 >> 12) & 0xFFF, w1 & 0xFFF);
                MEDIR_FIN(MEDIDA_TMEM);
                break;
            case G_LOADTILE:
                rdp_cambio_estado();
                fijar_tamanio_tile(w0, w1);
                MEDIR_INICIO(MEDIDA_TMEM);
                tmem_cargar_tile((int) ((w1 >> 24) & 7), (w0 >> 12) & 0xFFF, w0 & 0xFFF, (w1 >> 12) & 0xFFF, w1 & 0xFFF);
                MEDIR_FIN(MEDIDA_TMEM);
                break;
            case G_SETTILE:
                fijar_tile(w0, w1);
                break;
            case G_FILLRECT:
                MEDIR_INICIO(MEDIDA_RECTANGULOS);
                rdp_rectangulo_relleno(w0, w1);
                MEDIR_FIN(MEDIDA_RECTANGULOS);
                break;
            case G_SETFILLCOLOR:
                fijar_palabra(&rdp.relleno, w1);
                break;
            case G_SETFOGCOLOR:
                fijar_color(rdp.niebla, w1);
                break;
            case G_SETBLENDCOLOR:
                fijar_color(rdp.mezcla, w1);
                break;
            case G_SETPRIMCOLOR:
                if (rdp.primitivo_lod_minimo != ((w0 >> 8) & 0xFF) || rdp.primitivo_lod != (w0 & 0xFF)) {
                    rdp_cambio_estado();
                    rdp.primitivo_lod_minimo = (u8) ((w0 >> 8) & 0xFF);
                    rdp.primitivo_lod = (u8) (w0 & 0xFF);
                }
                fijar_color(rdp.primitivo, w1);
                break;
            case G_SETENVCOLOR:
                fijar_color(rdp.entorno, w1);
                break;
            case G_SETCOMBINE:
                if (rdp.combinador_w0 != (w0 & 0x00FFFFFF) || rdp.combinador_w1 != w1) {
                    rdp_cambio_estado();
                    rdp.combinador_w0 = w0 & 0x00FFFFFF;
                    rdp.combinador_w1 = w1;
                }
                break;
            case G_SETTIMG:
                estado_tmem.imagen.formato = (u8) ((w0 >> 21) & 7);
                estado_tmem.imagen.tamanio = (u8) ((w0 >> 19) & 3);
                estado_tmem.imagen.ancho = (u16) ((w0 & 0xFFF) + 1);
                estado_tmem.imagen.direccion = (u32) direccion_rsp(w1);
                /* Las cargas de TMEM no leen nada de una imagen en direccion 0. */
                if (!datos_rsp_validos((const void *) estado_tmem.imagen.direccion, 1)) {
                    estado_tmem.imagen.direccion = 0;
                }
                break;
            case G_SETZIMG:
                rdp.imagen_z = (u32) direccion_rsp(w1);
                break;
            case G_SETCIMG:
                rdp_fijar_imagen_color(w0, w1);
                break;
            default:
                estadisticas_gbi.comandos_desconocidos++;
                break;
        }
    }
    registrar("GBI: lista sin fin (tarea %08x, rama en %p a %08x)", (unsigned) inicio, origen_rama,
              (unsigned) ultima_rama);
    (void) destino_rama;
}

void inicializar_renderizador(void)
{
    gs_inicializar();
    cache_texturas_inicializar();
#ifdef GE_DEBUG
    panel_rendimiento_inicializar();
#endif
    tmem_reiniciar();
    tmem_autoprueba();
    rsp_reiniciar();
    rdp_reiniciar();
    inicializar_vi();
}

/* Cada tarea arranca el microcodigo desde cero: el estado del RSP se reinicia y el del RDP
 * (registros del rasterizador) se conserva. */
void ejecutar_tarea_graficos(OSTask *tarea)
{
    memset(&estadisticas_gbi, 0, sizeof(estadisticas_gbi));
    rsp_reiniciar();
    rdp.buffer_gs = -1;
    interpretar((u32) tarea->t.data_ptr);
    rdp_terminar_cuadro();
    tmem_terminar_tarea();
}
