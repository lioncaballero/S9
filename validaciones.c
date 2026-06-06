/* ============================================================
 * validaciones.c - Biblioteca ISWZ1102
 * Entrada segura y validaciones robustas
 * ============================================================ */

#include "validaciones.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <errno.h>
#include <limits.h>

void limpiar_buffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
        /* descartar caracteres restantes */
    }
}

static int solo_espacios(const char *s) {
    while (*s) {
        if (!isspace((unsigned char)*s)) {
            return 0;
        }
        s++;
    }
    return 1;
}

int leer_entero(const char *prompt, int min, int max) {
    char buffer[256];
    long valor;
    char *fin;

    while (1) {
        printf("%s", prompt);
        fflush(stdout);

        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            clearerr(stdin);
            printf("  [!] Error de lectura. Intente de nuevo.\n");
            continue;
        }

        if (strchr(buffer, '\n') == NULL) {
            limpiar_buffer();
            printf("  [!] Entrada demasiado larga. Ingrese un numero entre %d y %d.\n", min, max);
            continue;
        }

        buffer[strcspn(buffer, "\n")] = '\0';

        if (strlen(buffer) == 0 || solo_espacios(buffer)) {
            printf("  [!] No ingreso nada. Se espera un numero entre %d y %d.\n", min, max);
            continue;
        }

        errno = 0;
        valor = strtol(buffer, &fin, 10);

        while (*fin != '\0' && isspace((unsigned char)*fin)) {
            fin++;
        }

        if (*fin != '\0') {
            printf("  [!] Entrada invalida \"%s\". Solo se aceptan numeros enteros.\n", buffer);
            continue;
        }

        if (errno == ERANGE || valor > INT_MAX || valor < INT_MIN) {
            printf("  [!] Numero demasiado grande. Ingrese un valor entre %d y %d.\n", min, max);
            continue;
        }

        if ((int)valor < min || (int)valor > max) {
            printf("  [!] Valor fuera de rango. Debe estar entre %d y %d.\n", min, max);
            continue;
        }

        return (int)valor;
    }
}

int leer_entero_positivo(const char *prompt) {
    return leer_entero(prompt, 1, INT_MAX);
}

void leer_cadena(const char *prompt, char *destino, int max_len) {
    char buffer[512];

    while (1) {
        printf("%s", prompt);
        fflush(stdout);

        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            clearerr(stdin);
            printf("  [!] Error de lectura. Intente de nuevo.\n");
            continue;
        }

        if (strchr(buffer, '\n') == NULL) {
            limpiar_buffer();
            printf("  [!] Texto demasiado largo. Maximo %d caracteres.\n", max_len - 1);
            continue;
        }

        buffer[strcspn(buffer, "\n")] = '\0';

        if (strlen(buffer) == 0 || solo_espacios(buffer)) {
            printf("  [!] El campo no puede estar vacio. Intente de nuevo.\n");
            continue;
        }

        if ((int)strlen(buffer) >= max_len) {
            printf("  [!] Texto demasiado largo. Maximo %d caracteres.\n", max_len - 1);
            continue;
        }

        strncpy(destino, buffer, (size_t)max_len - 1U);
        destino[max_len - 1] = '\0';
        return;
    }
}

int leer_anio(const char *prompt) {
    time_t t = time(NULL);
    struct tm *tm_actual = localtime(&t);
    int anio_actual = (tm_actual != NULL) ? (tm_actual->tm_year + 1900) : 2026;

    return leer_entero(prompt, 1000, anio_actual);
}

int confirmar(const char *prompt) {
    char buffer[64];

    while (1) {
        printf("%s [S/N]: ", prompt);
        fflush(stdout);

        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            clearerr(stdin);
            printf("  [!] Error de lectura. Intente de nuevo.\n");
            continue;
        }

        if (strchr(buffer, '\n') == NULL) {
            limpiar_buffer();
        }

        char *p = buffer;
        while (*p && isspace((unsigned char)*p)) {
            p++;
        }

        if (toupper((unsigned char)*p) == 'S') {
            return 1;
        }
        if (toupper((unsigned char)*p) == 'N') {
            return 0;
        }

        printf("  [!] Responda S o N.\n");
    }
}
