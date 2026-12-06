#include <tamtypes.h>
#include <kernel.h>
#include <string.h>

#include <ultra64.h>
#include <PR/os.h>

#include "sistema/sistema_ps2.h"
#include "sistema/config_hilos.h"

/* Los hilos de libultra pasan a hilos del kernel del EE. El planificador del EE tambien es
 * por prioridad y sin reparto de tiempo, como el de la N64, asi que el orden de ejecucion se
 * conserva si se mantiene el orden de las prioridades. Cada hilo se bloquea en un semaforo
 * propio; las colas de espera de los OSMesgQueue siguen siendo las listas de libultra. */

#define MAX_HILOS             16
#define PILA_HILO             (64 * 1024)
/* Las pilas de la N64 son de pocos KB; el codigo compilado con GCC necesita mas. */
#define PILA_HILO_PRINCIPAL   (256 * 1024)

typedef struct {
    OSThread *hilo;
    s32 id_ee;
    s32 semaforo;
    void (*entrada)(void *);
    void *argumento;
    u8 *pila;
    u32 tamanio_pila;
#ifdef GE_DEV
    OSMesgQueue *esperando;
    void *llamador;
#endif
} RanuraHilo;

static RanuraHilo ranuras[MAX_HILOS];
static OSThread hilos_externos[MAX_HILOS];
static u8 pilas[MAX_HILOS - 1][PILA_HILO] __attribute__((aligned(16)));
static u8 pila_principal[PILA_HILO_PRINCIPAL] __attribute__((aligned(16)));
static int pila_principal_usada;
static int pilas_usadas;

extern void *_gp;

int prioridad_ee(OSPri prioridad)
{
    /* N64: 0 (inactivo) .. 255, mayor es mas importante.
     * EE: 1 .. 127, menor es mas importante; el 0 queda para el hilo del retrazo. */
    if (prioridad < 0) {
        prioridad = 0;
    } else if (prioridad > 255) {
        prioridad = 255;
    }
    return 127 - (prioridad * 126) / 255;
}

static s32 crear_semaforo(int inicial, int maximo)
{
    ee_sema_t s;

    memset(&s, 0, sizeof(s));
    s.init_count = inicial;
    s.max_count = maximo;
    return CreateSema(&s);
}

static RanuraHilo *ranura_de(OSThread *t)
{
    int i;

    for (i = 0; i < MAX_HILOS; i++) {
        if (ranuras[i].hilo == t) {
            return &ranuras[i];
        }
    }
    return NULL;
}

static RanuraHilo *ranura_libre(void)
{
    int i;

    for (i = 0; i < MAX_HILOS; i++) {
        if (ranuras[i].hilo == NULL) {
            return &ranuras[i];
        }
    }
    detener_por_error("no quedan ranuras de hilos");
}

/* Hilo que llama: si no lo creo osCreateThread (el hilo de arranque o uno de una biblioteca),
 * se le asigna un OSThread propio la primera vez que usa una cola. */
static RanuraHilo *ranura_actual(void)
{
    s32 id = GetThreadId();
    RanuraHilo *r;
    int i;
    int intr;

    for (i = 0; i < MAX_HILOS; i++) {
        if (ranuras[i].hilo != NULL && ranuras[i].id_ee == id) {
            return &ranuras[i];
        }
    }
    intr = DI();
    r = ranura_libre();
    i = r - ranuras;
    memset(&hilos_externos[i], 0, sizeof(OSThread));
    hilos_externos[i].priority = OS_PRIORITY_APPMAX;
    hilos_externos[i].state = OS_STATE_RUNNING;
    r->hilo = &hilos_externos[i];
    r->id_ee = id;
    if (intr) {
        EI();
    }
    r->semaforo = crear_semaforo(0, 1024);
    return r;
}

OSThread *hilo_actual(void)
{
    return ranura_actual()->hilo;
}

void inicializar_hilos(void)
{
    memset(ranuras, 0, sizeof(ranuras));
    pila_principal_usada = 0;
    pilas_usadas = 0;
}

static void encolar_por_prioridad(OSThread **cola, OSThread *t)
{
    while (*cola != NULL && (*cola)->priority >= t->priority) {
        cola = &(*cola)->next;
    }
    t->next = *cola;
    *cola = t;
}

static OSThread *desencolar(OSThread **cola)
{
    OSThread *t = *cola;

    if (t != NULL) {
        *cola = t->next;
        t->next = NULL;
    }
    return t;
}

static void despertar(OSThread *t)
{
    RanuraHilo *r = ranura_de(t);

    if (r != NULL) {
        t->state = OS_STATE_RUNNABLE;
        SignalSema(r->semaforo);
    }
}

static void trampolin(void *parametro)
{
    RanuraHilo *r = (RanuraHilo *) parametro;

    r->hilo->state = OS_STATE_RUNNING;
    r->entrada(r->argumento);
    r->hilo->state = OS_STATE_STOPPED;
    ExitThread();
}

