#include "funcServer.h"
#include <arpa/inet.h>
#include <netdb.h>
#include <netinet/in.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/select.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <time.h>
#include <unistd.h>

#define MSG_SIZE 200
#define MAX_CLIENTS 20

/*
 * El servidor ofrece el servicio de un chat
 */

int main() {

  /*----------------------------------------------------
    Descriptor del socket y buffer de datos
  -----------------------------------------------------*/
  int sd, new_sd;
  struct sockaddr_in sockname, from;
  char buffer[MSG_SIZE];
  socklen_t from_len;
  fd_set readfds, auxfds;
  int salida;
  int arrayClientes[MAX_CLIENTS];
  int numClientes = 0;
  int recibidos;
  int on;

  /* --------------------------------------------------
    Se abre el socket
  ---------------------------------------------------*/
  sd = socket(AF_INET, SOCK_STREAM, 0);
  if (sd == -1) {
    perror("No se puede abrir el socket cliente\n");
    exit(1);
  }

  // Activaremos una propiedad del socket para permitir· que otros
  // sockets puedan reutilizar cualquier puerto al que nos enlacemos.
  // Esto permite· en protocolos como el TCP, poder ejecutar un
  // mismo programa varias veces seguidas y enlazarlo siempre al
  // mismo puerto. De lo contrario habrÌa que esperar a que el puerto
  // quedase disponible (TIME_WAIT en el caso de TCP)
  on = 1;
  setsockopt(sd, SOL_SOCKET, SO_REUSEADDR, &on, sizeof(on));

  sockname.sin_family = AF_INET;
  sockname.sin_port = htons(2000);
  sockname.sin_addr.s_addr = INADDR_ANY;

  if (bind(sd, (struct sockaddr *)&sockname, sizeof(sockname)) == -1) {
    perror("Error en la operación bind");
    exit(1);
  }

  /*---------------------------------------------------------------------
  Del las peticiones que vamos a aceptar sólo necesitamos el
  tamaño de su estructura, el resto de información (familia, puerto,
  ip), nos la proporcionará el método que recibe las peticiones.
  ----------------------------------------------------------------------*/
  from_len = sizeof(from);

  if (listen(sd, 1) == -1) {
    perror("Error en la operación de listen");
    exit(1);
  }

  printf("El servidor está esperando conexiones...\n"); // Inicializar los
                                                        // conjuntos fd_set

  FD_ZERO(&readfds);
  FD_ZERO(&auxfds);
  FD_SET(sd, &readfds);
  FD_SET(0, &readfds);

  // Capturamos la señal SIGINT (Ctrl+c)

  /*-----------------------------------------------------------------------
    El servidor acepta una petición
  ------------------------------------------------------------------------ */
  while (1) {

    // Esperamos recibir mensajes de los clientes (nuevas conexiones o mensajes
    // de los clientes ya conectados)

    auxfds = readfds;

    salida = select(FD_SETSIZE, &auxfds, NULL, NULL, NULL);

    if (salida > 0) {

      for (int i = 0; i < FD_SETSIZE; i++) {

        // Buscamos el socket por el que se ha establecido la comunicación
        if (FD_ISSET(i, &auxfds)) // cojemos todos los sockets
        {

          if (i == sd) // si es igual al principar alguien se intenta concectar
          {

            if ((new_sd = accept(sd, (struct sockaddr *)&from, &from_len)) ==
                -1) {
              perror("Error aceptando peticiones");
            } else {
              if (numClientes < MAX_CLIENTS) {
                // mete al chat
                arrayClientes[numClientes] = new_sd;
                numClientes++;
                FD_SET(new_sd, &readfds);

                strcpy(buffer, "Creando nuevo cliente\n");

                send(new_sd, buffer, sizeof(buffer), 0);
              } else {
                bzero(buffer, sizeof(buffer));
                strcpy(buffer, "Demasiados jugadores conectados\n");
                send(new_sd, buffer, sizeof(buffer), 0);
                close(new_sd);
              }
            }
          } else if (i == 0) // escribe por el servidor
          {
            // Se ha introducido información de teclado
            bzero(buffer, sizeof(buffer));
            fgets(buffer, sizeof(buffer), stdin);

            // Controlar si se ha introducido "SALIR", cerrando todos los
            // sockets y finalmente saliendo del servidor. (implementar)
            if (strcmp(buffer, "SALIR\n") == 0) {

              for (int j = 0; j < numClientes; j++) {
                bzero(buffer, sizeof(buffer));
                strcpy(buffer, "Desconexión servidor\n");
                send(arrayClientes[j], buffer, sizeof(buffer), 0);
                close(arrayClientes[j]);
                FD_CLR(arrayClientes[j], &readfds);
              }
              close(sd);
              exit(-1);
            }
            // Mensajes que se quieran mandar a los clientes (implementar)
          } else // escribe un cliente
          {
            bzero(buffer, sizeof(buffer));

            recibidos = recv(i, buffer, sizeof(buffer), 0);
            if (recibidos > 0) {
              buffer[strcspn(buffer, "\n")] = '\0';
              if (strlen(buffer) > 0) {
                char instruccion[MSG_SIZE];
                char instruccionCompleta[MSG_SIZE];
                strcpy(instruccionCompleta, buffer);
                sscanf(buffer, "%s", instruccion);

                if (strcmp(instruccion, "SALIR") == 0) {
                  salirCliente(i, &readfds, &numClientes, arrayClientes);
                } else if (strcmp(instruccion, "USUARIO") == 0) {

                  bzero(buffer, sizeof(buffer));
                  strcpy(buffer, "usuario recibido");
                  send(i, buffer, sizeof(buffer), 0);
                } else if (strcmp(instruccion, "PASSWORD") == 0) {
                  bzero(buffer, sizeof(buffer));
                  strcpy(buffer, instruccion);
                  send(i, buffer, sizeof(buffer), 0);

                  // Sign In function
                } else if (strcmp(instruccion, "REGISTRO") == 0) {
                  char *token;
                  char user[MSG_SIZE];
                  char passwd[MSG_SIZE];
                  strcpy(user, "EMPTY_USER");
                  strcpy(passwd, "EMPTY_PASSWORD");

                  token = strtok(instruccionCompleta, " ");
                  while ((token = strtok(NULL, " ")) != NULL) {
                    if (strcmp(token, "-u") == 0) {
                      if ((token = strtok(NULL, " ")) != NULL) {
                        strcpy(user, token);
                      }
                    } else if (strcmp(token, "-p") == 0) {
                      if ((token = strtok(NULL, " ")) != NULL) {
                        strcpy(passwd, token);
                      }
                    }

                    else {
                      bzero(buffer, sizeof(buffer));
                      strcpy(buffer, "-Err. Mal formato, usa: REGISTRO –u "
                                     "usuario –p password");
                      send(i, buffer, sizeof(buffer), 0);
                    }
                  }

                  if ((strcmp(user, "EMPTY_USER") != 0) &&
                      (strcmp(passwd, "EMPTY_PASSWORD")) != 0) {
                    int flag = signInClient(user, passwd);
                    if (flag == 0) {
                      bzero(buffer, sizeof(buffer));
                      strcpy(buffer, "-Ok. Usuario Registrado");
                      send(i, buffer, sizeof(buffer), 0);
                    }

                    else if (flag == 1) {
                      bzero(buffer, sizeof(buffer));
                      strcpy(buffer, "-Err. Usuario Ya Existente");
                      send(i, buffer, sizeof(buffer), 0);
                    }

                    else if (flag == 2) {
                      bzero(buffer, sizeof(buffer));
                      strcpy(buffer, "-Err. Inserción Fallida");
                      send(i, buffer, sizeof(buffer), 0);
                    }

                    else if (flag == -1) {
                      bzero(buffer, sizeof(buffer));
                      strcpy(buffer, "-Err. Error Fatal");
                      send(i, buffer, sizeof(buffer), 0);
                    }
                  }

                  bzero(buffer, sizeof(buffer));
                  strcpy(buffer, "-Err. Mal formato, usa: REGISTRO –u "
                                 "usuario –p password");
                  send(i, buffer, sizeof(buffer), 0);
                }

                else if (strcmp(instruccion, "INICIAR-PARTIDA") == 0) {
                  bzero(buffer, sizeof(buffer));
                  strcpy(buffer, instruccion);
                  send(i, buffer, sizeof(buffer), 0);
                } else if (strcmp(instruccion, "TIRAR DADOS") == 0) {
                  bzero(buffer, sizeof(buffer));
                  strcpy(buffer, instruccion);
                  send(i, buffer, sizeof(buffer), 0);
                } else if (strcmp(instruccion, "PLANTARME") == 0) {
                  bzero(buffer, sizeof(buffer));
                  strcpy(buffer, instruccion);
                  send(i, buffer, sizeof(buffer), 0);
                } else {
                  bzero(buffer, sizeof(buffer));
                  strcpy(buffer, "Instruccion no reconocida\n");
                  send(i, buffer, sizeof(buffer), 0);
                }
              }
            }
            // Si el cliente introdujo ctrl+c
            if (recibidos == 0) {
              printf("El socket %d, ha introducido ctrl+c\n", i);
              // Eliminar ese socket
              salirCliente(i, &readfds, &numClientes, arrayClientes);
            }
          }
        }
      }
    }
  }

  close(sd);
  return 0;
}
