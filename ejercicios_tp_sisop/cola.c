/*11) Cola (queue) en concepto
Cola = FIFO:

Entra primero -> sale primero.
Operaciones: encolar (push), desencolar (pop).
En TP se usa mucho para estados como READY/BLOCK.

Ejercicio conceptual:

Simular cola con arreglo circular simple.
Implementar encolar, desencolar, esta_vacia.
No busques optimizacion, busca comprender comportamiento.*/
#include <stdio.h>
#include <stdlib.h>
#include "../../so-commons-library/src/commons/collections/queue.h"
// u otros headers que necesites

int main() {
    // 1. CREAR LA COLA
    t_queue* cola = queue_create();
    
    // 2. ENCOLAR (PUSH) - agregar elementos
    queue_push(cola, (void*)(intptr_t)10);
    queue_push(cola, (void*)(intptr_t)20);
    queue_push(cola, (void*)(intptr_t)30);
    
    printf("=== Cola después de encolar ===\n");
    printf("¿Cola vacía? %s\n", queue_is_empty(cola) ? "Sí" : "No");
    
    // 3. DESENCOLAR (POP) - sacar elementos (FIFO)
    while (!queue_is_empty(cola)) {
        int valor = (intptr_t)queue_pop(cola);
        printf("Desencolado: %d\n", valor);
    }
    
    // 4. VERIFICAR SI ESTÁ VACÍA
    printf("¿Cola vacía ahora? %s\n", queue_is_empty(cola) ? "Sí" : "No");
    
    // 5. LIBERAR MEMORIA
    queue_destroy(cola);
    
    return 0;
}