#include "libreria.h"

#include <ctype.h>
#include <float.h>
#include <limits.h>
#include <stdio.h>

#define ERROR_DATOS_INVALIDOS -8
#define ERROR_DESBORDAMIENTO -9

static int cantidadCatalogoValida(int cantidadLibros)
{
    return cantidadLibros >= 0 && cantidadLibros <= MAX_LIBROS;
}

static int textoCabeYNoEstaVacio(const char texto[], int capacidad)
{
    int indice = 0;
    int tieneContenido = 0;

    if (texto == NULL || capacidad <= 1) {
        return 0;
    }

    while (texto[indice] != '\0') {
        if (indice >= capacidad - 1) {
            return 0;
        }
        if (!isspace((unsigned char)texto[indice])) {
            tieneContenido = 1;
        }
        indice++;
    }

    return tieneContenido;
}

static void copiarTexto(char destino[], const char origen[])
{
    int indice = 0;

    while (origen[indice] != '\0') {
        destino[indice] = origen[indice];
        indice++;
    }
    destino[indice] = '\0';
}

void inicializarLibros(Libro libros[], int *cantidadLibros)
{
    if (libros == NULL || cantidadLibros == NULL) {
        return;
    }

    *cantidadLibros = 0;
    registrarLibro(libros, cantidadLibros, 1001, "Cien años de soledad",
                   "García Márquez", 18.50f, 6);
    registrarLibro(libros, cantidadLibros, 1002, "Huasipungo",
                   "Jorge Icaza", 12.00f, 2);
    registrarLibro(libros, cantidadLibros, 1003, "El principito",
                   "Saint-Exupéry", 9.75f, 10);
    registrarLibro(libros, cantidadLibros, 1004, "Rayuela",
                   "Cortázar", 21.00f, 4);
    registrarLibro(libros, cantidadLibros, 1005, "Pedro Páramo",
                   "Rulfo", 11.25f, 1);
}

void inicializarResumen(ResumenTurno *resumen)
{
    if (resumen == NULL) {
        return;
    }

    resumen->totalRecaudado = 0.0f;
    resumen->ventasRealizadas = 0;
    resumen->ejemplaresVendidos = 0;
}

int buscarLibroPorCodigo(const Libro libros[], int cantidadLibros, int codigo)
{
    int indice;

    if (codigo < CODIGO_MINIMO || codigo > CODIGO_MAXIMO) {
        return ERROR_CODIGO_INVALIDO;
    }
    if (libros == NULL || !cantidadCatalogoValida(cantidadLibros)) {
        return ERROR_DATOS_INVALIDOS;
    }

    for (indice = 0; indice < cantidadLibros; indice++) {
        if (libros[indice].codigo == codigo) {
            return indice;
        }
    }

    return ERROR_LIBRO_NO_ENCONTRADO;
}

int registrarLibro(Libro libros[], int *cantidadLibros, int codigo,
                   const char titulo[], const char autor[], float precio,
                   int cantidadInicial)
{
    Libro nuevoLibro;
    int resultado;

    if (libros == NULL || cantidadLibros == NULL ||
        !cantidadCatalogoValida(*cantidadLibros)) {
        return ERROR_DATOS_INVALIDOS;
    }
    if (codigo < CODIGO_MINIMO || codigo > CODIGO_MAXIMO) {
        return ERROR_CODIGO_INVALIDO;
    }
    if (!(precio > 0.0f) || precio > FLT_MAX) {
        return ERROR_PRECIO_INVALIDO;
    }
    if (cantidadInicial <= 0) {
        return ERROR_CANTIDAD_INVALIDA;
    }
    if (!textoCabeYNoEstaVacio(titulo, TAM_TITULO) ||
        !textoCabeYNoEstaVacio(autor, TAM_AUTOR)) {
        return ERROR_DATOS_INVALIDOS;
    }
    if (*cantidadLibros >= MAX_LIBROS) {
        return ERROR_CATALOGO_LLENO;
    }

    resultado = buscarLibroPorCodigo(libros, *cantidadLibros, codigo);
    if (resultado >= 0) {
        return ERROR_CODIGO_DUPLICADO;
    }

    nuevoLibro.codigo = codigo;
    copiarTexto(nuevoLibro.titulo, titulo);
    copiarTexto(nuevoLibro.autor, autor);
    nuevoLibro.precio = precio;
    nuevoLibro.cantidad = cantidadInicial;
    nuevoLibro.ejemplaresVendidos = 0;

    libros[*cantidadLibros] = nuevoLibro;
    (*cantidadLibros)++;
    return RESULTADO_OK;
}

