/* ============================================================
 * main.c - Sistema de Gestion de Biblioteca
 * ISWZ1102 - Programacion 1
 * Taller: Estructuras en C
 * ============================================================ */

#include "biblioteca.h"
#include "validaciones.h"

#include <stdio.h>
#include <stdlib.h>

static void mostrar_banner(void) {
    printf("\n");
    printf("  +--------------------------------------------------+\n");
    printf("  |       SISTEMA DE GESTION DE BIBLIOTECA           |\n");
    printf("  |            ISWZ1102 - Programacion 1             |\n");
    printf("  +--------------------------------------------------+\n");
    printf("\n");
}

static void mostrar_menu(int cantidad) {
    printf("\n");
    printf("  +--------------------------------------------------+\n");
    printf("  |  Libros registrados: %-3d / %-3d                   |\n", cantidad, MAX_LIBROS);
    printf("  +--------------------------------------------------+\n");
    printf("  |  1. Registrar libro                              |\n");
    printf("  |  2. Mostrar todos los libros                     |\n");
    printf("  |  3. Buscar libro                                 |\n");
    printf("  |  4. Actualizar estado de libro                   |\n");
    printf("  |  5. Eliminar libro                               |\n");
    printf("  |  0. Salir                                        |\n");
    printf("  +--------------------------------------------------+\n");
}

int main(void) {
    Libro libros[MAX_LIBROS];
    int cantidad = 0;
    int opcion;

    mostrar_banner();

    do {
        mostrar_menu(cantidad);
        opcion = leer_entero("  Seleccione una opcion: ", 0, 5);

        switch (opcion) {
            case 1:
                registrar_libro(libros, &cantidad);
                break;

            case 2:
                mostrar_libros(libros, cantidad);
                break;

            case 3:
                buscar_libro(libros, cantidad);
                break;

            case 4:
                actualizar_estado(libros, cantidad);
                break;

            case 5:
                eliminar_libro(libros, &cantidad);
                break;

            case 0:
                if (confirmar("\n  Desea salir del programa?")) {
                    printf("\n  Hasta luego.\n\n");
                } else {
                    opcion = 1;
                }
                break;

            default:
                break;
        }
    } while (opcion != 0);

    return EXIT_SUCCESS;
}
