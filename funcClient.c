#include "funcClient.h"
#include "common.h"
#include "funcServer.h"
#include <stdio.h>
#include <string.h>

int signInClient() {
  char user[MSG_SIZE];
  printf("Introduce usuario: ");
  fgets(user, MSG_SIZE, stdin);
  user[strcspn(user, "\n")] = 0;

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
