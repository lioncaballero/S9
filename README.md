# Sistema de Gestión de Biblioteca

Proyecto desarrollado en lenguaje C para la asignatura **ISWZ1102 – Programación I**.

El sistema permite gestionar una biblioteca básica desde consola, aplicando estructuras, arreglos, funciones, punteros, archivos de cabecera y validaciones de entrada.

---

## Descripción del proyecto

Este programa permite administrar un conjunto limitado de libros dentro de una biblioteca. Cada libro posee los siguientes datos:

* ID
* Título
* Autor
* Año de publicación
* Estado

El estado del libro puede ser:

* `Disponible`
* `Prestado`

El programa permite registrar libros, mostrarlos en una tabla, buscarlos, actualizar su estado y eliminarlos del sistema.

---

## Funcionalidades principales

El sistema incluye las siguientes opciones:

1. Registrar libro
2. Mostrar todos los libros
3. Buscar libro
4. Actualizar estado de libro
5. Eliminar libro
6. Salir

---

## Estructura del proyecto

El proyecto está dividido en varios archivos para aplicar programación modular:

```text
.
├── main.c
├── biblioteca.c
├── biblioteca.h
├── validaciones.c
└── validaciones.h
```

### Descripción de archivos

| Archivo          | Descripción                                                                               |
| ---------------- | ----------------------------------------------------------------------------------------- |
| `main.c`         | Contiene la función principal, muestra el menú y controla el flujo del programa.          |
| `biblioteca.c`   | Contiene las funciones para registrar, mostrar, buscar, actualizar y eliminar libros.     |
| `biblioteca.h`   | Define la estructura `Libro`, las constantes y los prototipos de funciones de biblioteca. |
| `validaciones.c` | Contiene funciones para leer y validar datos ingresados por el usuario.                   |
| `validaciones.h` | Declara los prototipos de las funciones de validación.                                    |

---

## Estructura utilizada

El programa utiliza una estructura llamada `Libro`:

```c
typedef struct {
    int  id;
    char titulo[MAX_TITULO];
    char autor[MAX_AUTOR];
    int  anio;
    char estado[12];
} Libro;
```

Esta estructura permite agrupar toda la información de un libro en una sola variable.

---

## Requisitos

Para compilar y ejecutar el programa se necesita:

* Compilador GCC
* Sistema operativo Windows, Linux o macOS
* Terminal o consola
* Visual Studio Code, Code::Blocks u otro editor compatible con C

---

## Compilación

Para compilar el proyecto, todos los archivos deben estar en la misma carpeta.

Usar el siguiente comando:

```bash
gcc -Wall -Wextra -Wpedantic -std=c99 -o biblioteca main.c validaciones.c biblioteca.c
```

---

## Ejecución

Después de compilar, ejecutar el programa con:

### En Linux o macOS

```bash
./biblioteca
```

### En Windows

```bash
biblioteca.exe
```

---

## Nota importante sobre nombres de archivos

Los archivos deben llamarse exactamente:

```text
main.c
biblioteca.c
biblioteca.h
validaciones.c
validaciones.h
```

Si los archivos fueron descargados con nombres como:

```text
biblioteca(1).c
biblioteca(1).h
main(16).c
validaciones(4).c
validaciones(4).h
```

deben renombrarse antes de compilar.

Esto es necesario porque el código usa:

```c
#include "biblioteca.h"
#include "validaciones.h"
```

Si los nombres no coinciden, el compilador no podrá encontrar los archivos de cabecera.

---

## Uso del programa

Al ejecutar el sistema, se muestra el menú principal:

```text
+--------------------------------------------------+
|       SISTEMA DE GESTION DE BIBLIOTECA           |
|            ISWZ1102 - Programacion 1             |
+--------------------------------------------------+
```

Luego aparecen las opciones:

```text
1. Registrar libro
2. Mostrar todos los libros
3. Buscar libro
4. Actualizar estado de libro
5. Eliminar libro
0. Salir
```

El usuario debe ingresar el número de la opción que desea ejecutar.

---

## Validaciones implementadas

El programa valida diferentes tipos de entrada para evitar errores durante la ejecución:

* No permite ingresar letras cuando se espera un número.
* No permite ingresar campos vacíos.
* No permite ingresar textos demasiado largos.
* No permite registrar años futuros.
* No permite registrar IDs repetidos.
* No permite seleccionar opciones fuera del menú.
* Solicita confirmación antes de cambiar el estado de un libro.
* Solicita confirmación antes de eliminar un libro.

---

## Límite de libros

El sistema permite registrar un máximo de 10 libros.

Esta cantidad está definida en `biblioteca.h` mediante la constante:

```c
#define MAX_LIBROS 10
```

---

## Ejemplo de uso

### Registro de libro

```text
ID del libro: 101
Titulo: C Programming Language
Autor: Kernighan y Ritchie
Anio de publicacion: 1978
```

Salida esperada:

```text
[OK] Libro "C Programming Language" registrado exitosamente.
```

---

### Mostrar libros

```text
+-------+----------------------------------+----------------------+------+------------+
| ID    | Titulo                           | Autor                | Anio | Estado     |
+-------+----------------------------------+----------------------+------+------------+
| 101   | C Programming Language           | Kernighan y Ritchie  | 1978 | Disponible |
+-------+----------------------------------+----------------------+------+------------+
```

---

### Actualizar estado

Si el libro está disponible, el sistema propone cambiarlo a prestado.

```text
Estado actual : Disponible
Nuevo estado  : Prestado
Confirma el cambio? [S/N]:
```

---

### Eliminar libro

El sistema solicita el ID del libro y pide confirmación antes de eliminarlo.

```text
Ingrese el ID del libro a eliminar: 101
Esta seguro que desea eliminar este libro? [S/N]:
```

---

## Conceptos aplicados

En este proyecto se aplican los siguientes conceptos de Programación I:

* Variables
* Constantes
* Estructuras `struct`
* Arreglos
* Funciones
* Punteros
* Paso de parámetros por valor y por referencia
* Ciclos `for`, `while` y `do while`
* Condicionales `if`, `else`
* Estructura `switch case`
* Cadenas de caracteres
* Archivos `.c` y `.h`
* Programación modular
* Validación de entradas

---

## Limitaciones del programa

El sistema tiene las siguientes limitaciones:

* La información no se guarda permanentemente.
* Al cerrar el programa, los libros registrados se pierden.
* Solo permite manejar hasta 10 libros.
* No usa archivos externos ni base de datos.
* Funciona únicamente desde consola.
* Solo permite actualizar el estado del libro, no editar título, autor o año.

---

## Posibles mejoras futuras

Para mejorar el sistema se podrían implementar las siguientes funciones:

* Guardar los libros en un archivo `.txt` o `.csv`.
* Cargar automáticamente los libros al iniciar el programa.
* Editar todos los datos de un libro.
* Buscar libros por autor.
* Ordenar libros por título, año o estado.
* Registrar usuarios que toman libros prestados.
* Agregar fecha de préstamo y fecha de devolución.
* Generar reportes de libros disponibles y prestados.

---

## Integrantes

* Lion Caballero
* Diego Colimba
* Julian Piedra

---

## Asignatura

**ISWZ1102 – Programación I**

Tema: **Estructuras en C**

---

## Estado del proyecto

Proyecto funcional para consola.

El sistema compila correctamente si los archivos están en la misma carpeta y tienen los nombres correctos.
