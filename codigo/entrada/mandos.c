#include <tamtypes.h>
#include <kernel.h>
#include <libpad.h>
#include <libmtap.h>
#include <stdio.h>
#include <string.h>

#include <ultra64.h>
#include <PR/os.h>

#include "sistema/sistema_ps2.h"
#include "sistema/modulos_iop.h"
#include "entrada/mandos.h"

/* El SI y los mandos de la N64 pasan a libpad y libmtap. osContStartReadData lee los DualShock 2
 * en el momento y deja el resultado listo para osContGetReadData; el aviso que en la N64 llegaba
 * con la interrupcion del SI se envia a la misma cola enseguida. */

#define MAX_JUGADORES      4
#define ZONA_MUERTA_STICK  14
#define RANGO_STICK_N64    80
#define UMBRAL_BOTONES_C   64
#define VBLANKS_ENTRE_COMPROBACIONES 60

typedef struct {
    int puerto;
    int ranura;
    int abierto;
    int estado_listo;
    int analogico_fijado;
    int tiene_vibracion;
    int vibrando;
    u8 area[256] __attribute__((aligned(64)));
} Mando;

static Mando mandos[MAX_JUGADORES] __attribute__((aligned(64)));
static int multitap_en_puerto[2];
static int multitap_disponible;
static int modulos_cargados;
static u32 vblank_ultima_comprobacion;
static OSContPad lecturas[MAXCONTROLLERS];
static u16 botones_ps2[MAX_JUGADORES];
static OSMesgQueue *cola_si;

#ifdef GE_DEV
static void cargar_guion(void);
static int leer_guion(OSContPad *salida);
#endif

/* Asignacion de botones del DualShock 2 al mando de la N64 (ver README). */
static const struct {
    u16 ps2;
    u16 n64;
} tabla_botones[] = {
    { PAD_CROSS, CONT_A },
    { PAD_TRIANGLE, CONT_A },
    { PAD_SQUARE, CONT_B },
    { PAD_CIRCLE, CONT_B },
    { PAD_R1, CONT_G },
    { PAD_R2, CONT_G },
    { PAD_L2, CONT_R },
    { PAD_L1, CONT_L },
    { PAD_SELECT, CONT_L },
    { PAD_START, CONT_START },
    { PAD_UP, CONT_UP },
    { PAD_DOWN, CONT_DOWN },
    { PAD_LEFT, CONT_LEFT },
    { PAD_RIGHT, CONT_RIGHT },
};

static void cerrar_mando(Mando *m)
{
    if (m->abierto) {
        padPortClose(m->puerto, m->ranura);
    }
    m->abierto = 0;
    m->estado_listo = 0;
    m->analogico_fijado = 0;
    m->tiene_vibracion = 0;
    m->vibrando = 0;
}

static void abrir_mando(Mando *m, int puerto, int ranura)
{
    if (m->abierto && m->puerto == puerto && m->ranura == ranura) {
        return;
    }
    cerrar_mando(m);
    m->puerto = puerto;
    m->ranura = ranura;
    if (padPortOpen(puerto, ranura, m->area) != 0) {
        m->abierto = 1;
    }
}

/* Con multitap en el puerto 1 los cuatro jugadores van en el; si solo esta en el puerto 2, el
 * jugador 1 queda en el puerto 1 y los demas en el multitap. Sin multitap, un mando por puerto. */
static void asignar_puertos(void)
{
    int i;

    multitap_en_puerto[0] = multitap_disponible && mtapGetConnection(0) == 1;
    multitap_en_puerto[1] = multitap_disponible && mtapGetConnection(1) == 1;
    for (i = 0; i < MAX_JUGADORES; i++) {
        int puerto;
        int ranura;

        if (multitap_en_puerto[0]) {
            puerto = 0;
            ranura = i;
        } else if (multitap_en_puerto[1]) {
            puerto = (i == 0) ? 0 : 1;
            ranura = (i == 0) ? 0 : i - 1;
        } else if (i < 2) {
            puerto = i;
            ranura = 0;
        } else {
            cerrar_mando(&mandos[i]);
            continue;
        }
        abrir_mando(&mandos[i], puerto, ranura);
    }
}

