#include <ultra64.h>
#include "juego/tipos.h"
#include "personajes/impactos_modelo.h"

#define MODELHITENTRIES_LEN 600

extern struct ModelHitEntry *g_ModelHitFreeList; // canonically freedist

/* g_ModelHitEntries es una reserva de ModelHitEntry[600] (manejador_objetos.c). */
extern char g_ModelHitEntries[]; // dword_CODE_bss_80076A50

/**
 * Address: 7F005450
 * 
 * Called by stage load.
 * 
 * Initializes a fixed pool of ModelHitEntry records used while building per-model hit/collision traversal lists.
 * The pool is threaded as a doubly linked free list and consumed by objecthandler.c.
 */
void initModelHitEntryFreeList(void)
{
    s32 i;
    ModelHitEntry *entries = (ModelHitEntry *)g_ModelHitEntries;

    g_ModelHitFreeList = entries;

    entries[0].next = &entries[1];

    for (i = 1; i < MODELHITENTRIES_LEN - 1; i++)
    {
        entries[i].next = &entries[i + 1];
        entries[i].prev = &entries[i - 1];
    }

    entries[MODELHITENTRIES_LEN - 1].prev = &entries[MODELHITENTRIES_LEN - 2];
}
