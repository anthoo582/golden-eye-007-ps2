#include <ultra64.h>
#include <PR/os.h>

#include "entrada/mandos.h"

/* En la N64 el Rumble Pak se encendia escribiendo 1 o 0 en la direccion 0xC000 del accesorio
 * con comandos del PIF. En la PS2 se usa el motor grande del DualShock 2 con la misma API:
 * osMotorInit comprueba que el mando vibra, osMotorStart y osMotorStop lo encienden y apagan. */

s32 osMotorInit(OSMesgQueue *mq, OSPfs *pfs, int canal)
{
    pfs->queue = mq;
    pfs->channel = canal;
    pfs->status = 0;
    pfs->activebank = 128;
    if (!mando_tiene_vibracion(canal)) {
        return PFS_ERR_NOPACK;
    }
    return mando_vibracion(canal, 0);
}

s32 osMotorStart(OSPfs *pfs)
{
    return mando_vibracion(pfs->channel, 1);
}

s32 osMotorStop(OSPfs *pfs)
{
    return mando_vibracion(pfs->channel, 0);
}
