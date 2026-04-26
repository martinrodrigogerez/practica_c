#include <stdio.h>
#include <stdlib.h>

/*10) Lista enlazada (version conceptual minima)
Primero idea:

Nodo = dato + puntero al siguiente.
La lista empieza en head.
Ejemplo basico de nodos enteros:
*/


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


