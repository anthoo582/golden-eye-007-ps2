#include <ultra64.h>
#include "personajes/ia.h"
#include "niveles/limpiar_alarmas.h"


void cleanupAlarms(void) {
    alarmDeactivate();
    check_deactivate_gas_sound();
}


