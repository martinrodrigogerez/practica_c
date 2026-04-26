# Tutorial basico y didactico de C

Este material es para arrancar desde lo esencial.  
Si hoy sentis que punteros y estructuras te confunden, este tutorial esta pensado exactamente para eso.

La idea es:

1. Entender conceptos.
2. Ver ejemplos cortos.
3. Hacer ejercicios muy simples al final de cada seccion.

---

## 0) Como estudiar este tutorial

- No leas todo de una.
- Hace una seccion por vez.
- Escribi y ejecuta cada ejemplo.
- Si algo no se entiende, volve al ejemplo anterior.

Compilacion recomendada:

`gcc -Wall -Wextra -Werror -std=c11 archivo.c -o programa`

---

## 1) Que es una variable en C

Una variable es una "caja" en memoria que guarda un valor.

Tipos comunes:

- `int` -> numeros enteros
- `float` -> numeros decimales
- `char` -> un caracter

Ejemplo:

```c
#include <stdio.h>

int main(void) {
    int edad = 20;
    float altura = 1.75f;
    char inicial = 'A';

    printf("Edad: %d\n", edad);
    printf("Altura: %.2f\n", altura);
    printf("Inicial: %c\n", inicial);
    return 0;
}
```

Ejercicio corto:

- Crea variables `nombre_inicial`, `anio`, `promedio`.
- Imprimilas con `printf`.

---

## 2) Condicionales y loops (control del flujo)

### `if / else`

```c
if (edad >= 18) {
    printf("Mayor de edad\n");
} else {
    printf("Menor de edad\n");
}
```

### `while`

```c
int i = 0;
while (i < 3) {
    printf("i = %d\n", i);
    i++;
}
```

### `for`

```c
for (int j = 0; j < 5; j++) {
    printf("%d\n", j);
}
```

Ejercicio corto:

- Imprimir numeros del 1 al 10 con `for`.
- Imprimir solo pares usando `if`.

---

## 3) Funciones (dividir problemas)

Una funcion recibe datos, hace algo y puede devolver un resultado.

```c
#include <stdio.h>

int sumar(int a, int b) {
    return a + b;
}

int main(void) {
    int resultado = sumar(3, 4);
    printf("Resultado: %d\n", resultado);
    return 0;
}
```

Ejercicio corto:

- Crear `restar`, `multiplicar`.
- Llamarlas desde `main`.

---

## 4) Arreglos (arrays)

Un arreglo guarda varios elementos del mismo tipo.

```c
#include <stdio.h>

int main(void) {
    int numeros[5] = {10, 20, 30, 40, 50};

    for (int i = 0; i < 5; i++) {
        printf("numeros[%d] = %d\n", i, numeros[i]);
    }
    return 0;
}
```

Idea clave:

- El indice empieza en 0.
- Si te pasas del tamano, hay error.

Ejercicio corto:

- Crear arreglo de 5 enteros.
- Calcular suma total.
- Mostrar promedio.

---

## 5) Punteros (explicacion simple)

Un puntero es una variable que guarda una direccion de memoria.

- Variable normal: guarda valor.
- Puntero: guarda "donde esta" ese valor.

Operadores importantes:

- `&x` -> direccion de `x`
- `*p` -> valor apuntado por `p`

Ejemplo minimo:

```c
#include <stdio.h>

int main(void) {
    int x = 42;
    int *p = &x;

    printf("x = %d\n", x);
    printf("Direccion de x = %p\n", (void*)&x);
    printf("p (direccion guardada) = %p\n", (void*)p);
    printf("Valor apuntado por p = %d\n", *p);

    *p = 100;  // cambia x a traves del puntero
    printf("x ahora vale = %d\n", x);
    return 0;
}
```

Ejercicio corto:

- Crear un `int a = 5`.
- Crear `int *ptr = &a`.
- Cambiar `a` a 20 usando `*ptr`.

---

## 6) Paso por valor vs paso por referencia

En C, por defecto se pasa por valor (copia).
Para modificar desde una funcion, pasas puntero.

```c
#include <stdio.h>

void incrementar(int *n) {
    *n = *n + 1;
}

int main(void) {
    int x = 10;
    incrementar(&x);
    printf("x = %d\n", x); // 11
    return 0;
}
```

Ejercicio corto:

- Crear funcion `intercambiar(int *a, int *b)`.
- Intercambiar dos enteros.

---

## 7) `struct` (agrupar datos relacionados)

Una estructura junta varios campos en un solo tipo.

```c
#include <stdio.h>

typedef struct {
    int pid;
    int prioridad;
} Proceso;

int main(void) {
    Proceso p1;
    p1.pid = 1;
    p1.prioridad = 3;

    printf("PID=%d, prioridad=%d\n", p1.pid, p1.prioridad);
    return 0;
}
```

