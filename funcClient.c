#include "funcClient.h"
#include "funcServer.h"
#include <stdio.h>

int signInClient(const char *user, const char *passwd) {
  int flag = checkUser(user);
  if (flag == 1) {
    printf("Ya existe un usuario con ese nombre");
    return 1;
  } else if (flag != 0) {
    printf("FATAL ERROR, Intentalo de nuevo");
    return -1;
  }

  return 0;
}
