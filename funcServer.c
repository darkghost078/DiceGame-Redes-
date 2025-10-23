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
                  int arrayClientes[]) {

  char buffer[250];

  close(socket);
  FD_CLR(socket, readfds);

  // Re-estructurar el array de clientes
  for (int j = 0; j < (*numClientes) - 1; j++)
    if (arrayClientes[j] == socket)
      break;
  for (int j = 0; j < (*numClientes) - 1; j++)
    (arrayClientes[j] = arrayClientes[j + 1]);

  (*numClientes)--;

  bzero(buffer, sizeof(buffer));
  sprintf(buffer, "Desconexión del cliente <%d>", socket);

  for (int j = 0; j < (*numClientes); j++)
    if (arrayClientes[j] != socket)
      send(arrayClientes[j], buffer, sizeof(buffer), 0);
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
