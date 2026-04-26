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