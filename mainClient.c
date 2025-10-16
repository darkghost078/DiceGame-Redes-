#include "common.h"
#include <arpa/inet.h>
#include <netdb.h>
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/select.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <time.h>
#include <unistd.h>

int main() {
  int Socket_Cliente;

  struct sockaddr_in Servidor;
  socklen_t Longitud_Servidor;

  Socket_Cliente = socket(AF_INET, SOCK_DGRAM, 0);
  if (Socket_Cliente == -1) {
    printf("No se puede abrir el socket cliente\n");
    exit(-1);
  }

  Servidor.sin_family = AF_INET;
  Servidor.sin_port = htons(2000);
  Servidor.sin_addr.s_addr = inet_addr("127.0.0.1");
  Longitud_Servidor = sizeof(Servidor);

  while (1) {
    char mensaje[MSG_SIZE];
    fgets(mensaje, MSG_SIZE, stdin);
    mensaje[strcspn(mensaje, "\n")] = 0;

    int enviado = sendto(Socket_Cliente, (char *)mensaje, sizeof(mensaje), 0,
                         (struct sockaddr *)&Servidor, Longitud_Servidor);

    if (enviado < 0) {
      printf("Error al solicitar el servicio\n");
    }
  }
  close(Socket_Cliente);

  return 0;
}
