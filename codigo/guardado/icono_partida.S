/* Icono 3D de la partida en la Memory Card (lo genera herramientas/crear_icono.py). */

    .section .rodata
    .balign 16
    .global icono_partida
icono_partida:
    .incbin "icono_partida.ico"
icono_partida_fin:

    .balign 4
    .global icono_partida_tamanio
icono_partida_tamanio:
    .word icono_partida_fin - icono_partida
