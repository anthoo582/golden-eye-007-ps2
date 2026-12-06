/* Modulos del IOP de ps2sdk incrustados en el ELF: no dependen de la BIOS ni del medio de
 * arranque, y OPL los conserva al reiniciar el IOP. */

.macro MODULO nombre, archivo
    .section .data
    .balign 16
    .global irx_\nombre
irx_\nombre:
    .incbin "\archivo"
irx_\nombre\()_fin:
    .balign 4
    .global irx_\nombre\()_tamanio
irx_\nombre\()_tamanio:
    .word irx_\nombre\()_fin - irx_\nombre
.endm

MODULO sio2man,     "sio2man.irx"
MODULO padman,      "padman.irx"
MODULO mtapman,     "mtapman.irx"
MODULO mcman,       "mcman.irx"
MODULO mcserv,      "mcserv.irx"
MODULO libsd,       "libsd.irx"
MODULO audsrv,      "audsrv.irx"
MODULO usbd,        "usbd.irx"
MODULO bdm,         "bdm.irx"
MODULO bdmfs_fatfs, "bdmfs_fatfs.irx"
MODULO usbmass_bd,  "usbmass_bd.irx"
