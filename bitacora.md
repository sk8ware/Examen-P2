# Bitácora de GitHub Copilot

Registrar de 3 a 5 prompts realmente utilizados y las correcciones realizadas por el equipo.

## Registro 1
- Prompt utilizado:
Extracción de requerimientos

Analiza detenidamente la entrevista de Don Ramiro Salazar, dueño de la Librería El Tintero, proporcionada en el documento de evaluación.

Ayúdame a identificar los requerimientos funcionales, las reglas de negocio, las validaciones y las funcionalidades que quedan fuera del alcance de esta primera versión.

Organiza los requerimientos con identificadores RF01, RF02, RF03 y así sucesivamente, utilizando descripciones claras y sencillas.

Presta especial atención a las condiciones que el cliente corrige durante la entrevista.

Trabaja únicamente sobre requisitos.md. Todavía no generes código. Indica si existe alguna ambigüedad que debamos resolver como equipo.

- Respuesta obtenida:
Se completó requisitos.md con los requerimientos funcionales, reglas de negocio, validaciones, alcance excluido y ambigüedades pendientes.

No se modificaron ni generaron archivos de código.

- Correcciones realizadas:
Se respetó la corrección del cliente: el descuento aplica desde 3 ejemplares del mismo libro, no desde 5. La reposición se marca con 2 ejemplares o menos.

## Registro 2
- Prompt utilizado:
Tomando como referencia los requerimientos definidos en requisitos.md y la entrevista original, ayúdame a desarrollar el archivo libreria.h.
Define las constantes, los prototipos de las funciones y los elementos necesarios para gestionar la información de la librería.
Utiliza exclusivamente los conceptos correspondientes a Programación I: estructuras de control, arreglos, punteros, funciones y archivos de cabecera.
Evita memoria dinámica, librerías externas y técnicas avanzadas que no se hayan indicado en la consigna.
Mantén nombres de variables y funciones en español, claros y fáciles de comprender. Explica brevemente las decisiones tomadas.
Por ahora, modifica únicamente libreria.h.

- Respuesta obtenida:
Actualicé únicamente libreria.h.

Incluye constantes del catálogo, descuento y reposición; las estructuras Libro y ResumenTurno; y prototipos para inicializar, buscar, registrar libros, ingresar ejemplares, vender, listar y cerrar el turno. Las funciones devuelven códigos de estado para que el programa pueda distinguir errores. Cada libro también registra sus ejemplares vendidos para identificar el más vendido del día.

Tomé 1000–9999 como rango de códigos de cuatro cifras. Las capacidades de título y autor se fijaron en 100 caracteres, incluido el terminador nulo; la entrevista no especifica ese límite. El encabezado pasó una comprobación de sintaxis con gcc.

- Correcciones realizadas:
Se fijaron los límites del catálogo y los valores de descuento y reposición según la entrevista.

## Registro 3
- Prompt utilizado:
Utilizando los archivos requisitos.md y libreria.h, ayúdame a implementar las funciones necesarias en libreria.c.
Cada función debe responder a los requerimientos funcionales y las reglas de negocio identificadas en la entrevista original.
Considera las validaciones de entrada, los límites de los arreglos, las operaciones de inventario, las ventas, los descuentos y los reportes solicitados por el cliente.
Comprueba que las operaciones inválidas no modifiquen la información almacenada.
Utiliza código sencillo de Programación I, con nombres de variables en español y sin incorporar funcionalidades fuera del alcance.
Explica la lógica de cada función para que el equipo pueda revisarla y realizar las correcciones necesarias.
Modifica únicamente libreria.c.

- Respuesta obtenida:
Implementé libreria.c únicamente. La lógica queda organizada así:

Inicialización: inicializarLibros carga los cinco libros y sus datos de la entrevista; inicializarResumen deja en cero los acumuladores del turno.
Catálogo: buscarLibroPorCodigo devuelve el índice o un código de error. registrarLibro valida código, duplicados, campos, precio, cantidad y capacidad antes de añadir el libro.
Inventario y ventas: ingresarEjemplares rechaza cantidades inválidas y evita exceder el límite de int. registrarVenta valida existencia y stock, calcula subtotal, descuento y total, y solo entonces actualiza inventario y resumen. Si la operación falla, no modifica esos datos ni los valores de salida.
Consultas y reportes: mostrarLibro y listarLibros presentan el catálogo; listarLibrosParaReposicion incluye existencias de dos o menos; obtenerIndiceLibroMasVendido identifica el mayor número de ejemplares vendidos; mostrarCierreTurno presenta los totales y reportes del cierre.
Las funciones auxiliares comprueban límites de catálogo y textos antes de copiarlos. La compilación con gcc -std=c99 -Wall -Wextra -Werror -pedantic y las pruebas de registro, inventario, ventas, errores sin cambios y límite de 50 libros pasaron.

Decisión provisional: si hay empate en el libro más vendido, se informa el primero según el orden del catálogo. Conviene confirmarlo como equipo.

- Correcciones realizadas:
Se comprobó que una venta inválida no cambie el inventario ni el resumen del turno.
