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
  /*----------------------------------------------------
          Descriptor del socket y buffer de datos
  -----------------------------------------------------*/
  int sd;
  struct sockaddr_in sockname;
  char buffer[250];
  socklen_t len_sockname;
  fd_set readfds, auxfds;
  // int salida;
  int fin = 0;
  char playerName[MSG_SIZE];
  char lastSentUser[MSG_SIZE];

  strcpy(playerName, "NO_NAME");

  /* --------------------------------------------------
          Se abre el socket
  ---------------------------------------------------*/
  sd = socket(AF_INET, SOCK_STREAM, 0);
  if (sd == -1) {
    perror("-Err. No se puede abrir el socket cliente\n");
    exit(1);
  }

  /* ------------------------------------------------------------------
          Se rellenan los campos de la estructura con la IP del
          servidor y el puerto del servicio que solicitamos
  -------------------------------------------------------------------*/
  sockname.sin_family = AF_INET;
  sockname.sin_port = htons(2000);
  sockname.sin_addr.s_addr = inet_addr("127.0.0.1");

  /* ------------------------------------------------------------------
          Se solicita la conexión con el servidor
  -------------------------------------------------------------------*/
  len_sockname = sizeof(sockname);

  if (connect(sd, (struct sockaddr *)&sockname, len_sockname) == -1) {
    perror("-Err. Error de conexión");
    exit(1);
  }

  // Inicializamos las estructuras
  FD_ZERO(&auxfds);
  FD_ZERO(&readfds);

  FD_SET(0, &readfds);
  FD_SET(sd, &readfds);

  /* ------------------------------------------------------------------
          Se transmite la información
  -------------------------------------------------------------------*/
  do {
    auxfds = readfds;
    // salida =
    select(sd + 1, &auxfds, NULL, NULL, NULL);

    // Tengo mensaje desde el servidor
    if (FD_ISSET(sd, &auxfds)) {

      bzero(buffer, sizeof(buffer));
      recv(sd, buffer, sizeof(buffer), 0);

      buffer[strcspn(buffer, "\n")] = '\0';

      printf("%s\n\n", buffer);

      if (strcmp(buffer, "+Ok. Usuario Correcto") == 0) {
        strcpy(playerName, lastSentUser);
      }

      if (strcmp(buffer, "-Err. Demasiados clientes conectados") == 0)
        fin = 1;

      if (strcmp(buffer, "+Ok. Desconexión del servidor") == 0)
        fin = 1;

      if (fin == 0) {
        printf("%s > ", playerName);
        fflush(stdout);
      }
    } else {

      // He introducido información por teclado
      if (FD_ISSET(0, &auxfds)) {
        bzero(buffer, sizeof(buffer));

        fgets(buffer, sizeof(buffer), stdin);
        buffer[strcspn(buffer, "\n")] = '\0';

        char temp_command[250];
        strcpy(temp_command, buffer);
        char *instruccion = strtok(temp_command, " ");

        if (strcmp(instruccion, "USUARIO") == 0) {
          char *user_token = strtok(NULL, " ");
          if (user_token != NULL) {
            strcpy(lastSentUser, user_token);
          }
        }

        if (strcmp(buffer, "SALIR") == 0) {
          fin = 1;
        }

        send(sd, buffer, sizeof(buffer), 0);
      }
    }

  } while (fin == 0);

  close(sd);

  return 0;
}
