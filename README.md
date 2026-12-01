# Librería El Tintero

Un sistema de consola en C para que Don Ramiro controle libros, existencias y ventas de forma sencilla. Menos cuentas en el cuaderno y más tiempo para recomendar la próxima lectura.

## ¿Qué permite hacer?

- Registrar libros y recibir ejemplares.
- Consultar y listar el catálogo.
- Registrar ventas con descuento desde 3 ejemplares del mismo libro.
- Revisar qué títulos necesitan reposición.
- Consultar el resumen de ventas y el cierre del turno.

El catálogo y las ventas se mantienen en memoria mientras el programa está abierto; al salir, los datos no se guardan.

## Compilar

```bash
chcp 65001
gcc main.c libreria.c -o libreria.exe
libreria.exe
```

## Ejecutar

- Linux: `./libreria`
- Windows: `./libreria.exe`

## Equipo

- Anthony López
- Leandro Macías