void inicializar_mandos(void)
{
    int i;

    /* Play! emula la BIOS: solo ve los mandos con su XSIO2MAN y su XPADMAN, y se cae al arrancar
     * mtapman.irx, asi que alli no hay multitap y juegan dos personas, una por puerto. mtapInit
     * espera sin limite al servidor de mtapman: solo se llama si el modulo cargo. */
    if (bios_de_sony()) {
        if (!ejecutar_modulo_iop("sio2man", irx_sio2man, irx_sio2man_tamanio) ||
            !ejecutar_modulo_iop("padman", irx_padman, irx_padman_tamanio)) {
            detener_por_error("no se pudieron cargar los modulos de los mandos");
        }
        multitap_disponible = ejecutar_modulo_iop("mtapman", irx_mtapman, irx_mtapman_tamanio);
    } else {
        registrar("mandos: BIOS emulada, modulos de la BIOS y sin multitap");
        if (!cargar_modulo_iop("rom0:XSIO2MAN") || !cargar_modulo_iop("rom0:XPADMAN")) {
            detener_por_error("no se pudieron cargar los modulos de los mandos");
        }
    }
    padInit(0);
    if (multitap_disponible) {
        mtapInit();
        mtapPortOpen(0);
        mtapPortOpen(1);
    }
    memset(mandos, 0, sizeof(mandos));
    for (i = 0; i < MAX_JUGADORES; i++) {
        mandos[i].puerto = -1;
    }
    modulos_cargados = 1;
    asignar_puertos();
#ifdef GE_DEV
    cargar_guion();
#endif
}

#ifdef GE_DEV
/* Entrada guionizada para las pruebas en emulador: host:mando.txt (o MANDO.TXT en el disco) tiene
 * tramos "retrazos botones x y" contados desde que se inicializan los mandos; mientras dura el
 * guion sustituye al mando 1. Botones: '-' o letras unidas con '+' (A B Z L R S, CU CD CL CR,
 * DU DD DL DR); x e y van de -80 a 80. No depende de que la ventana del emulador tenga el foco. */
#define MAX_TRAMOS_GUION 256

typedef struct {
    u32 hasta;
    u16 botones;
    s8 x;
    s8 y;
} TramoGuion;

static TramoGuion guion[MAX_TRAMOS_GUION];
static int tramos_guion;
static u32 inicio_guion;

static u16 botones_guion(const char *t)
{
    static const struct {
        const char *nombre;
        u16 boton;
    } nombres[] = {
        { "A", CONT_A }, { "B", CONT_B }, { "Z", CONT_G }, { "L", CONT_L }, { "R", CONT_R }, { "S", CONT_START },
        { "CU", U_CBUTTONS }, { "CD", D_CBUTTONS }, { "CL", L_CBUTTONS }, { "CR", R_CBUTTONS },
        { "DU", CONT_UP }, { "DD", CONT_DOWN }, { "DL", CONT_LEFT }, { "DR", CONT_RIGHT },
    };
    u16 botones = 0;

    while (*t != '\0' && *t != '-') {
        char nombre[4];
        unsigned int n = 0;
        unsigned int i;

        while (*t != '\0' && *t != '+' && n < sizeof(nombre) - 1) {
            nombre[n++] = *t++;
        }
        nombre[n] = '\0';
        for (i = 0; i < sizeof(nombres) / sizeof(nombres[0]); i++) {
            if (strcmp(nombre, nombres[i].nombre) == 0) {
                botones |= nombres[i].boton;
            }
        }
        if (*t == '+') {
            t++;
        }
    }
    return botones;
}

static void cargar_guion(void)
{
    static char texto[8192];
    FILE *f = fopen("host:mando.txt", "rb");
    char *p = texto;
    u32 hasta = 0;
    size_t leidos;

    if (f == NULL) {
        f = fopen("cdrom0:\\MANDO.TXT;1", "rb");
    }
    if (f == NULL) {
        return;
    }
    leidos = fread(texto, 1, sizeof(texto) - 1, f);
    fclose(f);
    texto[leidos] = '\0';
    while (tramos_guion < MAX_TRAMOS_GUION) {
        unsigned int retrazos;
        char botones[32];
        int x;
        int y;
        int usados = 0;

        if (sscanf(p, " %u %31s %d %d%n", &retrazos, botones, &x, &y, &usados) != 4 || usados == 0) {
            break;
        }
        p += usados;
        hasta += retrazos;
        guion[tramos_guion].hasta = hasta;
        guion[tramos_guion].botones = botones_guion(botones);
        guion[tramos_guion].x = (s8) (x < -80 ? -80 : (x > 80 ? 80 : x));
        guion[tramos_guion].y = (s8) (y < -80 ? -80 : (y > 80 ? 80 : y));
        tramos_guion++;
    }
    inicio_guion = contador_vblank();
    registrar("mandos: guion de entrada con %d tramos (%u retrazos)", tramos_guion, (unsigned) hasta);
}

