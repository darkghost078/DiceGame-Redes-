#include "funcServer.h"
#include "common.h"
#include <sqlite3.h>
#include <stdio.h>
#include <stdlib.h>

int signInClient(const char *username, const char *passwd) {
  int flag = checkUser(username);
  if (flag == 1) {
    printf("Ya existe un usuario con ese nombre");
    return 1;
  } else if (flag != 0) {
    printf("FATAL ERROR, Intentalo de nuevo");
    return -1;
  }

  flag = registerUser(username, passwd);
  if (flag == 1) {
    printf("Error al insertar en la Base de Datos");
    return 2;
  } else if (flag != 0) {
    printf("FATAL ERROR, Intentalo de nuevo");
    return -1;
  }

  printf("Usuario registrado correctamente");
  return 0;
}

static int callback(void *data, int argc, char **argv, char **azColName) {
  (void)data;
  (void)argc;
  (void)argv;
  (void)azColName;
  return 0;
}

int checkUser(const char *username) {
  sqlite3 *db;
  char *zErrMsg = 0;
  int flag;
  char *sql;
  const char *data = "Callback function called";

  flag = sqlite3_open(USERS_DATABASE_FILE, &db);
  if (flag) {
    fprintf(stderr, "Error al abrir la base de datos: %s\n",
            sqlite3_errmsg(db));
    return -1;
  }

  sql = malloc(MSG_SIZE);
  if (!sql) {
    sqlite3_close(db);
    fprintf(stderr, "Error al declarar la consulta\n");
    return -1;
  }

  sprintf(sql, "SELECT %s from USERS", username);
  flag = sqlite3_exec(db, sql, callback, (void *)data, &zErrMsg);

  free(sql);
  sqlite3_close(db);

  if (flag == SQLITE_OK) {
    return 1;
  }
  return 0;
}

int registerUser(const char *username, const char *passwd) {
  sqlite3 *db;
  char *zErrMsg = 0;
  int flag;
  char *sql;
  const char *data = "Callback function called";

  flag = sqlite3_open(USERS_DATABASE_FILE, &db);
  if (flag) {
    fprintf(stderr, "Error al abrir la base de datos: %s\n",
            sqlite3_errmsg(db));
    return -1;
  }

  sprintf(sql, "INSERT INTO USERS (username, password) VALUES (%s, %s);",
          username, passwd);
  flag = sqlite3_exec(db, sql, callback, 0, &zErrMsg);

  sqlite3_close(db);

  if (flag != SQLITE_OK) {
    return 1;
  }
  return 0;
}
