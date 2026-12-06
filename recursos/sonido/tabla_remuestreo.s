# Tabla de interpolacion del remuestreo (64 fases x 4 coeficientes s16 de la N64), de los datos
# de aspMain; la carga microcodigo_audio.c al iniciar el audio.

.section .data

.incbin "recursos/sonido/tabla_remuestreo.bin"