static int leer_guion(OSContPad *salida)
{
    u32 t = contador_vblank() - inicio_guion;
    int i;

    for (i = 0; i < tramos_guion; i++) {
        if (t < guion[i].hasta) {
            salida->button = guion[i].botones;
            salida->stick_x = guion[i].x;
            salida->stick_y = guion[i].y;
            salida->errno = 0;
            return 1;
        }
    }
    return 0;
}
#endif

static int preparar_mando(Mando *m)
{
    int estado;

    if (!m->abierto) {
        return 0;
    }
    estado = padGetState(m->puerto, m->ranura);
    if (estado != PAD_STATE_STABLE && estado != PAD_STATE_FINDCTP1) {
        if (estado == PAD_STATE_DISCONN) {
            m->estado_listo = 0;
            m->analogico_fijado = 0;
            m->tiene_vibracion = 0;
        }
        return 0;
    }
    if (!m->analogico_fijado) {
        /* Modo analogico fijo: el juego necesita el stick siempre activo. */
        if (padInfoMode(m->puerto, m->ranura, PAD_MODETABLE, -1) > 0) {
            padSetMainMode(m->puerto, m->ranura, PAD_MMODE_DUALSHOCK, PAD_MMODE_LOCK);
        }
        m->analogico_fijado = 1;
        return 0;
    }
    if (!m->estado_listo) {
        if (padGetReqState(m->puerto, m->ranura) != PAD_RSTAT_COMPLETE) {
            return 0;
        }
        if (padInfoAct(m->puerto, m->ranura, -1, 0) > 0) {
            static const char alineacion[6] = { 0, 1, 0xFF, 0xFF, 0xFF, 0xFF };

            padSetActAlign(m->puerto, m->ranura, alineacion);
            m->tiene_vibracion = 1;
        }
        m->estado_listo = 1;
    }
    return 1;
}

static s8 convertir_eje(u8 crudo, int invertir)
{
    int v = (int) crudo - 128;
    int signo = v < 0 ? -1 : 1;
    int magnitud = v * signo;

    if (magnitud <= ZONA_MUERTA_STICK) {
        return 0;
    }
    magnitud = ((magnitud - ZONA_MUERTA_STICK) * RANGO_STICK_N64) / (127 - ZONA_MUERTA_STICK);
    if (magnitud > RANGO_STICK_N64) {
        magnitud = RANGO_STICK_N64;
    }
    v = magnitud * signo;
    return (s8) (invertir ? -v : v);
}

static void leer_mando(int jugador, OSContPad *salida)
{
    Mando *m = &mandos[jugador];
    struct padButtonStatus estado;
    u16 pulsados;
    u16 botones = 0;
    unsigned int i;

    memset(salida, 0, sizeof(*salida));
    salida->errno = CONT_NO_RESPONSE_ERROR;
    botones_ps2[jugador] = 0;
#ifdef GE_DEV
    if (jugador == 0 && leer_guion(salida)) {
        return;
    }
#endif
    if (!preparar_mando(m) || padRead(m->puerto, m->ranura, &estado) == 0) {
        return;
    }
    pulsados = (u16) (0xFFFF ^ estado.btns);
    botones_ps2[jugador] = pulsados;
    for (i = 0; i < sizeof(tabla_botones) / sizeof(tabla_botones[0]); i++) {
        if (pulsados & tabla_botones[i].ps2) {
            botones |= tabla_botones[i].n64;
        }
    }
    /* Modo analogico: stick izquierdo = stick de la N64; stick derecho = botones C. */
    if ((estado.mode >> 4) == 0x7) {
        int rh = (int) estado.rjoy_h - 128;
        int rv = (int) estado.rjoy_v - 128;

        salida->stick_x = convertir_eje(estado.ljoy_h, 0);
        salida->stick_y = convertir_eje(estado.ljoy_v, 1);
        if (rh <= -UMBRAL_BOTONES_C) {
            botones |= L_CBUTTONS;
        } else if (rh >= UMBRAL_BOTONES_C) {
            botones |= R_CBUTTONS;
        }
        if (rv <= -UMBRAL_BOTONES_C) {
            botones |= U_CBUTTONS;
        } else if (rv >= UMBRAL_BOTONES_C) {
            botones |= D_CBUTTONS;
        }
    }
    salida->button = botones;
    salida->errno = 0;
}

static void comprobar_conexiones(void)
{
    u32 ahora = contador_vblank();

    if (ahora - vblank_ultima_comprobacion >= VBLANKS_ENTRE_COMPROBACIONES) {
        vblank_ultima_comprobacion = ahora;
        asignar_puertos();
    }
}

