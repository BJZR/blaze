# Blaze

Sistema de construcción de software ultraminimalista.

## Características

- Se enfoca en el desarrollo de software
- Super ligero (menos de 200 líneas de C)
- Sencillo de usar
- Cómodo y rápido
- Sin dependencias externas
- Reconstrucción inteligente por timestamps

## Instalación

```bash
./mk
```

Esto compila `blaze` y lo deja listo para usar.

## Uso

Crea un archivo `Blazefile` en tu proyecto:

```makefile
default: programa

programa: main.c util.c | gcc main.c util.c -o programa

clean: | rm -f programa
```

**Sintaxis:** `objetivo: dependencias | comando`

Ejecuta:

```bash
./blaze           # construye 'default'
./blaze programa  # construye 'programa'
./blaze clean     # ejecuta 'clean'
```

## Ejemplo completo

**main.c:**
```c
#include <stdio.h>
void saludar(void);

int main(void) {
    printf("Hola desde blaze!\n");
    saludar();
    return 0;
}
```

**util.c:**
```c
#include <stdio.h>

void saludar(void) {
    printf("Sistema ultraminimalista\n");
}
```

**Blazefile:**
```makefile
default: app

app: main.c util.c | gcc main.c util.c -o app

clean: | rm -f app
```

Construye:
```bash
./blaze
• app
✓ listo (0.08s)

./app
Hola desde blaze!
Sistema ultraminimalista
```

## Ventajas sobre make

- Más simple de entender
- Sin sintaxis extraña
- Código fuente incluido (puedes modificarlo)
- Enfocado en C/C++ principalmente
- Menos de 200 líneas vs miles en make

## Cómo funciona

Blaze lee el `Blazefile`, crea un grafo de dependencias y solo reconstruye lo que cambió comparando timestamps de archivos. Si un archivo fuente es más nuevo que su ejecutable, lo recompila.

## Limitaciones

- Máximo 64 objetivos
- Máximo 16 dependencias por objetivo
- Comandos de máximo 512 caracteres
- Nombres de máximo 64 caracteres

Estas limitaciones son suficientes para la mayoría de proyectos pequeños y medianos.

## Licencia

Dominio público. Úsalo como quieras.