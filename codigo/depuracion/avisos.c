#include <ultra64.h>
#include "juego/juego.h"
#include "sistema/lectura_rom.h"
#include "depuracion/avisos.h"
#include "sistema/cadenas.h"
#include "memoria/bancos_memoria.h"
#include "depuracion/pantalla_fallo.h"
#include <PR/os.h>
#include "graficos/ajustes_video.h"
#include "memoria/paginas_codigo.h"
#include <PR/R4300.h>
#include "sistema/config_hilos.h"
struct deblistentry
{
    struct deblistentry *next;
    void                *data;
    const char          *name;
    s32                  unused;
};

/**
 * EU .bss 80053e60
*/
#if defined(LEFTOVERDEBUG)
u8 g_DebBuffer[0x400];
#else
u8 g_DebBuffer[0x10];
#endif

u32 g_DebDebugData[] = {0, 0};
struct deblistentry *g_DebList = NULL;
s32 D_800232EC[] = {0, 0, 0};
u8 *g_DebMemPos = g_DebBuffer;

struct deblistentry *debFind(const char *name)
{
    struct deblistentry *entry = g_DebList;
    while (entry != NULL) {
        if (strcmp(entry->name, name) == 0) {
            return entry;
        }
        entry = entry->next;
    }
    return NULL;
}

u8 *debAllocate(s32 size) {
#ifdef LEFTOVERDEBUG
    u8 **pos = &g_DebMemPos;
    u8 *curr = *pos;
    u8 *prev = curr;
    curr += size;

    if (curr > (g_DebBuffer + 0x400))
    {
        curr -= size;
        *pos = curr;
        return mempAllocBytesInBank(size, MEMPOOL_PERMANENT);
    }
    else
    {
        *pos = curr;
    }

    return prev;
#else
    return &g_DebBuffer;
#endif
}

void debAdd(const char *name, void *data) {
#ifdef LEFTOVERDEBUG
    struct deblistentry *entry = debAllocate(sizeof(struct deblistentry));
    entry->next = g_DebList;
    entry->data = data;
    entry->name = name;
    g_DebList = entry;
#endif
}

void debInit(void) {
    debTryAdd(&g_DebDebugData, "deb_c_debug");
    crashInit();
}

void debTryAdd(void* data, const char *name) {
    if (debFind(name) == NULL) {
        debAdd(name, data);
    }
}


void debLoopEntries(void) {
    struct deblistentry *entry = g_DebList;
    while (entry != NULL) {
        // Removed
        entry = entry->next; 
    }
}

/**
 * Removed
 */
void deb70004EBC(void) {
    // Removed
}

/**
 * Removed
 */
void deb70004EC4(s32 arg0, s32 arg1, s32 arg2) {
    // Removed
}