void osCreateThread(OSThread *t, OSId id, void (*entrada)(void *), void *argumento, void *pila, OSPri prioridad)
{
    RanuraHilo *r;
    ee_thread_t th;

    (void) pila;
    r = ranura_de(t);
    if (r == NULL) {
        r = ranura_libre();
        r->semaforo = crear_semaforo(0, 1024);
    }

    memset(t, 0, sizeof(OSThread));
    t->id = id;
    t->priority = prioridad;
    t->state = OS_STATE_STOPPED;

    r->hilo = t;
    r->entrada = entrada;
    r->argumento = argumento;
    if (r->pila == NULL) {
        if (id == MAIN_THREAD_ID && !pila_principal_usada) {
            r->pila = pila_principal;
            r->tamanio_pila = sizeof(pila_principal);
            pila_principal_usada = 1;
        } else {
            if (pilas_usadas >= MAX_HILOS - 1) {
                detener_por_error("no quedan pilas de hilos");
            }
            r->pila = pilas[pilas_usadas++];
            r->tamanio_pila = PILA_HILO;
        }
    }

    memset(&th, 0, sizeof(th));
    th.func = (void *) trampolin;
    th.stack = r->pila;
    th.stack_size = r->tamanio_pila;
    th.gp_reg = &_gp;
    th.initial_priority = prioridad_ee(prioridad);
    r->id_ee = CreateThread(&th);
    if (r->id_ee < 0) {
        detener_por_error("CreateThread fallo");
    }
}

void osStartThread(OSThread *t)
{
    RanuraHilo *r = ranura_de(t);

    if (r == NULL || r->id_ee < 0) {
        return;
    }
    if (t->state == OS_STATE_STOPPED) {
        t->state = OS_STATE_RUNNABLE;
        StartThread(r->id_ee, r);
    } else {
        ResumeThread(r->id_ee);
    }
}

void osStopThread(OSThread *t)
{
    RanuraHilo *r = (t == NULL) ? ranura_actual() : ranura_de(t);

    if (r == NULL) {
        return;
    }
    r->hilo->state = OS_STATE_STOPPED;
    if (r->id_ee == GetThreadId()) {
        SleepThread();
    } else {
        SuspendThread(r->id_ee);
    }
}

void osDestroyThread(OSThread *t)
{
    RanuraHilo *r = (t == NULL) ? ranura_actual() : ranura_de(t);
    s32 id;

    if (r == NULL) {
        return;
    }
    id = r->id_ee;
    r->hilo = NULL;
    r->id_ee = -1;
    /* La pila queda asignada a la ranura y se reutiliza si el juego vuelve a crear un hilo. */
    if (id == GetThreadId()) {
        ExitDeleteThread();
    }
    TerminateThread(id);
    DeleteThread(id);
}

void osSetThreadPri(OSThread *t, OSPri prioridad)
{
    RanuraHilo *r = (t == NULL) ? ranura_actual() : ranura_de(t);

    if (r == NULL) {
        return;
    }
    r->hilo->priority = prioridad;
    ChangeThreadPriority(r->id_ee, prioridad_ee(prioridad));
}

OSPri osGetThreadPri(OSThread *t)
{
    RanuraHilo *r = (t == NULL) ? ranura_actual() : ranura_de(t);

    return (r != NULL) ? r->hilo->priority : 0;
}

OSId osGetThreadId(OSThread *t)
{
    RanuraHilo *r = (t == NULL) ? ranura_actual() : ranura_de(t);

    return (r != NULL) ? r->hilo->id : 0;
}

void osYieldThread(void)
{
    RotateThreadReadyQueue(prioridad_ee(ranura_actual()->hilo->priority));
}

void osCreateMesgQueue(OSMesgQueue *mq, OSMesg *mensajes, s32 cantidad)
{
    mq->mtqueue = NULL;
    mq->fullqueue = NULL;
    mq->validCount = 0;
    mq->first = 0;
    mq->msgCount = cantidad;
    mq->msg = mensajes;
}

#ifdef GE_DEV
#define ANOTAR_ESPERA(r, mq, dir) ((r)->esperando = (mq), (r)->llamador = (dir))
#else
#define ANOTAR_ESPERA(r, mq, dir) ((void) (dir))
#endif

s32 osRecvMesg(OSMesgQueue *mq, OSMesg *mensaje, s32 bandera)
{
    OSThread *a_despertar;
    int intr = DI();

    while (mq->validCount == 0) {
        RanuraHilo *propio;

        if (bandera == OS_MESG_NOBLOCK) {
            if (intr) {
                EI();
            }
            return -1;
        }
        if (intr) {
            EI();
        }
        propio = ranura_actual();
        intr = DI();
        if (mq->validCount != 0) {
            break;
        }
        propio->hilo->state = OS_STATE_WAITING;
        encolar_por_prioridad(&mq->mtqueue, propio->hilo);
        ANOTAR_ESPERA(propio, mq, __builtin_return_address(0));
        if (intr) {
            EI();
        }
        WaitSema(propio->semaforo);
        ANOTAR_ESPERA(propio, NULL, NULL);
        intr = DI();
    }

    if (mensaje != NULL) {
        *mensaje = mq->msg[mq->first];
    }
    mq->first = (mq->first + 1) % mq->msgCount;
    mq->validCount--;
    a_despertar = desencolar(&mq->fullqueue);
    if (intr) {
        EI();
    }
    if (a_despertar != NULL) {
        despertar(a_despertar);
    }
    return 0;
}

