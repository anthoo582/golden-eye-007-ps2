#ifndef GUARDADO_MEMORIA_TARJETA_H
#define GUARDADO_MEMORIA_TARJETA_H

/* EEPROM de 4 Kbit del cartucho: 64 bloques de 8 bytes. */
#define TAMANIO_EEPROM 512

int memory_card_escribiendo(void);

#endif
