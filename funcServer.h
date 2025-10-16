#ifndef FUNC_SERVER_H
#define FUNC_SERVER_H

#include <sys/select.h>

struct jugador {
  int id;
  int status;
  char *nombre;
  int valor;
  int contador;
};

struct partida {
  int idPart;
  struct jugador p1;
  struct jugador p2;
  int max;
};

void salirCliente(int socket, fd_set *readfds, int *numClientes,
                  int arrayClientes[]);

int signInClient(const char *username, const char *passwd);
int checkUser(const char *username);
int registerUser(const char *username, const char *passwd);

#endif // !FUNC_SERVER_H