static void avisar_cola(OSMesgQueue *mq)
{
    if (mq != NULL) {
        osSendMesg(mq, NULL, OS_MESG_NOBLOCK);
    }
}

s32 osContInit(OSMesgQueue *mq, u8 *patron, OSContStatus *estados)
{
    int i;

    cola_si = mq;
    *patron = 0;
    for (i = 0; i < MAXCONTROLLERS; i++) {
        OSContPad lectura;

        if (i < MAX_JUGADORES) {
            leer_mando(i, &lectura);
        } else {
            lectura.errno = CONT_NO_RESPONSE_ERROR;
        }
        estados[i].type = CONT_TYPE_NORMAL;
        estados[i].status = (i < MAX_JUGADORES && mandos[i].tiene_vibracion) ? CONT_CARD_ON : 0;
        estados[i].errno = lectura.errno;
        if (lectura.errno == 0) {
            *patron |= 1 << i;
        }
    }
    return 0;
}

s32 osContStartQuery(OSMesgQueue *mq)
{
    comprobar_conexiones();
    avisar_cola(mq);
    return 0;
}

void osContGetQuery(OSContStatus *estados)
{
    int i;

    for (i = 0; i < MAXCONTROLLERS; i++) {
        int conectado = i < MAX_JUGADORES && preparar_mando(&mandos[i]);

        estados[i].type = CONT_TYPE_NORMAL;
        estados[i].status = (conectado && mandos[i].tiene_vibracion) ? CONT_CARD_ON : 0;
        estados[i].errno = conectado ? 0 : CONT_NO_RESPONSE_ERROR;
    }
}

s32 osContStartReadData(OSMesgQueue *mq)
{
    int i;

    for (i = 0; i < MAXCONTROLLERS; i++) {
        if (i < MAX_JUGADORES) {
            leer_mando(i, &lecturas[i]);
        } else {
            memset(&lecturas[i], 0, sizeof(lecturas[i]));
            lecturas[i].errno = CONT_NO_RESPONSE_ERROR;
        }
    }
    avisar_cola(mq);
    return 0;
}

void osContGetReadData(OSContPad *datos)
{
    memcpy(datos, lecturas, sizeof(lecturas));
}

s32 osContReset(OSMesgQueue *mq, OSContStatus *estados)
{
    (void) mq;
    osContGetQuery(estados);
    return 0;
}

/* El DualShock 2 no tiene Controller Pak: osPfsInit responde como si hubiera un accesorio que
 * no es una memoria, que es como el juego reconoce el Rumble Pak antes de llamar a osMotorInit. */
s32 osPfsInit(OSMesgQueue *mq, OSPfs *pfs, int canal)
{
    (void) mq;
    pfs->channel = canal;
    if (canal >= MAX_JUGADORES || !mandos[canal].tiene_vibracion) {
        return PFS_ERR_NOPACK;
    }
    return PFS_ERR_DEVICE;
}

s32 osPfsIsPlug(OSMesgQueue *mq, u8 *patron)
{
    int i;

    (void) mq;
    *patron = 0;
    for (i = 0; i < MAX_JUGADORES; i++) {
        if (mandos[i].tiene_vibracion) {
            *patron |= 1 << i;
        }
    }
    return 0;
}

int mando_vibracion(int canal, int encendido)
{
    Mando *m;
    char alineacion[6] = { 0, 0, 0, 0, 0, 0 };

    if (canal < 0 || canal >= MAX_JUGADORES) {
        return PFS_ERR_NOPACK;
    }
    m = &mandos[canal];
    if (!m->tiene_vibracion || !m->estado_listo) {
        return PFS_ERR_NOPACK;
    }
    /* Motor grande al maximo: el Rumble Pak solo tenia encendido o apagado. */
    alineacion[1] = encendido ? 0xFF : 0;
    if (padSetActDirect(m->puerto, m->ranura, alineacion) == 0) {
        return PFS_ERR_CONTRFAIL;
    }
    m->vibrando = encendido;
    return 0;
}

u16 mando_botones_ps2(int jugador)
{
    return (jugador >= 0 && jugador < MAX_JUGADORES) ? botones_ps2[jugador] : 0;
}

int mando_tiene_vibracion(int canal)
{
    return canal >= 0 && canal < MAX_JUGADORES && mandos[canal].tiene_vibracion;
}

void apagar_vibraciones(void)
{
    int i;

    for (i = 0; i < MAX_JUGADORES; i++) {
        if (mandos[i].vibrando) {
            mando_vibracion(i, 0);
        }
    }
}
