#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <limits.h>
#include <float.h>
#include <ctype.h>

#include "libreria.h"

#define TAM_ENTRADA 128

static int leerLinea(const char *mensaje, char texto[], int capacidad)
{
    int indice = 0;
    int caracter;

    printf("%s", mensaje);
    if (fgets(texto, capacidad, stdin) == NULL) {
        return 0;
    }

    while (texto[indice] != '\0' && texto[indice] != '\n') {
        indice++;
    }

    if (texto[indice] == '\n') {
        texto[indice] = '\0';
    } else {
        caracter = getchar();
        if (caracter != '\n' && caracter != EOF) {
            while (caracter != '\n' && caracter != EOF) {
                caracter = getchar();
            }
            printf("La entrada es demasiado larga. Intente nuevamente.\n");
            return -1;
        }
    }

    indice = 0;
    while (texto[indice] != '\0') {
        indice++;
    }
    if (indice > 0 && texto[indice - 1] == '\r') {
        texto[indice - 1] = '\0';
    }

    return 1;
}

static void quitarEspaciosExteriores(char texto[])
{
    int inicio = 0;
    int fin = 0;
    int destino;

    while (texto[fin] != '\0') {
        fin++;
    }

    while (inicio < fin && isspace((unsigned char)texto[inicio])) {
        inicio++;
    }
    while (fin > inicio && isspace((unsigned char)texto[fin - 1])) {
        fin--;
    }

    for (destino = 0; inicio < fin; inicio++, destino++) {
        texto[destino] = texto[inicio];
    }
    texto[destino] = '\0';
}

static int soloQuedanEspacios(const char texto[])
{
    int indice = 0;

    while (texto[indice] != '\0') {
        if (!isspace((unsigned char)texto[indice])) {
            return 0;
        }
        indice++;
    }
    return 1;
}

static int leerEntero(const char *mensaje, int *valor)
{
    char texto[TAM_ENTRADA];
    char *fin;
    long valorLeido;
    int estado;

    estado = leerLinea(mensaje, texto, TAM_ENTRADA);
    if (estado == 0) {
        return estado;
    }
    if (estado < 0) {
        return -1;
    }

    errno = 0;
    valorLeido = strtol(texto, &fin, 10);
    if (texto == fin || errno == ERANGE || !soloQuedanEspacios(fin) ||
        valorLeido < INT_MIN || valorLeido > INT_MAX) {
        return -1;
    }

    *valor = (int)valorLeido;
    return 1;
}

static int solicitarEntero(const char *mensaje, int *valor)
{
    int estado;

    do {
        estado = leerEntero(mensaje, valor);
        if (estado < 0) {
            printf("Ingrese un número entero válido.\n");
        }
    } while (estado < 0);

    return estado;
}

static int solicitarPrecio(float *precio)
{
    char texto[TAM_ENTRADA];
    char *fin;
    float valorLeido;
    int estado;

    do {
        estado = leerLinea("Precio en dólares (use punto decimal): ",
                           texto, TAM_ENTRADA);
        if (estado == 0) {
            return 0;
        }
        if (estado < 0) {
            continue;
        }

        errno = 0;
        valorLeido = strtof(texto, &fin);
        if (texto == fin || errno == ERANGE || !soloQuedanEspacios(fin) ||
            !(valorLeido >= -FLT_MAX && valorLeido <= FLT_MAX)) {
            printf("Ingrese un precio numérico válido.\n");
            estado = -1;
        } else {
            *precio = valorLeido;
            return 1;
        }
    } while (estado < 0);

    return 0;
}

static int solicitarTexto(const char *mensaje, char texto[], int capacidad)
{
    int estado;

    while (1) {
        estado = leerLinea(mensaje, texto, capacidad);
        if (estado == 0) {
            return 0;
        }
        if (estado < 0) {
            continue;
        }

        quitarEspaciosExteriores(texto);
        if (texto[0] != '\0') {
            return 1;
        }
        printf("El texto no puede estar vacío.\n");
    }
}

static void mostrarError(int resultado)
{
    switch (resultado) {
    case ERROR_CODIGO_INVALIDO:
        printf("El código debe ser un número de cuatro cifras desde %d.\n",
               CODIGO_MINIMO);
        break;
    case ERROR_CODIGO_DUPLICADO:
        printf("Ya existe un libro con ese código.\n");
        break;
    case ERROR_CATALOGO_LLENO:
        printf("El catálogo ya alcanzó el límite de %d libros.\n", MAX_LIBROS);
        break;
    case ERROR_LIBRO_NO_ENCONTRADO:
        printf("No existe un libro con ese código.\n");
        break;
    case ERROR_CANTIDAD_INVALIDA:
        printf("La cantidad debe ser mayor que cero.\n");
        break;
    case ERROR_PRECIO_INVALIDO:
        printf("El precio debe ser mayor que cero.\n");
        break;
    case ERROR_INVENTARIO_INSUFICIENTE:
        printf("No hay suficientes ejemplares disponibles; no se registró la venta.\n");
        break;
    default:
        printf("No se pudo completar la operación. Verifique los datos.\n");
        break;
    }
}