Si tenes puntero a struct:

- `p->pid` es equivalente a `(*p).pid`

Ejercicio corto:

- Definir `struct Alumno { int legajo; float nota; }`.
- Crear uno en `main` e imprimir sus campos.

---

## 8) Memoria dinamica (`malloc` y `free`)

Usas memoria dinamica cuando no conoces tamano en compilacion
o queres que el dato viva mas que una funcion.

```c
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int *p = malloc(sizeof(int));
    if (p == NULL) {
        printf("Error reservando memoria\n");
        return 1;
    }

    *p = 123;
    printf("Valor: %d\n", *p);

    free(p);
    p = NULL; // buena practica
    return 0;
}
```

Reglas de oro:

- Todo `malloc` debe tener su `free`.
- Verificar `NULL` siempre.
- No usar un puntero despues de `free`.

Ejercicio corto:

- Reservar memoria para 5 enteros.
- Cargar valores.
- Imprimir.
- Liberar memoria.

---

## 9) Strings en C (char*)

En C, un string es un arreglo de `char` terminado en `\0`.

```c
#include <stdio.h>
#include <string.h>

int main(void) {
    char nombre[20] = "Ana";
    printf("Nombre: %s\n", nombre);
    printf("Largo: %zu\n", strlen(nombre));
    return 0;
}
```

Funciones utiles:

- `strlen`
- `strcpy` (con cuidado)
- `strcmp`

Ejercicio corto:

- Pedir dos strings.
- Decir cual es mas largo.

---

## 10) Lista enlazada (version conceptual minima)

Primero idea:

- Nodo = dato + puntero al siguiente.
- La lista empieza en `head`.

Ejemplo basico de nodos enteros:

```c
#include <stdio.h>
#include <stdlib.h>

typedef struct Nodo {
    int valor;
    struct Nodo *sig;
} Nodo;

int main(void) {
    Nodo *head = malloc(sizeof(Nodo));
    Nodo *n2 = malloc(sizeof(Nodo));

    head->valor = 10;
    head->sig = n2;
    n2->valor = 20;
    n2->sig = NULL;

    for (Nodo *aux = head; aux != NULL; aux = aux->sig) {
        printf("%d\n", aux->valor);
    }

    free(n2);
    free(head);
    return 0;
}
```

Ejercicio corto:

- Crear lista de 3 nodos.
- Recorrerla e imprimirla.
- Liberar los 3 nodos.

---

## 11) Cola (queue) en concepto

Cola = FIFO:

- Entra primero -> sale primero.
- Operaciones: encolar (push), desencolar (pop).

En TP se usa mucho para estados como READY/BLOCK.

Ejercicio conceptual:

- Simular cola con arreglo circular simple.
- Implementar `encolar`, `desencolar`, `esta_vacia`.

No busques optimizacion, busca comprender comportamiento.

---

## 12) Mini ejercicios sobre librerias `config` y `log` de commons

Esta seccion esta basada en las funciones documentadas en tus apuntes de:

- `Archivo Config`
- `Archivo Logcommons`

Objetivo: que sepas **cuando usar cada funcion** y **como conectarlas** en un programa real.

---

### 12.1) Mini teoria: biblioteca `commons/config.h`

Sirve para leer y gestionar archivos `.config` con formato `CLAVE=VALOR`.

Flujo mental:

1. Abrir archivo -> `config_create(path)`.
2. Verificar claves -> `config_has_property`.
3. Leer valores -> `config_get_int_value`, `config_get_string_value`, etc.
4. (Opcional) modificar -> `config_set_value`.
5. (Opcional) persistir -> `config_save`.
6. Liberar recursos -> `config_destroy`.

Mini ejemplo:

```c
#include <commons/config.h>
#include <stdio.h>

int main(void) {
    t_config *cfg = config_create("kernel.config");
    if (cfg == NULL) {
        printf("No se pudo abrir config\n");
        return 1;
    }

    if (config_has_property(cfg, "PUERTO_ESCUCHA")) {
        int puerto = config_get_int_value(cfg, "PUERTO_ESCUCHA");
        printf("Puerto: %d\n", puerto);
    }

    config_destroy(cfg);
    return 0;
}
```

Punto importante de memoria:

- `config_get_string_value` devuelve un puntero interno de `t_config`.
- No lo liberes manualmente.
- Se invalida cuando haces `config_destroy`.

---

### 12.2) Mini teoria: biblioteca `commons/log.h` (Logcommons)

Sirve para escribir logs consistentes (debug, info, warning, error).

Flujo mental:

1. Crear logger -> `log_create(...)`.
2. Escribir eventos -> `log_info`, `log_warning`, `log_error`, `log_debug`.
3. Destruir logger -> `log_destroy`.