static s32 enviar(OSMesgQueue *mq, OSMesg mensaje, s32 bandera, int al_frente, void *llamador)
{
    OSThread *a_despertar;
    int intr = DI();

    while (mq->validCount >= mq->msgCount) {
        RanuraHilo *propio;

        if (bandera == OS_MESG_NOBLOCK) {
            if (intr) {
                EI();
            }
            return -1;
        }
        if (intr) {
            EI();
        }
        propio = ranura_actual();
        intr = DI();
        if (mq->validCount < mq->msgCount) {
            break;
        }
        propio->hilo->state = OS_STATE_WAITING;
        encolar_por_prioridad(&mq->fullqueue, propio->hilo);
        ANOTAR_ESPERA(propio, mq, llamador);
        if (intr) {
            EI();
        }
        WaitSema(propio->semaforo);
        ANOTAR_ESPERA(propio, NULL, NULL);
        intr = DI();
    }

    if (al_frente) {
        mq->first = (mq->first + mq->msgCount - 1) % mq->msgCount;
        mq->msg[mq->first] = mensaje;
    } else {
        mq->msg[(mq->first + mq->validCount) % mq->msgCount] = mensaje;
    }
    mq->validCount++;
    a_despertar = desencolar(&mq->mtqueue);
    if (intr) {
        EI();
    }
    if (a_despertar != NULL) {
        despertar(a_despertar);
    }
    return 0;
}

s32 osSendMesg(OSMesgQueue *mq, OSMesg mensaje, s32 bandera)
{
    return enviar(mq, mensaje, bandera, 0, __builtin_return_address(0));
}

s32 osJamMesg(OSMesgQueue *mq, OSMesg mensaje, s32 bandera)
{
    return enviar(mq, mensaje, bandera, 1, __builtin_return_address(0));
}

#ifdef GE_DEV
/* Estado de cada hilo del juego: el que espera en una cola anota cual y desde donde se llamo,
 * lo que basta para reconocer un bloqueo mutuo. */
void mostrar_hilos(void)
{
    int i;

    for (i = 0; i < MAX_HILOS; i++) {
        RanuraHilo *r = &ranuras[i];

        if (r->hilo == NULL) {
            continue;
        }
        registrar("hilo %d (ee %d, prioridad %d): estado %d, cola %p (%d de %d), desde %p", (int) r->hilo->id,
                  (int) r->id_ee, (int) r->hilo->priority, (int) r->hilo->state, (void *) r->esperando,
                  r->esperando != NULL ? (int) r->esperando->validCount : 0,
                  r->esperando != NULL ? (int) r->esperando->msgCount : 0, r->llamador);
        /* El estado del kernel distingue una espera fuera de las colas de libultra (un semaforo de
         * la capa PS2, una RPC al IOP) de un hilo listo que no recibe la CPU. */
        {
            ee_thread_status_t st;

            if (ReferThreadStatus(r->id_ee, &st) >= 0) {
                registrar("  kernel: estado %d, prioridad %d, espera tipo %d id %d (semaforo propio %d)",
                          (int) st.status, (int) st.current_priority, (int) st.waitType, (int) st.waitId,
                          (int) r->semaforo);
            }
        }
    }
}
#endif

typedef struct {
    OSMesgQueue *cola;
    OSMesg mensaje;
} EventoSistema;

static EventoSistema eventos[OS_NUM_EVENTS];

void osSetEventMesg(OSEvent evento, OSMesgQueue *mq, OSMesg mensaje)
{
    if (evento < OS_NUM_EVENTS) {
        eventos[evento].cola = mq;
        eventos[evento].mensaje = mensaje;
    }
}

void enviar_evento_sistema(OSEvent evento)
{
    if (evento < OS_NUM_EVENTS && eventos[evento].cola != NULL) {
        if (osSendMesg(eventos[evento].cola, eventos[evento].mensaje, OS_MESG_NOBLOCK) != 0) {
            registrar("evento %u perdido: cola llena", (unsigned) evento);
        }
    }
}

/* Secciones criticas de libultra: en la N64 enmascaran interrupciones del CPU y con ellas los
 * cambios de hilo. En el EE el estado de las interrupciones forma parte del contexto de cada hilo,
 * igual que el registro de estado en libultra, asi que no se guarda nada global: el valor devuelto
 * dice como estaban y es lo que se pasa para restaurarlas. Cualquier mascara distinta de
 * OS_IM_NONE deja las interrupciones habilitadas (el EE no separa las fuentes de la N64). */
u32 __osDisableInt(void)
{
    return (u32) DI();
}

void __osRestoreInt(u32 habilitadas)
{
    if (habilitadas) {
        EI();
    }
}

OSIntMask osSetIntMask(OSIntMask mascara)
{
    int habilitadas = DI();

    if (mascara != OS_IM_NONE) {
        EI();
    }
    return habilitadas ? OS_IM_ALL : OS_IM_NONE;
}
