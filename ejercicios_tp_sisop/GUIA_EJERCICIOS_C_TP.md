# Guia de ejercicios C para TP de Sistemas Operativos

Esta guia esta pensada para reforzar C con foco en lo que se usa en un TP como el tuyo: punteros, estructuras, listas, colas, ownership de memoria, modularizacion y concurrencia con `pthread`/`sem_t`.

No hay algoritmos ultracomplejos. La idea es entrenar manipulacion segura y diseño de modulos en C.

---

## Como usar esta guia

- Hacer los ejercicios en orden (1 a 12).
- Compilar siempre con warnings estrictos:
  - `gcc -Wall -Wextra -Werror -std=c11 ...`
- Cuando haya memoria dinamica, validar con:
  - `valgrind --leak-check=full --show-leak-kinds=all ./tu_programa`
- En cada ejercicio, definir y documentar:
  - quien reserva memoria
  - quien libera memoria
  - que pasa en caso de error

---

## Ejercicio 1 - Punteros y ciclo de vida de un `struct`

**Objetivo:** dominar `malloc/free`, punteros y estado inicial.

Implementar:

- `typedef struct { uint32_t pid; int prioridad; } t_pcb;`
- `t_pcb* pcb_crear(uint32_t pid, int prioridad);`
- `void pcb_destruir(t_pcb* pcb);`

Requisitos:

- Si `malloc` falla, devolver `NULL`.
- No producir leaks.
- Probar creando y destruyendo 1000 PCBs.

---

## Ejercicio 2 - Punteros dobles y APIs que modifican referencias

**Objetivo:** usar `t_pcb**` para reasignar punteros desde una funcion.

Implementar:

- `bool pcb_reemplazar(t_pcb **destino, t_pcb *nuevo);`

Reglas:

- Si `destino == NULL`, retornar `false`.
- Si `*destino` ya apuntaba a memoria valida, liberarla antes de reemplazar.
- Dejar ownership explicito en comentarios de interfaz.

---

## Ejercicio 3 - Enum de estados y transiciones validas

**Objetivo:** modelar estados de proceso y validar cambios.

Definir:

- `typedef enum { NEW, READY, EXEC, BLOCK, EXIT } t_estado;`

Implementar:

- `bool estado_transicion_valida(t_estado desde, t_estado hacia);`
- `bool pcb_cambiar_estado(t_pcb *pcb, t_estado nuevo);`

Pruebas minimas:

- `NEW -> READY` valido.
- `READY -> EXEC` valido.
- `EXEC -> NEW` invalido.
- `NULL` en PCB invalido.

---

## Ejercicio 4 - Lista simplemente enlazada de `t_pcb*`

**Objetivo:** entender nodos dinamicos, recorrido y liberacion.

Implementar tu lista propia:

- `list_push_back`
- `list_pop_front`
- `list_find_by_pid`
- `list_destroy`

Reglas:

- La lista guarda `t_pcb*` (no copia struct).
- `list_destroy` recibe destructor de elemento (`void(*)(void*)`).
- Complejidad esperada: push O(n), pop_front O(1).

---

## Ejercicio 5 - Cola FIFO sobre lista

**Objetivo:** representar READY queue de forma clara.

Implementar:

- `queue_create`
- `queue_push`
- `queue_pop`
- `queue_size`
- `queue_destroy`

Validar:

- Orden FIFO estricto.
- Pop en cola vacia retorna `NULL`.

---

## Ejercicio 6 - API modular (`.h` / `.c`) y encapsulamiento

**Objetivo:** separar interfaz publica de implementacion.

Estructura sugerida:

- `pcb.h / pcb.c`
- `cola_estado.h / cola_estado.c`
- `main.c` de pruebas

Practica:

- En headers, exponer solo lo necesario.
- Evitar incluir headers pesados innecesarios.
- Usar include guards correctamente.

---

## Ejercicio 7 - Cola thread-safe con mutex + semaforo

**Objetivo:** practicar productor/consumidor como en planificador.

Diseñar:

- `typedef struct { queue* q; pthread_mutex_t m; sem_t items; } t_cola_segura;`

Implementar:

- `cola_segura_encolar`
- `cola_segura_desencolar_bloqueante`

Punto clave:

- `sem_wait` para esperar elementos.
- `mutex` para proteger estructura interna.
- Evitar race conditions.

---

## Ejercicio 8 - Simulacion de READY -> EXEC -> READY (Round Robin)

**Objetivo:** integrar cola segura + estados + tiempo.

Implementar un scheduler simplificado:

- Toma un PCB de READY.
- Lo marca EXEC.
- Duerme `quantum_ms`.
- Lo reencola en READY si no termino.

No hace falta CPU real ni sockets. Solo simulacion in-memory.

---

## Ejercicio 9 - Manejo robusto de errores

**Objetivo:** C defensivo.

Tomar ejercicios 7 y 8 y agregar:

- validacion de punteros de entrada
- mensajes de error consistentes
- return codes (`bool` o `enum` de error)

Bonus:

- macro simple para validaciones repetidas.

---

## Ejercicio 10 - Serializacion basica de un PCB

**Objetivo:** trabajar con buffers, offsets y cast seguros.

Implementar:

- `size_t pcb_serializado_size(void);`
- `void pcb_serializar(const t_pcb *pcb, void *buffer);`
- `bool pcb_deserializar(t_pcb *out, const void *buffer, size_t len);`

Validar:

- Layout estable.
- Offsets correctos.
- Lectura segura con `len` minimo.

---

## Ejercicio 11 - Tests unitarios minimos en C

**Objetivo:** profesionalizar validaciones.

Armar un `tests.c` que cubra:

- create/destroy
- FIFO
- transiciones de estado
- cola bloqueante (al menos caso simple)
- serializacion/deserializacion

Tip:

- usar macros chicas tipo `ASSERT_TRUE`.

---

## Ejercicio 12 - Mini integrador estilo TP

**Objetivo:** cerrar un flujo completo realista.

Escenario:

1. Crear 5 PCBs.
2. Encolarlos en READY.
3. Un hilo scheduler los pasa a EXEC por quantum.
4. Simular que algunos van a BLOCK y luego vuelven a READY.
5. Todos terminan en EXIT.

Entrega esperada:

- Sin leaks.
- Sin data races evidentes.
- Logs legibles de cada transicion de estado.

---

## Checklist final de dominio

Cuando termines, deberias poder responder "si" a todo esto:

- Se quien reserva y quien libera en cada modulo.
- Puedo leer y escribir codigo con `struct` + punteros sin confusion.
- Puedo implementar lista/cola sin errores de memoria.
- Entiendo por que `sem_t` y `mutex` no son intercambiables.
- Puedo definir una API C clara entre `.h` y `.c`.
- Puedo depurar leaks y accesos invalidos con valgrind.

---

## Recomendacion de ritmo (2 semanas)

- Dias 1-3: ejercicios 1 a 4.
- Dias 4-6: ejercicios 5 a 7.
- Dias 7-9: ejercicios 8 a 10.
- Dias 10-12: ejercicios 11 y 12.
- Dias 13-14: repaso, limpieza de API y correcciones de memoria.

Si queres, en un siguiente paso te armo una version "con plantillas de codigo base" para que solo completes funciones, tipo practica guiada.
