#ifndef LIBRERIA_H
#define LIBRERIA_H

#define MAX_LIBROS 50
#define TAM_TITULO 100
#define TAM_AUTOR 100
#define CANTIDAD_LIBROS_INICIALES 5

#define CODIGO_MINIMO 1000
#define CODIGO_MAXIMO 9999
#define CANTIDAD_MINIMA_DESCUENTO 3
#define PORCENTAJE_DESCUENTO 0.10f
#define LIMITE_REPOSICION 2

#define RESULTADO_OK 1
#define ERROR_CODIGO_INVALIDO -1
#define ERROR_CODIGO_DUPLICADO -2
#define ERROR_CATALOGO_LLENO -3
#define ERROR_LIBRO_NO_ENCONTRADO -4
#define ERROR_CANTIDAD_INVALIDA -5
#define ERROR_PRECIO_INVALIDO -6
#define ERROR_INVENTARIO_INSUFICIENTE -7

typedef struct {
    int codigo;
    char titulo[TAM_TITULO];
    char autor[TAM_AUTOR];
    float precio;
    int cantidad;
    int ejemplaresVendidos;
} Libro;

typedef struct {
    float totalRecaudado;
    int ventasRealizadas;
    int ejemplaresVendidos;
} ResumenTurno;

void inicializarLibros(Libro libros[], int *cantidadLibros);
void inicializarResumen(ResumenTurno *resumen);
int buscarLibroPorCodigo(const Libro libros[], int cantidadLibros, int codigo);
int registrarLibro(Libro libros[], int *cantidadLibros, int codigo,
                   const char titulo[], const char autor[], float precio,
                   int cantidadInicial);
int ingresarEjemplares(Libro libros[], int cantidadLibros, int codigo,
                       int cantidad);
int registrarVenta(Libro libros[], int cantidadLibros, int codigo, int cantidad,
                   ResumenTurno *resumen, float *subtotal, float *descuento,
                   float *total);
void mostrarLibro(const Libro *libro);
void listarLibros(const Libro libros[], int cantidadLibros);
void listarLibrosParaReposicion(const Libro libros[], int cantidadLibros);
int obtenerIndiceLibroMasVendido(const Libro libros[], int cantidadLibros);
void mostrarCierreTurno(const Libro libros[], int cantidadLibros,
                        const ResumenTurno *resumen);

#endif
