/* ============================================================
 * biblioteca.c - Biblioteca ISWZ1102
 * Operaciones sobre libros
 * ============================================================ */

#include "biblioteca.h"
#include "validaciones.h"

#include <stdio.h>
#include <string.h>
#include <ctype.h>

static void a_minusculas(char *dst, const char *src, int max) {
    int i;
    for (i = 0; i < max - 1 && src[i] != '\0'; i++) {
        dst[i] = (char)tolower((unsigned char)src[i]);
    }
    dst[i] = '\0';
}

static void imprimir_separador(void) {
    printf("+-------+----------------------------------+----------------------+------+------------+\n");
}

int id_existe(const Libro libros[], int cantidad, int id) {
    for (int i = 0; i < cantidad; i++) {
        if (libros[i].id == id) {
            return 1;
        }
    }
    return 0;
}

int registrar_libro(Libro libros[], int *cantidad) {
    if (*cantidad >= MAX_LIBROS) {
        printf("\n  [!] La biblioteca esta llena. Maximo %d libros.\n", MAX_LIBROS);
        return 0;
    }

    Libro nuevo;

    printf("\n  -- Registro de nuevo libro -----------------------\n");

    while (1) {
        nuevo.id = leer_entero("  ID del libro (entero positivo): ", 1, 99999);
        if (!id_existe(libros, *cantidad, nuevo.id)) {
            break;
        }
        printf("  [!] El ID %d ya esta en uso. Elija otro.\n", nuevo.id);
    }

    leer_cadena("  Titulo (max. 100 chars): ", nuevo.titulo, MAX_TITULO);
    leer_cadena("  Autor  (max. 50 chars) : ", nuevo.autor, MAX_AUTOR);
    nuevo.anio = leer_anio("  Anio de publicacion    : ");

    strncpy(nuevo.estado, ESTADO_DISP, sizeof(nuevo.estado) - 1U);
    nuevo.estado[sizeof(nuevo.estado) - 1U] = '\0';

    libros[*cantidad] = nuevo;
    (*cantidad)++;

    printf("\n  [OK] Libro \"%s\" registrado exitosamente.\n", nuevo.titulo);
    return 1;
}

void mostrar_libros(const Libro libros[], int cantidad) {
    printf("\n");

    if (cantidad == 0) {
        printf("  No hay libros registrados.\n");
        return;
    }

    imprimir_separador();
    printf("| %-5s | %-32s | %-20s | %-4s | %-10s |\n",
           "ID", "Titulo", "Autor", "Anio", "Estado");
    imprimir_separador();

    for (int i = 0; i < cantidad; i++) {
        char titulo_v[33];
        char autor_v[21];

        strncpy(titulo_v, libros[i].titulo, sizeof(titulo_v) - 1U);
        titulo_v[sizeof(titulo_v) - 1U] = '\0';

        strncpy(autor_v, libros[i].autor, sizeof(autor_v) - 1U);
        autor_v[sizeof(autor_v) - 1U] = '\0';

        printf("| %-5d | %-32s | %-20s | %-4d | %-10s |\n",
               libros[i].id,
               titulo_v,
               autor_v,
               libros[i].anio,
               libros[i].estado);
    }

    imprimir_separador();
    printf("  Total: %d libro(s) registrado(s).\n", cantidad);
}

