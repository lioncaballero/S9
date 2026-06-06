#ifndef VALIDACIONES_H
#define VALIDACIONES_H

/* ============================================================
 * validaciones.h - Biblioteca ISWZ1102
 * Prototipos de funciones de entrada segura
 * ============================================================ */

int leer_entero(const char *prompt, int min, int max);
int leer_entero_positivo(const char *prompt);
void leer_cadena(const char *prompt, char *destino, int max_len);
int leer_anio(const char *prompt);
void limpiar_buffer(void);
int confirmar(const char *prompt);

#endif
