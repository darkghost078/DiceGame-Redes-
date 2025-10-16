#ifndef FUNC_SERVER_H
#define FUNC_SERVER_H

int signInClient(const char *username, const char *passwd);
int checkUser(const char *username);
int registerUser(const char *username, const char *passwd);

#endif // !FUNC_SERVER_H