static int registrarLibroDesdeMenu(Libro libros[], int *cantidadLibros)
{
    int codigo;
    int cantidad;
    int estado;
    float precio;
    char titulo[TAM_TITULO];
    char autor[TAM_AUTOR];
    int resultado;

    estado = solicitarEntero("Código (4 cifras): ", &codigo);
    if (estado == 0) return 0;
    estado = solicitarTexto("Título: ", titulo, TAM_TITULO);
    if (estado == 0) return 0;
    estado = solicitarTexto("Autor: ", autor, TAM_AUTOR);
    if (estado == 0) return 0;
    estado = solicitarPrecio(&precio);
    if (estado == 0) return 0;
    estado = solicitarEntero("Cantidad inicial: ", &cantidad);
    if (estado == 0) return 0;

    resultado = registrarLibro(libros, cantidadLibros, codigo, titulo, autor,
                               precio, cantidad);
    if (resultado == RESULTADO_OK) {
        printf("Libro registrado correctamente.\n");
    } else {
        mostrarError(resultado);
    }
    return 1;
}

static int ingresarMercaderiaDesdeMenu(Libro libros[], int cantidadLibros)
{
    int codigo;
    int cantidad;
    int estado;
    int resultado;

    estado = solicitarEntero("Código del libro: ", &codigo);
    if (estado == 0) return 0;
    estado = solicitarEntero("Cantidad recibida: ", &cantidad);
    if (estado == 0) return 0;

    resultado = ingresarEjemplares(libros, cantidadLibros, codigo, cantidad);
    if (resultado == RESULTADO_OK) {
        printf("Inventario actualizado correctamente.\n");
    } else {
        mostrarError(resultado);
    }
    return 1;
}

static int consultarLibroDesdeMenu(const Libro libros[], int cantidadLibros)
{
    int codigo;
    int estado;
    int resultado;

    estado = solicitarEntero("Código del libro: ", &codigo);
    if (estado == 0) return 0;

    resultado = buscarLibroPorCodigo(libros, cantidadLibros, codigo);
    if (resultado >= 0) {
        mostrarLibro(&libros[resultado]);
    } else {
        mostrarError(resultado);
    }
    return 1;
}

static int registrarVentaDesdeMenu(Libro libros[], int cantidadLibros,
                                   ResumenTurno *resumen)
{
    int codigo;
    int cantidad;
    int estado;
    int resultado;
    float subtotal;
    float descuento;
    float total;

    estado = solicitarEntero("Código del libro: ", &codigo);
    if (estado == 0) return 0;
    estado = solicitarEntero("Cantidad que desea comprar: ", &cantidad);
    if (estado == 0) return 0;

    resultado = registrarVenta(libros, cantidadLibros, codigo, cantidad,
                               resumen, &subtotal, &descuento, &total);
    if (resultado == RESULTADO_OK) {
        printf("Valor sin descuento: $%.2f\n", subtotal);
        printf("Descuento: $%.2f\n", descuento);
        printf("Total a cobrar: $%.2f\n", total);
        printf("Venta registrada y existencias actualizadas.\n");
    } else {
        mostrarError(resultado);
    }
    return 1;
}

static void mostrarMenu(void)
{
    printf("\n=== Librería El Tintero ===\n");
    printf("1. Registrar libro nuevo\n");
    printf("2. Ingresar ejemplares recibidos\n");
    printf("3. Consultar libro por código\n");
    printf("4. Listar todos los libros\n");
    printf("5. Registrar venta\n");
    printf("6. Ver lista de reposición\n");
    printf("7. Mostrar cierre del turno\n");
    printf("8. Salir\n");
}

int main(void)
{
    Libro libros[MAX_LIBROS];
    ResumenTurno resumen;
    int cantidadLibros;
    int opcion;
    int estado;
    int salir = 0;

    inicializarLibros(libros, &cantidadLibros);
    inicializarResumen(&resumen);

    while (!salir) {
        mostrarMenu();
        estado = leerEntero("Seleccione una opción: ", &opcion);
        if (estado == 0) {
            printf("\nFin de la entrada. El programa termina sin guardar datos.\n");
            break;
        }
        if (estado < 0) {
            printf("Opción incorrecta. Seleccione una de las opciones del menú.\n");
            continue;
        }

        switch (opcion) {
        case 1:
            if (!registrarLibroDesdeMenu(libros, &cantidadLibros)) salir = 1;
            break;
        case 2:
            if (!ingresarMercaderiaDesdeMenu(libros, cantidadLibros)) salir = 1;
            break;
        case 3:
            if (!consultarLibroDesdeMenu(libros, cantidadLibros)) salir = 1;
            break;
        case 4:
            listarLibros(libros, cantidadLibros);
            break;
        case 5:
            if (!registrarVentaDesdeMenu(libros, cantidadLibros, &resumen)) {
                salir = 1;
            }
            break;
        case 6:
            listarLibrosParaReposicion(libros, cantidadLibros);
            break;
        case 7:
            mostrarCierreTurno(libros, cantidadLibros, &resumen);
            break;
        case 8:
            salir = 1;
            printf("Hasta luego.\n");
            break;
        default:
            printf("Opción incorrecta. Seleccione una de las opciones del menú.\n");
            break;
        }
    }

    return 0;
}
