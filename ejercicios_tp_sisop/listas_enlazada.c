#include <stdio.h>
#include <stdlib.h>

/*Ejercicio corto:

Crear lista de 3 nodos.
Recorrerla e imprimirla.
Liberar los 3 nodos.*/


typedef struct Nodo {
    int valor;
    struct Nodo *sig;
} Nodo;

void imprimirLista(Nodo *head);


int main(void) {
    Nodo *head = malloc(sizeof(Nodo));
    Nodo *n2 = malloc(sizeof(Nodo));
    Nodo *n3 = malloc(sizeof(Nodo));

    head->valor = 10;
    head->sig = n2;
    n2->valor = 20;
    n2->sig = n3;
    n3->valor = 30;
    n3->sig = NULL;
    
    //Se inicializa un puntero auxiliar en head, se imprime su valor, y se avanza al siguiente nodo. Se repite hasta llegar a NULL.
    /*for (Nodo *aux = head; aux != NULL; aux = aux->sig) {
        printf("%d\n", aux->valor);
    }*/
    
    imprimirLista(head);

    free(n3);
    free(n2);
    free(head);
    return 0;
}

//Crea la función imprimir lista
void imprimirLista(Nodo *head) {
    for (Nodo *aux = head; aux != NULL; aux = aux->sig) {
        printf("%d\n", aux->valor);
    }
}