#include <tamtypes.h>
#include <kernel.h>
#include <string.h>

#include <ultra64.h>
#include <PR/os.h>

#include "sistema/sistema_ps2.h"
#include "graficos/sintetizador_gs.h"

/* El VI de la N64 avisa en cada retrazo con un mensaje; aqui lo hace un hilo del EE que la
 * interrupcion de VBLANK despierta. El mismo hilo hace avanzar los temporizadores de libultra
 * (osSetTimer), que en la N64 dependian de la interrupcion del contador. */

#define PRIORIDAD_HILO_RETRAZO 1

/* La cola del VI es la de interrupciones del planificador, que tambien recibe el fin de las tareas
 * del RSP y del RDP. Aqui el planificador ejecuta esas tareas en su propio hilo, asi que mientras
 * tanto no vacia la cola: si los retrazos la llenaran, los avisos de fin se perderian y el
 * planificador esperaria para siempre. Un retrazo perdido no cuesta nada (el VI de la N64 tambien
 * los descarta con la cola llena), asi que se dejan libres los huecos de esos dos avisos. */
#define HUECOS_RESERVADOS_VI   2

static s32 semaforo_retrazo = -1;
static volatile u32 cantidad_vblank;
static u8 pila_retrazo[16 * 1024] __attribute__((aligned(16)));

static OSMesgQueue *volatile cola_vi;
static OSMesg mensaje_vi;
static u32 retrazos_por_mensaje = 1;

static OSTimer *temporizadores;

extern void *_gp;

#ifdef GE_DEV
/* Muestreo del hilo que interrumpe cada VBLANK: cada 10 segundos el registro dice que hilo del EE
 * ocupa la CPU y en que cola espera cada hilo del juego, lo que distingue un hilo que no suelta
 * la CPU de un bloqueo mutuo (todo esperando y solo corre el hilo inactivo). */
#define MUESTRAS_HILO         64
#define RETRAZOS_ENTRE_PERFIL 600
static s32 muestras_hilo[MUESTRAS_HILO];
/* PC interrumpido por cada VBLANK (EPC del COP0, que el despachador de interrupciones del kernel
 * no toca antes de llamar al manejador). Cubre el ultimo segundo: si un cuadro tarda demasiado,
 * medidor_cerrar_cuadro pide la lista para ver donde estuvo el hilo. */
static u32 muestras_pc[MUESTRAS_HILO];

static void tomar_muestra(void)
{
    u32 epc;

    __asm__ volatile("mfc0 %0, $14" : "=r"(epc));
    muestras_hilo[cantidad_vblank % MUESTRAS_HILO] = _iGetThreadId();
    muestras_pc[cantidad_vblank % MUESTRAS_HILO] = epc;
}

/* Las muestras de los ultimos `retrazos` VBLANK agrupadas por hilo y PC, de la mas repetida a la
 * menos; con el mapa del enlace dicen en que funcion estuvo cada hilo durante un cuadro largo. */
void mostrar_muestras_pc(u32 retrazos)
{
    u32 pc[MUESTRAS_HILO];
    s32 hilo[MUESTRAS_HILO];
    int veces[MUESTRAS_HILO];
    int total = 0;
    u32 fin = cantidad_vblank;
    u32 n;
    int i;
    int listados;

    if (retrazos > MUESTRAS_HILO) {
        retrazos = MUESTRAS_HILO;
    }
    for (n = fin - retrazos; n != fin; n++) {
        u32 p = muestras_pc[n % MUESTRAS_HILO];
        s32 h = muestras_hilo[n % MUESTRAS_HILO];

        for (i = 0; i < total && (pc[i] != p || hilo[i] != h); i++) {
        }
        if (i == total) {
            pc[total] = p;
            hilo[total] = h;
            veces[total++] = 0;
        }
        veces[i]++;
    }
    for (listados = 0; listados < 8 && total > 0; listados++) {
        int mejor = 0;

        for (i = 1; i < total; i++) {
            if (veces[i] > veces[mejor]) {
                mejor = i;
            }
        }
        registrar("perfil: hilo ee %d en %08x %d de %u retrazos", (int) hilo[mejor], (unsigned) pc[mejor],
                  veces[mejor], (unsigned) retrazos);
        pc[mejor] = pc[--total];
        hilo[mejor] = hilo[total];
        veces[mejor] = veces[total];
    }
}

