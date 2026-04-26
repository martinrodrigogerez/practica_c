# Tutorial: Compilación y Ejecución con so-commons-library

## 📚 Tabla de Contenidos
1. [¿Qué es so-commons-library?](#qué-es-so-commons-library)
2. [Anatomía del Proceso de Compilación](#anatomía-del-proceso-de-compilación)
3. [Headers vs Código Implementado](#headers-vs-código-implementado)
4. [Ejemplo Práctico: Cola (Queue)](#ejemplo-práctico-cola-queue)
5. [Sentencia de Compilación](#sentencia-de-compilación)
6. [Paso a Paso de la Compilación](#paso-a-paso-de-la-compilación)
7. [Ejecución del Programa](#ejecución-del-programa)

---

## 🎯 ¿Qué es so-commons-library?

**so-commons-library** es una biblioteca de código abierto proporcionada por la cátedra que contiene:
- **Estructuras de datos**: Listas, Colas, Pilas, Diccionarios, Árboles
- **Utilidades**: Manejo de strings, configuración, logging, sincronización
- **Funciones generales**: Operaciones comunes de sistemas operativos

Está dividida en **headers (.h)** con declaraciones y **archivos fuente (.c)** con las implementaciones.

---

## 🔄 Anatomía del Proceso de Compilación

Cuando compilas un programa en C, ocurren **3 etapas**:

```
CÓDIGO FUENTE (.c)
        ↓
   1️⃣ PREPROCESADOR (cpp)
        ↓ (procesa #include, #define, etc)
   2️⃣ COMPILADOR (cc1)
        ↓ (genera código objeto .o)
   3️⃣ LINKER (ld)
        ↓ (une todo)
   EJECUTABLE (.exe)
```

### Etapa 1: Preprocesador
- Lee archivos `#include` 
- Copia el contenido de los headers en el archivo .c
- Expande macros (`#define`)

### Etapa 2: Compilador
- Convierte el código C a código objeto (.o)
- Genera símbolos para referencias externas
- **No resuelve dónde están las funciones**

### Etapa 3: Linker
- Busca las definiciones de funciones en archivos objeto (.o)
- **AQUÍ es donde falla si faltan archivos fuente compilados**
- Genera el ejecutable final

---

## 🔑 Headers vs Código Implementado

### ¿Qué es un Header (.h)?

Un header es un archivo que contiene **declaraciones** (promesas):

```c
// queue.h - SOLO DECLARACIONES
#ifndef QUEUE_H
#define QUEUE_H

typedef struct t_queue {
    // estructura interna
} t_queue;

// Prototipos (declaraciones de funciones)
t_queue* queue_create();
void queue_push(t_queue* queue, void* element);
void* queue_pop(t_queue* queue);
bool queue_is_empty(t_queue* queue);
void queue_destroy(t_queue* queue);

#endif
```

**¿Qué nos dice?**
- "Existen estas funciones"
- "Tienen estos parámetros y retornan esto"
- Pero **NO dice cómo funcionan internamente**

### ¿Qué es el Código Implementado (.c)?

El archivo .c contiene la **implementación real**:

```c
// queue.c - CÓDIGO REAL (IMPLEMENTACIÓN)
#include "queue.h"

// Implementación de queue_create
t_queue* queue_create() {
    t_queue* cola = malloc(sizeof(t_queue));
    cola->list = list_create();  // ← CÓDIGO QUE SE EJECUTA
    return cola;
}

// Implementación de queue_push
void queue_push(t_queue* queue, void* element) {
    if (queue == NULL) return;
    list_add(queue->list, element);  // ← CÓDIGO QUE SE EJECUTA
}

// Implementación de queue_pop
void* queue_pop(t_queue* queue) {
    if (queue_is_empty(queue)) return NULL;
    void* element = list_get(queue->list, 0);
    list_remove(queue->list, 0);
    return element;
}

// ... más funciones
```

---

## 💡 ¿Por Qué Necesitas Ambos?

### Analogía: Receta y Ingredientes

| Aspecto | Header (.h) | Código Compilado (.c/.o) |
|---------|------------|--------------------------|
| **Es como** | La receta de un pastel | Los ingredientes y preparación real |
| **Qué contiene** | Instrucciones de uso | Ingredientes y pasos específicos |
| **Lo usa** | Tu código (cola.c) | El compilador/linker |
| **Sin él** | Compiler error (función no conocida) | Linker error (función no encontrada) |

### Ejemplo de Error sin Header:
```c
// Sin #include "queue.h"
int main() {
    t_queue* cola = queue_create();  // ❌ ERROR: t_queue is unknown type
}
```

### Ejemplo de Error sin Código Compilado:
```c
// Con #include "queue.h" pero sin compilar queue.c
int main() {
    t_queue* cola = queue_create();  // ✓ Compila OK
}
// ❌ LINKER ERROR: undefined reference to `queue_create'
```

**Necesitas AMBOS para que funcione.**

---

## 📋 Ejemplo Práctico: Cola (Queue)

### Paso 1: Tu archivo cola.c

```c
/*
 * Ejercicio 11: Cola (queue) en concepto
 * Cola = FIFO: Entra primero -> sale primero
 * Operaciones: encolar (push), desencolar (pop)
 */

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include "../../so-commons-library/src/commons/collections/queue.h"

int main() {
    printf("=== DEMOSTRACION DE COLA (FIFO) ===\n\n");
    
    // 1. CREAR UNA COLA
    t_queue* cola = queue_create();
    printf("[✓] Cola creada\n");
    
    // 2. ENCOLAR ELEMENTOS (PUSH)
    printf("\n--- Encolando elementos (1, 2, 3) ---\n");
    queue_push(cola, (void*)(intptr_t)1);
    printf("Encolado: 1\n");
    
    queue_push(cola, (void*)(intptr_t)2);
    printf("Encolado: 2\n");
    
    queue_push(cola, (void*)(intptr_t)3);
    printf("Encolado: 3\n");
    
    // 3. VERIFICAR SI ESTÁ VACÍA
    printf("\n--- Estado de la cola ---\n");
    printf("¿Cola vacía? %s\n", queue_is_empty(cola) ? "SÍ" : "NO");
    
    // 4. DESENCOLAR ELEMENTOS (POP) - FIFO
    printf("\n--- Desencolando elementos (orden FIFO) ---\n");
    while (!queue_is_empty(cola)) {
        int elemento = (intptr_t)queue_pop(cola);
        printf("Desencolado: %d\n", elemento);
    }
    
    // 5. VERIFICAR SI ESTÁ VACÍA NUEVAMENTE
    printf("\n--- Estado final ---\n");
    printf("¿Cola vacía? %s\n", queue_is_empty(cola) ? "SÍ" : "NO");
    
    // 6. LIBERAR MEMORIA
    queue_destroy(cola);
    printf("\n[✓] Cola destruida (memoria liberada)\n");
    
    return 0;
}
```

**Análisis del código:**
- **Línea 7**: `#include "../../so-commons-library/src/commons/collections/queue.h"`
  - Incluye el header (DECLARACIONES)
  - Le dice al compilador: "estas funciones existen"
  
- **Líneas 12, 20, 26**: `queue_create()`, `queue_push()`, etc.
  - Son llamadas a funciones declaradas en queue.h
  - Sus implementaciones están en queue.c (en la librería)

---

## 🔨 Sentencia de Compilación

### Opción 1: Compilar Todos los Archivos de Collections

```bash
gcc cola.c ../../so-commons-library/src/commons/collections/*.c \
  -I../../so-commons-library/src \
  -o cola.exe
```

**Desglose:**
- `gcc` = compilador GNU C
- `cola.c` = tu archivo principal
- `../../so-commons-library/src/commons/collections/*.c` = **todos los .c de collections** (queue.c, list.c, etc.)
- `-I../../so-commons-library/src` = ruta donde buscar headers
- `-o cola.exe` = nombre del ejecutable

### Opción 2: Compilar Solo los Necesarios (Más Específico)

```bash
gcc cola.c \
  ../../so-commons-library/src/commons/collections/queue.c \
  ../../so-commons-library/src/commons/collections/list.c \
  -I../../so-commons-library/src \
  -o cola.exe
```

**¿Por qué list.c?** Porque queue.c usa funciones de list.c internamente.

### Opción 3: Compilar en Dos Pasos (Para Entender)

```bash
# Paso 1: Compilar archivos fuente a código objeto
gcc -c cola.c -I../../so-commons-library/src -o cola.o
gcc -c ../../so-commons-library/src/commons/collections/queue.c \
  -I../../so-commons-library/src -o queue.o
gcc -c ../../so-commons-library/src/commons/collections/list.c \
  -I../../so-commons-library/src -o list.o

# Paso 2: Linkear (unir) los objetos
gcc cola.o queue.o list.o -o cola.exe
```

---

## 📍 Paso a Paso de la Compilación

### Ubicación de Archivos

```
E:\Documentos\Practica_Sistemas_Operativos\
├── so-commons-library/
│   └── src/
│       └── commons/
│           └── collections/
│               ├── queue.h      ← HEADER (declaraciones)
│               ├── queue.c      ← IMPLEMENTACION
│               ├── list.h       ← HEADER (declaraciones)
│               └── list.c       ← IMPLEMENTACION
│
└── practica_c/
    └── ejercicios_tp_sisop/
        ├── cola.c              ← TU CODIGO
        └── cola.exe            ← RESULTADO FINAL
```

### Pasos de Compilación (Lo que hace GCC)

**1. Preprocesador**
```
cola.c lee:
  #include "../../so-commons-library/src/commons/collections/queue.h"
  
Expande a:
  [contenido completo de queue.h copiado aquí]
  [tu código main...]
```

**2. Compilador (traduce C a assembly)**
```
cola.c → cola.o
queue.c → queue.o
list.c → list.o
```

**3. Linker (une y resuelve referencias)**
```
cola.o + queue.o + list.o → cola.exe
  
El linker:
✓ Encuentra queue_create() en queue.o
✓ Encuentra queue_push() en queue.o
✓ Encuentra list_create() en list.o (usada por queue.o)
✓ Genera el ejecutable final
```

---

## ▶️ Ejecución del Programa

### Desde Windows CMD/PowerShell

```bash
# Navega a la carpeta
cd E:\Documentos\Practica_Sistemas_Operativos\practica_c\ejercicios_tp_sisop

# Ejecuta
cola.exe
```

### Desde WSL/Linux

```bash
# Navega a la carpeta
cd /mnt/e/Documentos/Practica_Sistemas_Operativos/practica_c/ejercicios_tp_sisop

# Ejecuta
./cola.exe
```

### Desde VSCode Terminal Integrada

```bash
# Presiona Ctrl + ñ para abrir terminal
./cola.exe
```

### Salida Esperada

```
=== DEMOSTRACION DE COLA (FIFO) ===

[✓] Cola creada

--- Encolando elementos (1, 2, 3) ---
Encolado: 1
Encolado: 2
Encolado: 3

--- Estado de la cola ---
¿Cola vacía? NO

--- Desencolando elementos (orden FIFO) ---
Desencolado: 1
Desencolado: 2
Desencolado: 3

--- Estado final ---
¿Cola vacía? SÍ

[✓] Cola destruida (memoria liberada)
```

---

## 🚨 Errores Comunes y Soluciones

### Error 1: Header no encontrado
```
fatal error: '../../so-commons-library/src/commons/collections/queue.h': No such file or directory
```

**Solución:** Verifica que la ruta relativa sea correcta desde tu ubicación actual.

### Error 2: Undefined reference
```
undefined reference to `queue_create'
```

**Solución:** No compilaste queue.c. Agrega a la sentencia:
```bash
../../so-commons-library/src/commons/collections/queue.c
```

### Error 3: Undefined reference a list_*
```
undefined reference to `list_create'
```

**Solución:** No compilaste list.c. Agrega a la sentencia:
```bash
../../so-commons-library/src/commons/collections/list.c
```

---

## 📌 Resumen

| Concepto | Explicación |
|----------|-------------|
| **Header (.h)** | Contiene DECLARACIONES (tipos, prototipos de funciones) |
| **Código (.c)** | Contiene IMPLEMENTACIONES (código real que se ejecuta) |
| **#include** | Solo copia el header (paso 1 de compilación) |
| **Compilar** | Necesitas compilar AMBOS: tu .c y los .c de la librería |
| **Linker** | Une todo el código compilado en un ejecutable |
| **-I** | Flag que le dice al compilador dónde buscar headers |
| **Ejecutable** | Resultado final que contiene TODO el código necesario |

---

## 🎓 Analogía Final

Imagina que ordenaste una **comida a domicilio**:

- **El menú (header)** = Te dice qué platos existen y qué llevan
- **La receta (código .c)** = Cómo realmente se prepara cada plato
- **Tu pedido (tu programa)** = Dices "quiero pizza" usando el menú
- **El cocinero (compilador)** = Lee el menú y busca la receta
- **El empaque (linker)** = Juntas todo y lo entregas

Sin el menú, no sabes qué pedir. Sin la receta, no se puede hacer. Sin ambos, no comes. 🍕

---

## 📚 Recursos Adicionales

- [so-commons-library GitHub](https://github.com/sisoputnfrba/so-commons-library)
- [Documentación oficial](https://sisoputnfrba.github.io/so-commons-library/)
- [Tutorial de GCC](https://gcc.gnu.org/onlinedocs/)

