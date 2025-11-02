#ifndef FUNC_SERVER_H
#define FUNC_SERVER_H

#include "common.h"
#include <string.h>
#include <sys/select.h>

#define MSG_SIZE 200
#define MAX_CLIENTS 20
struct jugador {
  int id;
  char nombre[MSG_SIZE - sizeof("USUARIO ")];
  int status; // 0 no Username, 1 no password, 2 ready, 3 en partida, 4 plantado
  int valor;
  int contador;
  struct partida *partida;
};

struct partida {
  struct jugador *p1;
  struct jugador *p2;
  int turno;
  int max;
};

struct jugador *SearchPlayer(int id, int *numClientes,
                             struct jugador arrayClientes[]);
int IncTurno(int turno);
void salirCliente(int socket, fd_set *readfds, int *numClientes,
                  struct jugador arrayClientes[],struct partida arrayPartidas[],int*numPartidas);
int noTirar(struct jugador *player);
int TirarDados(struct jugador *player, int dados);
int signInClient(const char *username, const char *passwd);
int checkUser(const char *username);
int registerUser(const char *username, const char *passwd);
int loginUser(const char *username, const char *passwd);
struct jugador *other(struct jugador *player);
struct jugador *turn(int turno, struct partida *partida);
struct jugador *ganador(struct partida *partida);
void InicializarPartidas(struct partida arrayPartidas[], int numPartidas);
void liberarPartida(struct partida *partidaTerminada,
                    struct partida arrayPartidas[], int *numPartidas);

#endif // !FUNC_SERVER_H
