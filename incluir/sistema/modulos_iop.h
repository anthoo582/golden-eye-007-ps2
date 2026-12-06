#ifndef SISTEMA_MODULOS_IOP_H
#define SISTEMA_MODULOS_IOP_H

#include <ultra64.h>

#define DECLARAR_MODULO_IOP(nombre) \
    extern u8 irx_##nombre[];       \
    extern u32 irx_##nombre##_tamanio

DECLARAR_MODULO_IOP(sio2man);
DECLARAR_MODULO_IOP(padman);
DECLARAR_MODULO_IOP(mtapman);
DECLARAR_MODULO_IOP(mcman);
DECLARAR_MODULO_IOP(mcserv);
DECLARAR_MODULO_IOP(libsd);
DECLARAR_MODULO_IOP(audsrv);
DECLARAR_MODULO_IOP(usbd);
DECLARAR_MODULO_IOP(bdm);
DECLARAR_MODULO_IOP(bdmfs_fatfs);
DECLARAR_MODULO_IOP(usbmass_bd);

#endif
