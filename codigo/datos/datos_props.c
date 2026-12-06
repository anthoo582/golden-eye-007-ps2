#include <ultra64.h>
#include "juego/juego.h"
#include "datos/datos_objetos_personajes.h"

//D:800375D0
#include "recursos/modelos/objetos/propModelFileHeaders.inc.c"

//D:8003A050
#include "recursos/embebidos/skeletons/props.inc.c"



//D:8003A228                     .globl PitemZ_entries
#include "recursos/modelos/objetos/propItemModelFileRecord.inc.c"

#if defined(VERSION_EU)
#include "recursos/modelos/objetos/propExplosionDetailsRecords-eu.inc.c"
#else
//D:8003b224
#include "recursos/modelos/objetos/propExplosionDetailsRecords.inc.c"
#endif
