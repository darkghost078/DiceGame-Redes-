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



fd_set readfds;
int sd;
int numClientes = 0;
struct jugador arrayClientes[MAX_CLIENTS];
void manejador(int signum) {
  (void)signum;
  printf("\n+Ok. Se ha recibido la señal sigint\n\n");
  char buffer[MSG_SIZE];
  for (int j = 0; j < numClientes; j++) {
    bzero(buffer, sizeof(buffer));
    strcpy(buffer, "+Ok. Desconexión del servidor\n");
    send(arrayClientes[j].id, buffer, sizeof(buffer), 0);
    close(arrayClientes[j].id);
    FD_CLR(arrayClientes[j].id, &readfds);
  }
  close(sd);
  exit(-1);

  // Implementar lo que se desee realizar cuando ocurra la excepción de ctrl+c
  // en el servidor
}
/*
 * El servidor ofrece el servicio de un chat
 */

int main() {

  /*----------------------------------------------------
    Descriptor del socket y buffer de datos
  -----------------------------------------------------*/
  int new_sd;
  struct sockaddr_in sockname, from;
  char buffer[MSG_SIZE];
  socklen_t from_len;
  fd_set auxfds;
  int salida;
  int recibidos;
  int on;
  int numPartidas = 0;
  struct partida arrayPartidas[MAX_CLIENTS / 2];
  srand(time(0));
  /* --------------------------------------------------
    Se abre el socket
  ---------------------------------------------------*/
  sd = socket(AF_INET, SOCK_STREAM, 0);
  if (sd == -1) {
    perror("-Err. No se puede abrir el socket cliente\n");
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
  sockname.sin_port = htons(1865);
  sockname.sin_addr.s_addr = INADDR_ANY;

  if (bind(sd, (struct sockaddr *)&sockname, sizeof(sockname)) == -1) {
    perror("-Err. Error en la operación bind");
    exit(1);
  }

  /*---------------------------------------------------------------------
  Del las peticiones que vamos a aceptar sólo necesitamos el
  tamaño de su estructura, el resto de información (familia, puerto,
  ip), nos la proporcionará el método que recibe las peticiones.
  ----------------------------------------------------------------------*/
  from_len = sizeof(from);

  if (listen(sd, 1) == -1) {
    perror("-Err. Error en la operación de listen");
    exit(1);
  }

  printf(
      "+Ok. El servidor está esperando conexiones...\n\n"); // Inicializar los
                                                            // conjuntos fd_set

  FD_ZERO(&readfds);
  FD_ZERO(&auxfds);
  FD_SET(sd, &readfds);
  FD_SET(0, &readfds);

  // Capturamos la señal SIGINT (Ctrl+c)
  signal(SIGINT, manejador);
  /*-----------------------------------------------------------------------
    El servidor acepta una petición
  ------------------------------------------------------------------------ */
  InicializarPartidas(arrayPartidas, MAX_CLIENTS / 2);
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
              perror("-Err. Error aceptando peticiones");
            } else {
              if (numClientes < MAX_CLIENTS) {
                // mete al chat
                arrayClientes[numClientes].id = new_sd;
                strcpy(arrayClientes[numClientes].nombre, "NO_NAME");
                arrayClientes[numClientes].status = 0;
                arrayClientes[numClientes].valor = 0;
                arrayClientes[numClientes].contador = 3;
                arrayClientes[numClientes].partida = NULL;
                numClientes++;
                FD_SET(new_sd, &readfds);

                strcpy(buffer, "+Ok. Usuario conectado\n");

                send(new_sd, buffer, sizeof(buffer), 0);
              } else {
                bzero(buffer, sizeof(buffer));
                strcpy(buffer, "-Err. Demasiados jugadores conectados\n");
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
                strcpy(buffer, "-Err. Desconexión del servidor\n");
                send(arrayClientes[j].id, buffer, sizeof(buffer), 0);
                close(arrayClientes[j].id);
                FD_CLR(arrayClientes[j].id, &readfds);
              }
              close(sd);
              exit(-1);
            }
            // Mensajes que se quieran mandar a los clientes (implementar)
          } else // escribe un cliente
          {
            bzero(buffer, sizeof(buffer));
            struct jugador *player =
                SearchPlayer(i, &numClientes, arrayClientes);
            recibidos = recv(i, buffer, sizeof(buffer), 0);
            if (recibidos > 0) {
              buffer[strcspn(buffer, "\n")] = '\0';
              if (strlen(buffer) > 0) {
                char instruccion[MSG_SIZE];
                char instruccionCompleta[MSG_SIZE];
                strcpy(instruccionCompleta, buffer);
                sscanf(buffer, "%s", instruccion);

                if (strcmp(instruccion, "SALIR") == 0) {
                  salirCliente(i, &readfds, &numClientes, arrayClientes,arrayPartidas,&numPartidas);

                  // Log In Function p1
                } else if (strcmp(instruccion, "USUARIO") == 0) {
                  if ((player->status == 0) || (player->status == 1)) {
                    char *token;
                    char user[MSG_SIZE];
                    strcpy(user, "EMPTY_USER");

                    token = strtok(instruccionCompleta, " ");
                    if ((token = strtok(NULL, " ")) != NULL) {
                      strcpy(user, token);
                    }

                    if (strcmp(user, "EMPTY_USER") != 0) {
                      int flag = checkUser(user);
                      if (flag == 0) {
                        bzero(buffer, sizeof(buffer));
                        strcpy(buffer, "-Err. Usuario Incorrecto");
                        send(i, buffer, sizeof(buffer), 0);
                      }

                      else if (flag == 1) {
                        strcpy(player->nombre, user);
                        player->status = 1;
                        bzero(buffer, sizeof(buffer));
                        strcpy(buffer, "+Ok. Usuario Correcto");
                        send(i, buffer, sizeof(buffer), 0);
                      }

                      else {
                        bzero(buffer, sizeof(buffer));
                        strcpy(buffer, "-Err. Error Fatal");
                        send(i, buffer, sizeof(buffer), 0);
                      }
                    } else {
                      bzero(buffer, sizeof(buffer));
                      strcpy(buffer, "-Err. Mal formato, usa: USUARIO usuario");
                      send(i, buffer, sizeof(buffer), 0);
                    }
                  } else {
                    bzero(buffer, sizeof(buffer));
                    strcpy(buffer, "-Err. Ya has iniciado sesión");
                    send(i, buffer, sizeof(buffer), 0);
                  }

                  // Log In Function p2
                } else if (strcmp(instruccion, "PASSWORD") == 0) {
                  if (player->status == 1) {

                    char *token;
                    char passwd[MSG_SIZE];
                    strcpy(passwd, "EMPTY_PASSWORD");

                    token = strtok(instruccionCompleta, " ");
                    if ((token = strtok(NULL, " ")) != NULL) {
                      strcpy(passwd, token);
                    }

                    if (strcmp(passwd, "EMPTY_PASSWORD") != 0) {
                      int flag = loginUser(player->nombre, passwd);
                      if (flag == 0) {
                        bzero(buffer, sizeof(buffer));
                        strcpy(buffer, "-Err. Error en la validacion");
                        send(i, buffer, sizeof(buffer), 0);
                      }

                      else if (flag == 1) {
                        player->status = 2;
                        bzero(buffer, sizeof(buffer));
                        strcpy(buffer, "+Ok. Usuario Validado");
                        send(i, buffer, sizeof(buffer), 0);
                      }

                      else {
                        bzero(buffer, sizeof(buffer));
                        strcpy(buffer, "-Err. Error Fatal");
                        send(i, buffer, sizeof(buffer), 0);
                      }
                    } else {
                      bzero(buffer, sizeof(buffer));
                      strcpy(buffer, "-Err. Mal formato, usa: USUARIO usuario");
                      send(i, buffer, sizeof(buffer), 0);
                    }
                  } else {
                    bzero(buffer, sizeof(buffer));
                    strcpy(buffer,
                           "-Err. Usa para identificarte: USUARIO usuario");
                    send(i, buffer, sizeof(buffer), 0);
                  }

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
                  }

                  if ((strcmp(user, "EMPTY_USER") != 0) &&
                      (strcmp(passwd, "EMPTY_PASSWORD")) != 0) {
                    int flag = signInClient(user, passwd);
                    if (flag == 0) {
                      bzero(buffer, sizeof(buffer));
                      strcpy(buffer, "+Ok. Usuario Registrado");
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
                  } else {
                    bzero(buffer, sizeof(buffer));
                    strcpy(buffer, "-Err. Mal formato, usa: REGISTRO –u "
                                   "usuario –p password");
                    send(i, buffer, sizeof(buffer), 0);
                  }
                }

                else if (strcmp(instruccion, "INICIAR-PARTIDA") == 0) {
                  if (player->status != 2) {
                    char mensaje[MSG_SIZE] = "-Err. Jugador no esta listo";
                    send(i, mensaje, sizeof(mensaje), 0);
                  } else if (arrayPartidas[numPartidas].p1 == NULL &&
                             arrayPartidas[numPartidas].p2 == NULL) {
                    arrayPartidas[numPartidas].p1 =
                        SearchPlayer(i, &numClientes, arrayClientes);
                    char mensaje[MSG_SIZE] = "+Ok. Esperando otro jugador";
                    send(i, mensaje, sizeof(mensaje), 0);
                  } else if (arrayPartidas[numPartidas].p1 != NULL &&
                             arrayPartidas[numPartidas].p2 == NULL &&
                             arrayPartidas[numPartidas].p1 !=
                                 SearchPlayer(i, &numClientes, arrayClientes)) {
                    arrayPartidas[numPartidas].p2 =
                        SearchPlayer(i, &numClientes, arrayClientes);

                    arrayPartidas[numPartidas].p1->partida =
                        &arrayPartidas[numPartidas];
                    arrayPartidas[numPartidas].p2->partida =
                        &arrayPartidas[numPartidas];
                    arrayPartidas[numPartidas].p1->status = 3;
                    arrayPartidas[numPartidas].p2->status = 3;

                    char mensaje[MSG_SIZE];
                    sprintf(mensaje,
                            "+Ok. Empieza la partida. NÚMERO OBJETIVO: [%d]",
                            arrayPartidas[numPartidas].max);
                    send(i, mensaje, sizeof(mensaje), 0);
                    send(
                        other(SearchPlayer(i, &numClientes, arrayClientes))->id,
                        mensaje, sizeof(mensaje), 0);
                    numPartidas++;
                  } else {
                    char mensaje[MSG_SIZE] = "-Err. Ya estas en cola";
                    send(i, mensaje, sizeof(mensaje), 0);
                  }
                }

                else if (player->partida != NULL) {
                  if (turn(player->partida->turno, player->partida)->id ==
                          player->id ||
                      other(player)->status == 4) {
                    if (strcmp(instruccion, "TIRAR-DADOS") == 0) {
                      char *numDados = strtok(buffer, " ");

                      if ((numDados = strtok(NULL, " ")) == NULL) {
                        char mensaje[MSG_SIZE] =
                            "-Err. No se ha insertado numero de dados";
                        send(i, mensaje, sizeof(mensaje), 0);
                      } else if (player->valor > player->partida->max) {
                        char mensaje[MSG_SIZE];
                        sprintf(mensaje, "-Err. Excedido el valor de %d",
                                player->partida->max);
                        send(i, mensaje, sizeof(mensaje), 0);
                      } else {
                        if (atoi(numDados) == 1) {
                          int res = TirarDados(player, 1);
                          if (res == -1) {
                            char mensaje[MSG_SIZE] =
                                "-Err. Jugador no esta en partida";
                            send(i, mensaje, sizeof(mensaje), 0);
                          } else {
                            char mensaje[MSG_SIZE];
                            sprintf(mensaje, "+Ok.[%d,%d]", res, player->valor);
                            send(player->id, mensaje, sizeof(mensaje), 0);
                            sprintf(mensaje,
                                    "+Ok. El otro jugador ha sacado [%d]", res);
                            struct jugador *otherP = other(player);
                            send(otherP->id, mensaje, sizeof(mensaje), 0);
                          }
                        } else if (atoi(numDados) == 2) {
                          int res = TirarDados(player, 1);
                          if (res == -1) {
                            char mensaje[MSG_SIZE] =
                                "-Err. Jugador no esta en partida";
                            send(i, mensaje, sizeof(mensaje), 0);
                          } else {
                            int res2 = TirarDados(player, 1);
                            char mensaje[MSG_SIZE];
                            sprintf(mensaje, "+Ok.[%d,%d; %d,%d]", res,
                                    player->valor - res2, res2, player->valor);
                            send(player->id, mensaje, sizeof(mensaje), 0);
                            sprintf(mensaje,
                                    "+Ok. El otro jugador ha sacado [%d, %d]",
                                    res, res2);
                            struct jugador *otherP = other(player);
                            send(otherP->id, mensaje, sizeof(mensaje), 0);
                          }
                        } else {
                          char mensaje[MSG_SIZE] =
                              "-Err. Tira 1 o 2 dados unicamente";
                          send(i, mensaje, sizeof(mensaje), 0);
                        }
                      }
                    } else if (strcmp(instruccion, "NO-TIRAR-DADOS") == 0) {
                      bzero(buffer, sizeof(buffer));
                      strcpy(buffer, instruccion);
                      int res = noTirar(player);
                      if (res == 0) {
                        char mensaje[MSG_SIZE] =
                            "-Err. Limite de no tirar dados alcanzado";
                        send(i, mensaje, sizeof(mensaje), 0);
                      } else if (res == -1) {
                        char mensaje[MSG_SIZE] =
                            "-Err. Jugador no esta en partida";
                        send(i, mensaje, sizeof(mensaje), 0);
                      } else {
                        char mensaje[MSG_SIZE] = "+Ok. Has pasado turno";
                        send(i, mensaje, sizeof(mensaje), 0);
                        sprintf(mensaje,
                                "+Ok. El otro jugador ha saltado turno");
                        struct jugador *otherP = other(player);
                        send(otherP->id, mensaje, sizeof(mensaje), 0);
                      }
                    } else if (strcmp(instruccion, "PLANTARME") == 0) {
                      if (player->status != 3) {
                        char mensaje[MSG_SIZE] =
                            "-Err. Jugador no esta en partida";
                        send(i, mensaje, sizeof(mensaje), 0);
                      } else if (other(player)->status == 3) {
                        char mensaje[MSG_SIZE] =
                            "+Ok. Esperando que finalice el otro jugador.";
                        player->status = 4;
                        player->partida->turno =
                            IncTurno(player->partida->turno);
                        send(i, mensaje, sizeof(mensaje), 0);
                        sprintf(mensaje, "+Ok. El otro jugador se ha plantado, "
                                         "es tu turno.");
                        send(other(player)->id, mensaje, sizeof(mensaje), 0);
                      } else if (other(player)->status == 4) {
                        if (player->valor == other(player)->valor ||
                            (player->valor > player->partida->max &&
                             other(player)->valor > player->partida->max)) {
                          char mensaje[MSG_SIZE * 3];
                          sprintf(
                              mensaje,
                              "+Ok. Jugador %s y Jugador %s habéis empatado "
                              "la partida.",
                              player->nombre, other(player)->nombre);
                          send(i, mensaje, strlen(mensaje), 0);
                          send(other(player)->id, mensaje, strlen(mensaje), 0);
                          liberarPartida(player->partida, arrayPartidas,
                                         &numPartidas);
                        } else {
                          char mensaje[MSG_SIZE * 2];
                          sprintf(mensaje,
                                  "+Ok. Jugador %s ha ganado la partida.",
                                  ganador(player->partida)->nombre);
                          send(i, mensaje, strlen(mensaje), 0);
                          send(other(player)->id, mensaje, sizeof(mensaje), 0);
                          liberarPartida(player->partida, arrayPartidas,
                                         &numPartidas);
                        }
                      }
                    } else {
                      bzero(buffer, sizeof(buffer));
                      strcpy(buffer, "-Err. Instruccion no reconocida\n");
                      send(i, buffer, sizeof(buffer), 0);
                    }
                  } else {
                    char mensaje[MSG_SIZE] = "+Ok. No es tu turno";
                    send(i, mensaje, sizeof(mensaje), 0);
                  }
                } else {
                  bzero(buffer, sizeof(buffer));
                  strcpy(buffer, "-Err. Instruccion no reconocida\n");
                  send(i, buffer, sizeof(buffer), 0);
                }
              }
            }
            // Si el cliente introdujo ctrl+c
            if (recibidos == 0) {
              printf("+Ok. El socket %d, ha introducido ctrl+c\n", i);
              // Eliminar ese socket
              salirCliente(i, &readfds, &numClientes, arrayClientes,arrayPartidas,&numPartidas);
            }
          }
        }
      }
    }
  }

  close(sd);
  return 0;
}
