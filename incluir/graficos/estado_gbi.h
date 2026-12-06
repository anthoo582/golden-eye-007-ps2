#ifndef GRAFICOS_ESTADO_GBI_H
#define GRAFICOS_ESTADO_GBI_H

#include <ultra64.h>

#include "graficos/sintetizador_gs.h"

/* Estado compartido por los modulos que interpretan las listas de dibujo del microcodigo F3D de
 * GoldenEye (con el comando TRI4 de Rare): el RSP (matrices, vertices, luces) y el RDP (modos,
 * colores, tiles, imagenes). */

#define MAX_VERTICES_RSP     32
#define MAX_PILA_MODELO      10
#define MAX_PILA_LISTAS      18
#define MAX_LUCES            8

/* Bits de recorte de un vertice en el espacio de recorte. */
#define RECORTE_CERCA        0x01
#define RECORTE_GUARDA_X_MAS 0x02
#define RECORTE_GUARDA_X_MEN 0x04
#define RECORTE_GUARDA_Y_MAS 0x08
#define RECORTE_GUARDA_Y_MEN 0x10
#define RECORTE_GUARDA       0x1F
#define RECORTE_X_MAS        0x20
#define RECORTE_X_MEN        0x40
#define RECORTE_Y_MAS        0x80
#define RECORTE_Y_MEN        0x100
#define RECORTE_LEJOS        0x200
#define RECORTE_PANTALLA     0x3E0

/* Vertice ya proyectado a pixeles del GS: posicion, Z del GS y coordenadas de textura (con q). */
typedef struct {
    float x, y;
    u32 z;
    float s, t, q;
} ProyeccionRsp;

/* Alineado a 16: la VU0 guarda x, y, z, w de una vez (vertices_rsp.c). */
typedef struct {
    float x, y, z, w;   /* espacio de recorte */
    float s, t;         /* coordenadas de textura en texeles 10.5 ya escaladas por G_TEXTURE */
    u8 r, g, b, a;      /* color o luz; a es la niebla si G_FOG esta activo */
    u16 recorte;
    u32 version_proyeccion;     /* version del estado con la que se calculo proyeccion; 0: ninguna */
    ProyeccionRsp proyeccion;   /* solo en los vertices del bufer del RSP (primitivas_rdp.c) */
} __attribute__((aligned(16))) VerticeRsp;

typedef struct {
    u8 color[3];
    s8 direccion[3];
} LuzRsp;

typedef struct {
    u32 segmentos[16];
    float modelo[MAX_PILA_MODELO][4][4];
    int profundidad_modelo;
    float proyeccion[4][4];
    float mvp[4][4] __attribute__((aligned(16)));
    int mvp_valida;

    VerticeRsp vertices[MAX_VERTICES_RSP];

    u32 modo_geometria;
    int num_luces;                      /* luces direccionales; la siguiente es la ambiental */
    LuzRsp luces[MAX_LUCES + 1];
    float luces_modelo[MAX_LUCES][3];   /* direcciones pasadas al espacio del modelo */
    s8 mirar[2][3];                     /* LookAt X e Y para G_TEXTURE_GEN */
    float mirar_modelo[2][3];
    int luces_validas;

    s16 niebla_multiplicador;
    s16 niebla_desplazamiento;

    float vista_escala[3];              /* viewport en pixeles del N64 */
    float vista_traslado[3];
    float guarda_x;                     /* banda de guarda en unidades de w */
    float guarda_y;

    float textura_escala_s;
    float textura_escala_t;
    u8 textura_tile;
    u8 textura_niveles;
    u8 textura_activa;

    u32 rdp_mitad_1;
    u32 rdp_mitad_2;
} EstadoRsp;

typedef struct {
    u32 modo_h;
    u32 modo_l;
    u32 combinador_w0;
    u32 combinador_w1;
    u8 primitivo[4];
    u8 entorno[4];
    u8 mezcla[4];
    u8 niebla[4];
    u32 relleno;
    u8 primitivo_lod;
    u8 primitivo_lod_minimo;
    u16 primitivo_z;

    u32 imagen_color;
    u32 imagen_color_ancho;
    u32 imagen_z;
    int destino_es_z;
    int buffer_gs;

    u32 tijera[4];          /* x0, y0, x1, y1 en 10.2 */

    /* Conversion de pixeles del N64 a pixeles del GS para el framebuffer actual */
    float escala_x;
    float escala_y;
} EstadoRdp;

extern EstadoRsp rsp;
extern EstadoRdp rdp;

typedef struct {
    u32 comandos;
    u32 listas;
    u32 vertices;
    u32 triangulos;
    u32 triangulos_descartados;
    u32 triangulos_recortados;
    u32 rectangulos;
    u32 pasadas_extra;
    u32 comandos_desconocidos;
} EstadisticasGbi;

extern EstadisticasGbi estadisticas_gbi;

static inline void *direccion_rsp(u32 direccion)
{
    return (void *) (rsp.segmentos[(direccion >> 24) & 0xF] + (direccion & 0x00FFFFFF));
}

/* Lo que el RSP lee de la RAM (listas, vertices, matrices, luces, imagenes) esta en los datos del
 * ELF, la memoria dinamica, el paquete o la pila: nunca en el codigo ni fuera de los 32 MB del EE.
 * En la N64 una direccion mala (un segmento sin fijar, un modelo sin datos) lee otra parte de la
 * RDRAM; en el EE la direccion 0 ni siquiera es accesible desde el modo usuario. */
#define FIN_RAM_EE 0x02000000u

extern const u8 _etext[];

static inline int datos_rsp_validos(const void *p, u32 bytes)
{
    return (const u8 *) p >= _etext && (u32) p < FIN_RAM_EE && bytes <= FIN_RAM_EE - (u32) p;
}

/* vertices_rsp.c */
void rsp_reiniciar(void);
void rsp_cargar_matriz(u32 direccion, u32 parametros);
void rsp_sacar_matriz(void);
void rsp_cargar_vertices(u32 direccion, u32 cantidad, u32 primero);
void rsp_cambiar_viewport(const Vp_t *vista);
void rsp_invalidar_luces(void);
void rsp_triangulo(u32 a, u32 b, u32 c);
void rsp_linea(u32 a, u32 b, u32 ancho);
int rsp_lista_fuera(u32 primero, u32 ultimo);

/* primitivas_rdp.c */
void rdp_reiniciar(void);
void rdp_cambio_estado(void);
void rdp_cambio_vista(void);
void rdp_triangulo(const VerticeRsp *a, const VerticeRsp *b, const VerticeRsp *c);
void rdp_rectangulo_textura(u32 w0, u32 w1, u32 st, u32 dsdt, int girado);
void rdp_rectangulo_relleno(u32 w0, u32 w1);
void rdp_vaciar(void);
int rdp_cuadro_abierto(void);
void rdp_terminar_cuadro(void);
void rdp_fijar_tijera(u32 w0, u32 w1);
void rdp_fijar_imagen_color(u32 w0, u32 w1);

#endif
