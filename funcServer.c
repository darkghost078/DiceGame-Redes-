#include "funcServer.h"
#include "common.h"
#include <arpa/inet.h>
#include <netdb.h>
#include <netinet/in.h>
#include <signal.h>
#include <sqlite3.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/select.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <time.h>
#include <unistd.h>

void salirCliente(int socket, fd_set *readfds, int *numClientes,
                  struct jugador arrayClientes[],struct partida arrayPartidas[],int*numPartidas) {

  char buffer[250];
  int player_index = -1;

  for (int i = 0; i < *numClientes; i++) {
    if (arrayClientes[i].id == socket) {
      player_index = i;
      break;
    }
  }

  if (player_index != -1 && arrayClientes[player_index].partida != NULL) {
    struct jugador *other_player = other(&arrayClientes[player_index]);
    if (other_player != NULL) {
      char msg[MSG_SIZE];
      sprintf(msg, "+Ok. El otro jugador se ha desconectado. Has ganado.");
      send(other_player->id, msg, sizeof(msg), 0);
      other_player->status = 2;
      other_player->partida = NULL;
      other_player->valor = 0;
    }
    liberarPartida(arrayClientes[player_index].partida,arrayPartidas,numPartidas);

  }

  close(socket);
  FD_CLR(socket, readfds);

  if (player_index != -1) {
    for (int i = player_index; i < (*numClientes) - 1; i++) {
          if (arrayClientes[i + 1].partida != NULL) {
            if (arrayClientes[i + 1].partida->p1 == &arrayClientes[i + 1]) {
              arrayClientes[i + 1].partida->p1 = &arrayClientes[i];
            } else if (arrayClientes[i + 1].partida->p2 == &arrayClientes[i + 1]) {
              arrayClientes[i + 1].partida->p2 = &arrayClientes[i];
            }
          } else {
            for (int j = 0; j < MAX_CLIENTS / 2; j++) {
              if (arrayPartidas[j].p1 == &arrayClientes[i + 1] && arrayPartidas[j].p2 == NULL) {
                arrayPartidas[j].p1 = &arrayClientes[i];
                break;
              }
            }
          }
          arrayClientes[i] = arrayClientes[i + 1];
        }
        (*numClientes)--;
  }

  bzero(buffer, sizeof(buffer));
  printf("+Ok. Desconexión del cliente <%d>\n\n", socket);
}

int signInClient(const char *username, const char *passwd) {
  int flag = checkUser(username);
  if (flag == 1) {
    // Ya existe un usuario con ese nombre
    return 1;
  } else if (flag != 0) {
    // FATAL ERROR, Intentalo de nuevo
    return -1;
  }

  flag = registerUser(username, passwd);
  if (flag == 1) {
    // Error al insertar en la Base de Datos
    return 2;
  } else if (flag != 0) {
    // FATAL ERROR, Intentalo de nuevo
    return -1;
  }

  // Usuario registrado correctamente
  return 0;
}

static int callback(void *data, int argc, char **argv, char **azColName) {
  int *user_exists = (int *)data;
  *user_exists = 1;
  (void)argc;
  (void)argv;
  (void)azColName;
  return 0;
}

int checkUser(const char *username) {
  sqlite3 *db;
  char *zErrMsg = 0;
  int rc;
  char *sql;
  size_t sql_size;
  int user_exists = 0;

  rc = sqlite3_open(USERS_DATABASE_FILE, &db);
  if (rc) {
    fprintf(stderr, "Error al abrir la base de datos: %s\n",
            sqlite3_errmsg(db));
    return -1;
  }

  sql_size =
      strlen("SELECT * FROM USERS WHERE username = '';") + strlen(username) + 1;

  sql = malloc(sql_size);
  if (!sql) {
    sqlite3_close(db);
    fprintf(stderr, "Error al declarar la consulta\n");
    return -1;
  }

  sprintf(sql, "SELECT * FROM USERS WHERE username = '%s';", username);
  rc = sqlite3_exec(db, sql, callback, &user_exists, &zErrMsg);

  if (rc != SQLITE_OK) {
    fprintf(stderr, "SQL error: %s\n", zErrMsg);
    sqlite3_free(zErrMsg);
    free(sql);
    sqlite3_close(db);
    return -1;
  }

  free(sql);
  sqlite3_close(db);

  return user_exists;
}

int registerUser(const char *username, const char *passwd) {
  sqlite3 *db;
  char *zErrMsg = 0;
  int flag;
  char *sql;
  size_t sql_size;

  flag = sqlite3_open(USERS_DATABASE_FILE, &db);
  if (flag) {
    fprintf(stderr, "Error al abrir la base de datos: %s\n",
            sqlite3_errmsg(db));
    return -1;
  }

  sql_size = strlen("INSERT INTO USERS (username, password) VALUES ('', '');") +
             strlen(username) + strlen(passwd) + 1;

  sql = malloc(sql_size);
  if (!sql) {
    sqlite3_close(db);
    fprintf(stderr, "Error al declarar la consulta\n");
    return -1;
  }

  sprintf(sql, "INSERT INTO USERS (username, password) VALUES ('%s', '%s');",
          username, passwd);
  flag = sqlite3_exec(db, sql, callback, 0, &zErrMsg);

  free(sql);
  sqlite3_close(db);

  if (flag != SQLITE_OK) {
    return 1;
  }
  return 0;
}

