#ifndef BIBLIOTECA_H
#define BIBLIOTECA_H

/* ============================================================
 * biblioteca.h - Biblioteca ISWZ1102
 * Definicion de la estructura Libro y prototipos de operaciones
 * ============================================================ */

#define MAX_LIBROS    10
#define MAX_TITULO   101
#define MAX_AUTOR    51
#define ESTADO_DISP  "Disponible"
#define ESTADO_PREST "Prestado"

typedef struct {
    int  id;
    char titulo[MAX_TITULO];
    char autor[MAX_AUTOR];
    int  anio;
    char estado[12];
} Libro;

int registrar_libro(Libro libros[], int *cantidad);
void mostrar_libros(const Libro libros[], int cantidad);
void buscar_libro(const Libro libros[], int cantidad);
void actualizar_estado(Libro libros[], int cantidad);
void eliminar_libro(Libro libros[], int *cantidad);
int id_existe(const Libro libros[], int cantidad, int id);

#endif
