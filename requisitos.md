# Requerimientos — Librería El Tintero

## Requerimientos funcionales

RF01. Al iniciar el programa, cargar los cinco libros de prueba indicados por el cliente: Cien años de soledad (1001), Huasipungo (1002), El principito (1003), Rayuela (1004) y Pedro Páramo (1005), junto con su autor, precio y cantidad inicial.

RF02. Mostrar un menú principal con opciones numeradas y mantenerse abierto hasta que el usuario elija explícitamente la opción de salir.

RF03. Permitir registrar un libro nuevo solicitando código, título, autor, precio y cantidad inicial.

RF04. Permitir registrar el ingreso de ejemplares de un libro existente solicitando su código y la cantidad recibida.

RF05. Permitir buscar un libro por su código y mostrar el título, autor, precio y cantidad disponible.

RF06. Permitir listar todos los títulos registrados con su título, autor, código, precio y cantidad disponible.

RF07. Permitir registrar una venta solicitando el código del libro y la cantidad deseada.

RF08. Al confirmar una venta válida, calcular el total sin descuento, calcular el descuento cuando corresponda y mostrar el valor final en dólares con centavos.

RF09. Al confirmar una venta válida, descontar automáticamente del inventario la cantidad vendida.

RF10. Permitir visualizar una lista de reposición con los libros cuyo inventario disponible sea de dos, uno o cero ejemplares.

RF11. Al finalizar el turno, mostrar el total recaudado con descuentos aplicados, la cantidad de ventas realizadas y la cantidad total de ejemplares vendidos.

RF12. Al finalizar el turno, identificar y mostrar el libro que más ejemplares vendió durante el día.

RF13. Al finalizar el turno, mostrar la lista de libros que requieren reposición.

## Reglas de negocio

RN01. Los códigos de los libros son números de cuatro cifras y deben empezar desde el 1000.

RN02. No se permite registrar dos libros con el mismo código.

RN03. El catálogo no puede superar los cincuenta títulos distintos.

RN04. El precio de un libro debe ser mayor que cero.

RN05. La cantidad inicial de un libro nuevo debe ser mayor que cero.

RN06. Al recibir mercadería de un libro existente, solo se permite sumar una cantidad mayor que cero.

RN07. La cantidad disponible no puede quedar negativa. Puede llegar a cero como resultado de una venta, y esa situación debe habilitar la reposición.

RN08. Una venta se registra solo para un único libro. Si el cliente desea comprar otro libro distinto, corresponde realizar una nueva venta.

RN09. Una venta no puede superar la cantidad disponible en inventario.

RN10. El descuento aplica únicamente al comprar tres o más ejemplares del mismo libro. Se aplica un diez por ciento sobre el valor de esa venta.

RN11. Un libro se considera en nivel de reposición cuando le quedan dos, uno o cero ejemplares. Con tres ejemplares todavía no requiere pedido.

RN12. El cierre de caja utiliza únicamente las ventas realizadas y válidamente confirmadas durante la sesión abierta.

RN13. El total recaudado del turno debe incluir los descuentos de las ventas correspondientes.

## Validaciones

VA01. Mostrar un aviso si el código de un libro no existe y permitir continuar sin cerrar el programa.

VA02. Mostrar un aviso si se intenta vender una cantidad mayor a la disponible y no modificar el inventario ni registrar la venta.

VA03. Validar que el código ingresado exista antes de consultar, vender o reponer un libro.

VA04. Rechazar precios iguales o menores que cero al registrar un libro nuevo.

VA05. Rechazar cantidades iniciales, cantidades recibidas y cantidades vendidas iguales o menores que cero.

VA06. Mostrar nuevamente las opciones del menú si el usuario ingresa una opción inexistente.

VA07. Rechazar la venta de una cantidad que exceda la existencia disponible.

VA08. Rechazar el ingreso de textos vacíos para título y autor.

VA09. Mostrar los montos con dos decimales.

## Fuera de alcance

FA01. Venta por internet y aceptación de pagos con tarjeta.

FA02. Programa de cliente frecuente y acumulación de puntos.

FA03. Administración de una segunda sucursal.

FA04. Persistencia de datos en archivos o base de datos.

FA05. Registro de ventas, caja o inventario después de cerrar y volver a abrir el programa.

FA06. Funcionalidades de autenticación, usuarios o permisos.

## Ambigüedades por resolver

AM01. No se indicó si el código puede contener ceros iniciales además de ser de cuatro cifras. Se recomienda definir si el rango válido es 1000-9999 y qué ocurre al llegar a 9999.

AM02. No se indicó qué hacer si se alcanza el límite de cincuenta títulos. Debe definirse si se rechaza el nuevo registro con un aviso.

AM03. No se indicó cómo presentar empates al identificar el libro más vendido. Debe acordarse si se muestra uno según el primer ingreso o todos los empates.

AM04. No se indicó si los precios deben redondearse internamente con un tipo decimal específico ni cuál es el criterio de redondeo al aplicar el diez por ciento.

AM05. Debe confirmarse si las cantidades iniciales deben permitir cero únicamente para ejemplares nuevos o si siempre deben ser mayores que cero. Para esta extracción se interpreta que todo libro nuevo debe tener al menos un ejemplar.