#ifdef GE_RASTRO
/* make DEV=1 OPT="-O2 -g -finstrument-functions" EXTRA_DEFINES=-DGE_RASTRO: las ultimas funciones
 * en las que se entro, para ver donde gira un hilo que no suelta la CPU. El EPC que lee el VBLANK
 * no sirve para eso en PCSX2: siempre cae dentro del despachador de interrupciones del kernel. */
#define RASTRO 64
static void *rastro_fn[RASTRO];
static void *rastro_desde[RASTRO];
static volatile u32 rastro_n;
static volatile int rastro_pausado;

void __attribute__((no_instrument_function)) __cyg_profile_func_enter(void *fn, void *desde)
{
    if (!rastro_pausado) {
        u32 i = rastro_n++ % RASTRO;

        rastro_fn[i] = fn;
        rastro_desde[i] = desde;
    }
}

void __attribute__((no_instrument_function)) __cyg_profile_func_exit(void *fn, void *desde)
{
    (void) fn;
    (void) desde;
}

static void __attribute__((no_instrument_function)) mostrar_rastro(void)
{
    void *fn[RASTRO];
    void *desde[RASTRO];
    u32 fin;
    u32 i;

    rastro_pausado = 1;
    fin = rastro_n;
    for (i = 0; i < RASTRO; i++) {
        fn[i] = rastro_fn[(fin + i) % RASTRO];
        desde[i] = rastro_desde[(fin + i) % RASTRO];
    }
    for (i = 0; i < RASTRO; i++) {
        registrar("rastro: %p desde %p", fn[i], desde[i]);
    }
    rastro_pausado = 0;
}
#endif

static void mostrar_perfil(void)
{
    s32 mejor = 0;
    int veces_mejor = 0;
    int i;
    int j;

    for (i = 0; i < MUESTRAS_HILO; i++) {
        int veces = 0;

        for (j = 0; j < MUESTRAS_HILO; j++) {
            if (muestras_hilo[j] == muestras_hilo[i]) {
                veces++;
            }
        }
        if (veces > veces_mejor) {
            veces_mejor = veces;
            mejor = muestras_hilo[i];
        }
    }
#ifdef GE_RASTRO
    /* Un hilo que ocupa la mitad del muestreo o mas puede estar en un bucle sin fin. */
    if (veces_mejor >= MUESTRAS_HILO / 2) {
        mostrar_rastro();
    }
#endif
    registrar("perfil: hilo ee %d en %d de %d retrazos", (int) mejor, veces_mejor, MUESTRAS_HILO);
    mostrar_hilos();
}
#endif

static s32 manejador_vblank(s32 causa)
{
    (void) causa;
#ifdef GE_DEV
    tomar_muestra();
#endif
    cantidad_vblank++;
    gs_en_vblank();
    iSignalSema(semaforo_retrazo);
    ExitHandler();
    return 0;
}

u32 contador_vblank(void)
{
    return cantidad_vblank;
}

static void hilo_retrazo(void *parametro)
{
    u32 retrazo = 0;

    (void) parametro;
    for (;;) {
        WaitSema(semaforo_retrazo);
        retrazo++;
        if (cola_vi != NULL && retrazos_por_mensaje != 0 && (retrazo % retrazos_por_mensaje) == 0 &&
            (cola_vi->msgCount <= HUECOS_RESERVADOS_VI ||
             cola_vi->validCount + HUECOS_RESERVADOS_VI < cola_vi->msgCount)) {
            osSendMesg(cola_vi, mensaje_vi, OS_MESG_NOBLOCK);
        }
        avanzar_temporizadores();
#ifdef GE_DEV
        if (retrazo % RETRAZOS_ENTRE_PERFIL == 0) {
            mostrar_perfil();
        }
#endif
    }
}

