#include <sys/select.h>
#include <stdio.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <sys/select.h>
#include <netinet/in.h>
#include <netdb.h>
#include <stdlib.h>
#include <string.h>
#include <signal.h>
#include <unistd.h>
#include <time.h>
#include <arpa/inet.h>


void salirCliente(int socket, fd_set *readfds, int *numClientes, int arrayClientes[])
{

  char buffer[250];

  close(socket);
  FD_CLR(socket, readfds);

  // Re-estructurar el array de clientes
  for (int j = 0; j < (*numClientes) - 1; j++)
    if (arrayClientes[j] == socket)
      break;
  for (int j=0; j < (*numClientes) - 1; j++)
    (arrayClientes[j] = arrayClientes[j + 1]);

  (*numClientes)--;

  bzero(buffer, sizeof(buffer));
  sprintf(buffer, "Desconexión del cliente <%d>", socket);

  for (int j = 0; j < (*numClientes); j++)
    if (arrayClientes[j] != socket)
      send(arrayClientes[j], buffer, sizeof(buffer), 0);
}