void buscar_libro(const Libro libros[], int cantidad) {
    if (cantidad == 0) {
        printf("\n  No hay libros registrados.\n");
        return;
    }

    printf("\n  -- Buscar libro ----------------------------------\n");
    printf("  1. Buscar por ID\n");
    printf("  2. Buscar por titulo\n");

    int opcion = leer_entero("  Opcion: ", 1, 2);
    int encontrado = 0;

    if (opcion == 1) {
        int id = leer_entero("  Ingrese el ID: ", 1, 99999);

        for (int i = 0; i < cantidad; i++) {
            if (libros[i].id == id) {
                printf("\n  -- Resultado -------------------------------------\n");
                printf("  ID     : %d\n", libros[i].id);
                printf("  Titulo : %s\n", libros[i].titulo);
                printf("  Autor  : %s\n", libros[i].autor);
                printf("  Anio   : %d\n", libros[i].anio);
                printf("  Estado : %s\n", libros[i].estado);
                printf("  -------------------------------------------------\n");
                encontrado = 1;
                break;
            }
        }

        if (!encontrado) {
            printf("\n  [!] No se encontro ningun libro con ese ID.\n");
        }
        return;
    }

    char patron[MAX_TITULO];
    char titulo_lower[MAX_TITULO];
    char patron_lower[MAX_TITULO];

    leer_cadena("  Ingrese el titulo o parte del titulo: ", patron, MAX_TITULO);
    a_minusculas(patron_lower, patron, MAX_TITULO);

    printf("\n  -- Resultados ------------------------------------\n");
    for (int i = 0; i < cantidad; i++) {
        a_minusculas(titulo_lower, libros[i].titulo, MAX_TITULO);

        if (strstr(titulo_lower, patron_lower) != NULL) {
            printf("  ID: %-5d | Titulo: %-32s | Autor: %-20s | Anio: %d | Estado: %s\n",
                   libros[i].id,
                   libros[i].titulo,
                   libros[i].autor,
                   libros[i].anio,
                   libros[i].estado);
            encontrado = 1;
        }
    }

    if (!encontrado) {
        printf("  Sin resultados.\n");
    }
    printf("  -------------------------------------------------\n");
}

void actualizar_estado(Libro libros[], int cantidad) {
    if (cantidad == 0) {
        printf("\n  No hay libros registrados.\n");
        return;
    }

    printf("\n  -- Actualizar estado -----------------------------\n");
    int id = leer_entero("  Ingrese el ID del libro: ", 1, 99999);

    for (int i = 0; i < cantidad; i++) {
        if (libros[i].id == id) {
            int esta_disponible = (strcmp(libros[i].estado, ESTADO_DISP) == 0);
            const char *nuevo_estado = esta_disponible ? ESTADO_PREST : ESTADO_DISP;

            printf("  Libro         : \"%s\"\n", libros[i].titulo);
            printf("  Estado actual : %s\n", libros[i].estado);
            printf("  Nuevo estado  : %s\n", nuevo_estado);

            if (confirmar("  Confirma el cambio?")) {
                strncpy(libros[i].estado, nuevo_estado, sizeof(libros[i].estado) - 1U);
                libros[i].estado[sizeof(libros[i].estado) - 1U] = '\0';
                printf("  [OK] Estado actualizado a \"%s\".\n", libros[i].estado);
            } else {
                printf("  [--] Operacion cancelada.\n");
            }
            return;
        }
    }

    printf("\n  [!] No se encontro ningun libro con ID %d.\n", id);
}

void eliminar_libro(Libro libros[], int *cantidad) {
    if (*cantidad == 0) {
        printf("\n  No hay libros para eliminar.\n");
        return;
    }

    printf("\n  -- Eliminar libro --------------------------------\n");
    int id = leer_entero("  Ingrese el ID del libro a eliminar: ", 1, 99999);

    for (int i = 0; i < *cantidad; i++) {
        if (libros[i].id == id) {
            printf("  Libro a eliminar: \"%s\" (ID %d)\n", libros[i].titulo, libros[i].id);

            if (!confirmar("  Esta seguro que desea eliminar este libro?")) {
                printf("  [--] Eliminacion cancelada.\n");
                return;
            }

            for (int j = i; j < *cantidad - 1; j++) {
                libros[j] = libros[j + 1];
            }

            (*cantidad)--;
            printf("  [OK] Libro eliminado. Quedan %d libro(s).\n", *cantidad);
            return;
        }
    }

    printf("\n  [!] No se encontro ningun libro con ID %d.\n", id);
}