void inicializar_retrazo(void)
{
    ee_sema_t sema;
    ee_thread_t th;
    s32 id;

    memset(&sema, 0, sizeof(sema));
    sema.init_count = 0;
    /* Los retrazos que el hilo no alcanza a atender no se acumulan, como en el VI. */
    sema.max_count = 1;
    semaforo_retrazo = CreateSema(&sema);

    memset(&th, 0, sizeof(th));
    th.func = (void *) hilo_retrazo;
    th.stack = pila_retrazo;
    th.stack_size = sizeof(pila_retrazo);
    th.gp_reg = &_gp;
    th.initial_priority = PRIORIDAD_HILO_RETRAZO;
    id = CreateThread(&th);
    if (id < 0) {
        detener_por_error("no se pudo crear el hilo del retrazo");
    }
    StartThread(id, NULL);

    AddIntcHandler(INTC_VBLANK_S, manejador_vblank, 0);
    EnableIntc(INTC_VBLANK_S);
}

void osCreateViManager(OSPri prioridad)
{
    (void) prioridad;
}

void osViSetEvent(OSMesgQueue *mq, OSMesg mensaje, u32 retrazos)
{
    int intr = DI();

    mensaje_vi = mensaje;
    retrazos_por_mensaje = retrazos;
    cola_vi = mq;
    if (intr) {
        EI();
    }
}

int osSetTimer(OSTimer *t, OSTime cuenta, OSTime intervalo, OSMesgQueue *mq, OSMesg mensaje)
{
    OSTimer *p;
    int intr;

    t->interval = intervalo;
    t->value = tiempo_actual() + (cuenta != 0 ? cuenta : intervalo);
    t->mq = mq;
    t->msg = mensaje;

    intr = DI();
    for (p = temporizadores; p != NULL; p = p->next) {
        if (p == t) {
            break;
        }
    }
    if (p == NULL) {
        t->prev = NULL;
        t->next = temporizadores;
        if (temporizadores != NULL) {
            temporizadores->prev = t;
        }
        temporizadores = t;
    }
    if (intr) {
        EI();
    }
    return 0;
}

static void quitar_temporizador(OSTimer *t)
{
    if (t->prev != NULL) {
        t->prev->next = t->next;
    } else {
        temporizadores = t->next;
    }
    if (t->next != NULL) {
        t->next->prev = t->prev;
    }
    t->next = t->prev = NULL;
}

s32 osStopTimer(OSTimer *t)
{
    OSTimer *p;
    s32 resultado = -1;
    int intr = DI();

    for (p = temporizadores; p != NULL; p = p->next) {
        if (p == t) {
            quitar_temporizador(t);
            resultado = 0;
            break;
        }
    }
    if (intr) {
        EI();
    }
    return resultado;
}

void avanzar_temporizadores(void)
{
    struct {
        OSMesgQueue *cola;
        OSMesg mensaje;
    } vencidos[16];
    int cantidad = 0;
    int i;
    u64 ahora = tiempo_actual();
    OSTimer *t;
    OSTimer *siguiente;
    int intr = DI();

    for (t = temporizadores; t != NULL; t = siguiente) {
        siguiente = t->next;
        if (ahora < t->value) {
            continue;
        }
        if (t->mq != NULL && cantidad < (int) (sizeof(vencidos) / sizeof(vencidos[0]))) {
            vencidos[cantidad].cola = t->mq;
            vencidos[cantidad].mensaje = t->msg;
            cantidad++;
        }
        if (t->interval != 0) {
            t->value += t->interval;
            if (t->value <= ahora) {
                t->value = ahora + t->interval;
            }
        } else {
            quitar_temporizador(t);
        }
    }
    if (intr) {
        EI();
    }
    for (i = 0; i < cantidad; i++) {
        osSendMesg(vencidos[i].cola, vencidos[i].mensaje, OS_MESG_NOBLOCK);
    }
}
