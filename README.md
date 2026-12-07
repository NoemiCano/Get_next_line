*Este proyecto ha sido creado como parte del currículo de 42 por ncano-co.*

## Descripción

El objetivo de este proyecto es programar una función que devuelva una línea desde un descriptor de archivo.

Se llama a la función `get_next_line(fd)` de manera repetida, permitiendo así leer el contenido del archivo hacia el que apunta el descriptor de archivo, línea a línea, hasta el final. La función devuelve la línea que se acaba de leer. Si no hay nada más que leer o si ha ocurrido un error, devuelve `NULL`.

La función utiliza `read()` para obtener datos del descriptor de archivo. `BUFFER_SIZE` determina cuántos bytes intenta leer en cada operación y puede definirse durante la compilación.

## Instrucciones

Este repositorio contiene la implementación y sus funciones auxiliares, pero no incluye un programa `main` ni un `Makefile`. Para compilar los archivos fuente como objetos desde la raíz del repositorio:

```sh
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 -c get_next_line.c get_next_line_utils.c
```

Para crear un ejecutable, enlaza esos archivos con un programa de prueba propio que llame a `get_next_line()`:

```sh
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 \
  get_next_line.c get_next_line_utils.c main.c -o get_next_line
```

La implementación actual mantiene el contenido pendiente en una variable estática y está pensada para leer un descriptor de archivo cada vez.

## Recursos

- Documentación oficial `man read`.
- Documentación oficial de 42: Subject interno del proyecto y manual de estilo de la Norminette.
- Herramientas de testeo automático de la comunidad de 42, como Francinette (de fsoares), para la validación del proyecto.
- [Manual de `read` de Ubuntu, en español](https://manpages.ubuntu.com/manpages/xenial/es/man2/read.2.html): documentación sobre la llamada al sistema `read()` usada por el proyecto.

### Uso de inteligencia artificial

Se utilizó IA como apoyo para analizar un posible problema en el manejo de errores de lectura y para estructurar la documentación de este README.

## Algoritmo

La función conserva en `remaining` los bytes leídos que todavía no forman parte de una línea ya devuelta. El algoritmo sigue estos pasos:

1. Reserva un búfer temporal de `BUFFER_SIZE + 1` bytes. El byte adicional permite terminar con `\0` los datos que devuelve `read()`.
2. Mientras `remaining` no contenga un salto de línea, llama a `read()` para solicitar hasta `BUFFER_SIZE` bytes. Cada bloque se añade al contenido pendiente.
3. Cuando encuentra un salto de línea, o cuando `read()` indica el fin del archivo, extrae desde el principio de `remaining` hasta el primer `\n`, incluyéndolo si está presente.
4. Desplaza al inicio de `remaining` los bytes que pertenecen a llamadas posteriores y devuelve la línea recién extraída.
5. Si el archivo termina y no queda ningún byte pendiente, devuelve `NULL`. Un error de lectura también hace que la función devuelva `NULL`.

Leer por bloques evita cargar el archivo entero en memoria y permite devolver una línea por llamada, incluso si es más larga que `BUFFER_SIZE`. Conservar los bytes sobrantes evita perder datos que `read()` haya obtenido después del primer salto de línea. La concatenación de bloques prioriza una implementación sencilla; para líneas muy largas puede volver a copiar datos pendientes en cada lectura.