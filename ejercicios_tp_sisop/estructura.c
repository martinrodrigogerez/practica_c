//Una estructura junta varios campos en un solo tipo.

#include <stdio.h>

typedef struct {
    int pid;
    int prioridad;
} Proceso;

//otro tipo de estructura en sistemas operativos que no sea proceso
typedef struct {
    int puerto;
    char ip[16];
} Conexion;



int main(void) {
    Proceso p1;
    p1.pid = 1;
    p1.prioridad = 3;

    //Declarar puntero a estructura
    Conexion c1;
    Conexion *cp = &c1;
    cp->puerto = 8080;
    strcpy(cp->ip, "192.168.100.001");
    printf("Puerto: %d, IP: %s\n", cp->puerto,cp->ip);

    //Acceder a los campos de la estructura
    printf("PID: %d, Prioridad: %d\n", p1.pid, p1.prioridad);



    return 0;
}



/*Si tenes puntero a struct:

p->pid es equivalente a (*p).pid
*/