int ingresarEjemplares(Libro libros[], int cantidadLibros, int codigo,
                       int cantidad)
{
    int indice;

    if (libros == NULL || !cantidadCatalogoValida(cantidadLibros)) {
        return ERROR_DATOS_INVALIDOS;
    }
    if (cantidad <= 0) {
        return ERROR_CANTIDAD_INVALIDA;
    }

    indice = buscarLibroPorCodigo(libros, cantidadLibros, codigo);
    if (indice < 0) {
        return indice;
    }
    if (libros[indice].cantidad < 0 ||
        cantidad > INT_MAX - libros[indice].cantidad) {
        return ERROR_DESBORDAMIENTO;
    }

    libros[indice].cantidad += cantidad;
    return RESULTADO_OK;
}

int registrarVenta(Libro libros[], int cantidadLibros, int codigo, int cantidad,
                   ResumenTurno *resumen, float *subtotal, float *descuento,
                   float *total)
{
    int indice;
    int nuevosEjemplaresVendidos;
    int nuevasVentasRealizadas;
    int nuevosEjemplaresTotales;
    double subtotalCalculado;
    double descuentoCalculado;
    double totalCalculado;
    double recaudacionCalculada;

    if (libros == NULL || resumen == NULL || subtotal == NULL ||
        descuento == NULL || total == NULL ||
        !cantidadCatalogoValida(cantidadLibros)) {
        return ERROR_DATOS_INVALIDOS;
    }
    if (cantidad <= 0) {
        return ERROR_CANTIDAD_INVALIDA;
    }

    indice = buscarLibroPorCodigo(libros, cantidadLibros, codigo);
    if (indice < 0) {
        return indice;
    }
    if (libros[indice].cantidad < 0 ||
        !(libros[indice].precio > 0.0f) ||
        libros[indice].ejemplaresVendidos < 0 ||
        resumen->ventasRealizadas < 0 ||
        resumen->ejemplaresVendidos < 0 ||
        !(resumen->totalRecaudado >= 0.0f)) {
        return ERROR_DATOS_INVALIDOS;
    }
    if (cantidad > libros[indice].cantidad) {
        return ERROR_INVENTARIO_INSUFICIENTE;
    }
    if (cantidad > INT_MAX - libros[indice].ejemplaresVendidos ||
        resumen->ventasRealizadas == INT_MAX ||
        cantidad > INT_MAX - resumen->ejemplaresVendidos) {
        return ERROR_DESBORDAMIENTO;
    }

    subtotalCalculado = (double)libros[indice].precio * cantidad;
    descuentoCalculado = 0.0;
    if (cantidad >= CANTIDAD_MINIMA_DESCUENTO) {
        descuentoCalculado =
            subtotalCalculado * (double)PORCENTAJE_DESCUENTO;
    }
    totalCalculado = subtotalCalculado - descuentoCalculado;
    recaudacionCalculada = (double)resumen->totalRecaudado + totalCalculado;

    if (subtotalCalculado > FLT_MAX || descuentoCalculado > FLT_MAX ||
        totalCalculado > FLT_MAX || recaudacionCalculada > FLT_MAX) {
        return ERROR_DESBORDAMIENTO;
    }

    nuevosEjemplaresVendidos =
        libros[indice].ejemplaresVendidos + cantidad;
    nuevasVentasRealizadas = resumen->ventasRealizadas + 1;
    nuevosEjemplaresTotales = resumen->ejemplaresVendidos + cantidad;

    libros[indice].cantidad -= cantidad;
    libros[indice].ejemplaresVendidos = nuevosEjemplaresVendidos;
    resumen->totalRecaudado = (float)recaudacionCalculada;
    resumen->ventasRealizadas = nuevasVentasRealizadas;
    resumen->ejemplaresVendidos = nuevosEjemplaresTotales;
    *subtotal = (float)subtotalCalculado;
    *descuento = (float)descuentoCalculado;
    *total = (float)totalCalculado;

    return RESULTADO_OK;
}

