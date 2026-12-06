#include <ultra64.h>
#include "audio/efectos_sonido.h"
#include <PR/libaudio.h>
#include "jugador/vista_bond.h"

void cleanupSFXRelated(void) {
    if (g_TankSfxState[0] != 0)
    {
        if (sndGetPlayingState(g_TankSfxState[0]) != AL_STOPPED)
        {
            sndDeactivate(g_TankSfxState[0]);
        }
    }

    if (g_TankSfxState[1] != 0)
    {
        if (sndGetPlayingState(g_TankSfxState[1]) != AL_STOPPED)
        {
            sndDeactivate(g_TankSfxState[1]);
        }
    }

}