int loginUser(const char *username, const char *passwd) {
  sqlite3 *db;
  char *zErrMsg = 0;
  int rc;
  char *sql;
  size_t sql_size;
  int user_exists = 0;

  rc = sqlite3_open(USERS_DATABASE_FILE, &db);
  if (rc) {
    fprintf(stderr, "Error al abrir la base de datos: %s\n",
            sqlite3_errmsg(db));
    return -1;
  }

  sql_size =
      strlen("SELECT * FROM USERS WHERE username = '' and password = '';") +
      strlen(username) + strlen(passwd) + 1;

  sql = malloc(sql_size);
  if (!sql) {
    sqlite3_close(db);
    fprintf(stderr, "Error al declarar la consulta\n");
    return -1;
  }

  sprintf(sql, "SELECT * FROM USERS WHERE username = '%s' and password = '%s';",
          username, passwd);
  rc = sqlite3_exec(db, sql, callback, &user_exists, &zErrMsg);

  if (rc != SQLITE_OK) {
    fprintf(stderr, "SQL error: %s\n", zErrMsg);
    sqlite3_free(zErrMsg);
    free(sql);
    sqlite3_close(db);
    return -1;
  }

  free(sql);
  sqlite3_close(db);

  return user_exists;
}

struct jugador *SearchPlayer(int id, int *numClientes,
                             struct jugador arrayClientes[]) {
  for (int i = 0; i < *numClientes; i++) {
    if (id == arrayClientes[i].id) {
      return &arrayClientes[i];
    }
  }
  printf("-Err. Se ha intentado buscar un jugador que no existe");
  exit(-1);
}

int noTirar(struct jugador *player) {
  if (player->status != 3) {
    return -1;
  }
  if (player->contador > 0) {
    player->contador--;
    player->partida->turno = IncTurno(player->partida->turno);
    return 1;
  } else {
    return 0;
  }
}

int IncTurno(int turno) {
  turno += 1;
  turno = ((turno - 1) % 2) + 1;
  return turno;
}

int TirarDados(struct jugador *player, int dados) {

  if (player->status != 3) {
    return -1;
  }

  int sum = 0;
  for (int i = 0; i < dados; i++) {
    sum += (rand() % 6) + 1;
  }

  player->partida->turno = IncTurno(player->partida->turno);
  player->valor += sum;
  return sum;
}

struct jugador *other(struct jugador *player) {

  if (player->partida == NULL) {
    printf("-Err. Se ha intentado acceder a una partida NULL");
    exit(-1);
  }

  if (player->partida->p1->id == player->id) {
    return player->partida->p2;
  } else
    return player->partida->p1;
}

struct jugador *turn(int turno, struct partida *partida) {
  if (partida == NULL) {
    printf("-Err. Se ha intentado acceder a una partida NULL");
    exit(-1);
  }
  if (turno == 1)
    return partida->p1;
  else
    return partida->p2;
}

void InicializarPartidas(struct partida arrayPartidas[], int numPartidas) {
  for (int i = 0; i < numPartidas; i++) {
    arrayPartidas[i].p1 = NULL;
    arrayPartidas[i].p2 = NULL;
    arrayPartidas[i].turno = 1;
    arrayPartidas[i].max = (rand() % 140) + 61;
  }
}

struct jugador *ganador(struct partida *partida) {
  if (partida->p1->valor > partida->max)
    return partida->p2;
  else if (partida->p2->valor > partida->max)
    return partida->p1;
  else if (partida->p1->valor > partida->p2->valor)
    return partida->p1;
  else
    return partida->p2;
}

void liberarPartida(struct partida *partidaTerminada,
                    struct partida arrayPartidas[], int *numPartidas) {
  if (partidaTerminada->p1 != NULL) {
    partidaTerminada->p1->status = 2;
    partidaTerminada->p1->partida = NULL;
    partidaTerminada->p1->valor = 0;
  }
  if (partidaTerminada->p2 != NULL) {
    partidaTerminada->p2->status = 2;
    partidaTerminada->p2->partida = NULL;
    partidaTerminada->p2->valor = 0;
  }

  int indicePartida = -1;
  for (int i = 0; i < *numPartidas; i++) {
    if (&arrayPartidas[i] == partidaTerminada) {
      indicePartida = i;
      break;
    }
  }

  if (indicePartida == -1) {
    fprintf(stderr, "-Err. La partida a liberar no se encontró en el array.\n");
    return;
  }

  for (int i = indicePartida; i < (*numPartidas - 1); i++) {
    arrayPartidas[i] = arrayPartidas[i + 1];
  }
  (*numPartidas)--;

  if (*numPartidas >= 0) {
    arrayPartidas[*numPartidas].p1 = NULL;
    arrayPartidas[*numPartidas].p2 = NULL;
    arrayPartidas[*numPartidas].max = (rand() % 140) + 61;
  }
}
