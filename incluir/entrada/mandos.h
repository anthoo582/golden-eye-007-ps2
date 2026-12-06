#ifndef ENTRADA_MANDOS_H
#define ENTRADA_MANDOS_H

/* DualShock 2 (entrada/mandos.c): vibracion para osMotorStart/osMotorStop. */
int mando_vibracion(int canal, int encendido);
int mando_tiene_vibracion(int canal);
void apagar_vibraciones(void);

/* Botones del DualShock 2 pulsados en la ultima lectura (mascara PAD_* de libpad). */
u16 mando_botones_ps2(int jugador);

#endif
