#ifndef FS_H
#define FS_H
#include <sys/select.h>


struct jugador{
    int id;
    int status;
    char* nombre; 
    int valor;
    int contador;
};

struct partida{
    int idPart;
    struct jugador p1;
    struct jugador p2;
    int max;

};





void salirCliente(int socket, fd_set *readfds, int *numClientes, int arrayClientes[]);

#endif