void mostrarLibro(const Libro *libro)
{
    if (libro == NULL) {
        return;
    }

    printf("Código: %d\n", libro->codigo);
    printf("Título: %s\n", libro->titulo);
    printf("Autor: %s\n", libro->autor);
    printf("Precio: $%.2f\n", libro->precio);
    printf("Cantidad disponible: %d\n", libro->cantidad);
}

void listarLibros(const Libro libros[], int cantidadLibros)
{
    int indice;

    if (libros == NULL || !cantidadCatalogoValida(cantidadLibros)) {
        printf("No se puede mostrar el catálogo.\n");
        return;
    }
    if (cantidadLibros == 0) {
        printf("No hay libros registrados.\n");
        return;
    }

    for (indice = 0; indice < cantidadLibros; indice++) {
        mostrarLibro(&libros[indice]);
        printf("--------------------\n");
    }
}

void listarLibrosParaReposicion(const Libro libros[], int cantidadLibros)
{
    int indice;
    int hayLibrosParaReponer = 0;

    if (libros == NULL || !cantidadCatalogoValida(cantidadLibros)) {
        printf("No se puede mostrar la lista de reposición.\n");
        return;
    }

    for (indice = 0; indice < cantidadLibros; indice++) {
        if (libros[indice].cantidad <= LIMITE_REPOSICION) {
            mostrarLibro(&libros[indice]);
            printf("--------------------\n");
            hayLibrosParaReponer = 1;
        }
    }

    if (!hayLibrosParaReponer) {
        printf("No hay libros que requieran reposición.\n");
    }
}

int obtenerIndiceLibroMasVendido(const Libro libros[], int cantidadLibros)
{
    int indice;
    int indiceMasVendido = ERROR_LIBRO_NO_ENCONTRADO;

    if (libros == NULL || !cantidadCatalogoValida(cantidadLibros)) {
        return ERROR_DATOS_INVALIDOS;
    }

    for (indice = 0; indice < cantidadLibros; indice++) {
        if (libros[indice].ejemplaresVendidos < 0) {
            return ERROR_DATOS_INVALIDOS;
        }
        if (libros[indice].ejemplaresVendidos > 0 &&
            (indiceMasVendido == ERROR_LIBRO_NO_ENCONTRADO ||
             libros[indice].ejemplaresVendidos >
                 libros[indiceMasVendido].ejemplaresVendidos)) {
            indiceMasVendido = indice;
        }
    }

    return indiceMasVendido;
}

void mostrarCierreTurno(const Libro libros[], int cantidadLibros,
                        const ResumenTurno *resumen)
{
    int indiceMasVendido;

    if (libros == NULL || resumen == NULL ||
        !cantidadCatalogoValida(cantidadLibros)) {
        printf("No se puede mostrar el cierre del turno.\n");
        return;
    }

    printf("Total recaudado: $%.2f\n", resumen->totalRecaudado);
    printf("Ventas realizadas: %d\n", resumen->ventasRealizadas);
    printf("Ejemplares vendidos: %d\n", resumen->ejemplaresVendidos);

    indiceMasVendido =
        obtenerIndiceLibroMasVendido(libros, cantidadLibros);
    if (indiceMasVendido >= 0) {
        printf("Libro más vendido:\n");
        mostrarLibro(&libros[indiceMasVendido]);
        printf("Ejemplares vendidos de este libro: %d\n",
               libros[indiceMasVendido].ejemplaresVendidos);
    } else {
        printf("No se registraron ventas de libros.\n");
    }

    printf("Libros que requieren reposición:\n");
    listarLibrosParaReposicion(libros, cantidadLibros);
}
