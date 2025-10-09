#include "funcServer.h"
#include "common.h"
#include <sqlite3.h>
#include <stdio.h>

static int callbackCheckUser(void *data, int argc, char **argv,
                             char **azColName) {
  return 0;
}

int checkUser(char *user) {
  sqlite3 *db;
  char *zErrMsg = 0;
  int flag;
  char *sql;
  const char *data = "Callback function called";

  flag = sqlite3_open(USERS_DATABASE_FILE, &db);
  if (flag) {
    fprintf(stderr, "Error al abrir la base de datos: %sn\n",
            sqlite3_errmsg(db));
    return -1;
  }

  sprintf(sql, "SELECT %s from USERS", user);
  flag = sqlite3_exec(db, sql, callbackCheckUser, (void *)data, &zErrMsg);

  sqlite3_close(db);

  if (flag == SQLITE_OK) {
    return 1;
  }
  return 0;
}