Mini ejemplo:

```c
#include <commons/log.h>

int main(void) {
    t_log *logger = log_create("kernel.log", "KERNEL", true, LOG_LEVEL_INFO);
    if (logger == NULL) return 1;

    log_info(logger, "Modulo iniciado");
    log_warning(logger, "Valor de prueba: %d", 42);
    log_error(logger, "Error simulado");

    log_destroy(logger);
    return 0;
}
```

Idea clave:

- Log no reemplaza validaciones.
- Primero validar errores, despues loguearlos.

---

### 12.3) Mini ejercicio 1 - Leer un valor de config

Consigna:

- Crear un archivo `app.config` con:
  - `PUERTO=8080`
- Leer `PUERTO` con `config_get_int_value`.
- Mostrar por pantalla.

Preguntas teoricas:

- Que pasa si `config_create` devuelve `NULL`?
- Por que conviene `config_has_property` antes de leer?

---

### 12.4) Mini ejercicio 2 - Leer string sin liberar mal

Consigna:

- Guardar en config: `IP_MEMORIA=127.0.0.1`
- Leer con `config_get_string_value`.
- Imprimirla.

Explicacion teorica:

- Ese string pertenece al `t_config`.
- No hay que hacer `free(ip)`.

---

### 12.5) Mini ejercicio 3 - Arrays en config

Consigna:

- Definir en config:
  - `RECURSOS=[IMPRESORA,DISCO,TECLADO]`
- Leer con `config_get_array_value`.
- Recorrer e imprimir cada elemento.

Punto teorico:

- El array termina en `NULL`.
- Liberar con `string_array_destroy` cuando corresponda.

---

### 12.6) Mini ejercicio 4 - Primer logger

Consigna:

- Crear logger `app.log`.
- Loguear:
  - Inicio de programa.
  - Lectura exitosa de config.
  - Fin de programa.

Objetivo conceptual:

- Entender diferencias entre `printf` y `log_info`.

---

### 12.7) Mini ejercicio 5 - Config + Log juntos

Consigna:

- Leer `QUANTUM` desde config.
- Si existe, loguear `Quantum cargado: X`.
- Si no existe, loguear error y terminar.

Objetivo conceptual:

- Patrón comun de TP:
  - validar config
  - loguear diagnostico
  - decidir continuar o abortar

---

### 12.8) Mini ejercicio 6 - Editar y guardar config

Consigna:

- Leer `app.config`.
- Cambiar `QUANTUM` usando `config_set_value`.
- Guardar con `config_save`.
- Verificar que el archivo se actualizo.

Pregunta teorica:

- Por que `config_set_value` no alcanza sin `config_save`?

---

### 12.9) Mini ejercicio 7 - Errores guiados (importante)

Proba estos casos y observa logs:

1. Path de config incorrecto.
2. Clave que no existe.
3. Valor int invalido (texto donde esperabas numero).

Objetivo:

- Aprender a diagnosticar con logs.
- No asumir que "si compila, funciona".

---

### 12.10) Checklist de dominio para estas librerias

Marca si o no:

- Se crear y destruir `t_config` correctamente.
- Entiendo que `config_get_string_value` no se libera aparte.
- Se crear y destruir `t_log`.
- Se elegir entre `log_info`, `log_warning`, `log_error`.
- Puedo combinar config + log para inicializar un modulo.

---

## 13) Errores mas comunes (y como evitarlos)

1. No inicializar variables.
2. Olvidar `free`.
3. Hacer `free` dos veces.
4. Usar puntero despues de liberar.
5. Acceder fuera de los limites de un array.
6. Confundir `.` con `->` en structs.

Tip de debugging:

- Compilar con warnings estrictos.
- Leer cada warning como si fuera error conceptual.

---

## 14) Plan de practica recomendado (7 dias)

Dia 1:

- Secciones 1, 2 y 3.

Dia 2:

- Secciones 4 y 5 (arrays + punteros basicos).

Dia 3:

- Secciones 6 y 7 (referencia + structs).

Dia 4:

- Secciones 8 y 9 (memoria dinamica + strings).

Dia 5:

- Seccion 10 (listas).

Dia 6:

- Seccion 11 (colas).

Dia 7:

- Rehacer ejercicios sin mirar apuntes.

---

## 15) Mini autoevaluacion final

Si respondes "si" a esto, vas muy bien:

- Entiendo que es un puntero y para que sirve.
- Puedo pasar una variable por referencia con `&`.
- Puedo crear y usar una `struct`.
- Puedo reservar/liberar memoria sin perderme.
- Entiendo la idea de lista y cola.

Si queres, como siguiente paso te puedo crear una segunda guia:

- "30 ejercicios ultra basicos con solucion"

para que practiques de forma mecanica antes de volver a la guia avanzada.
