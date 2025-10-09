# Makefile minimalista para client.out y server.out
CC := gcc
CFLAGS := -Wall -Wextra -g -O2 -l sqlite3

CLIENT_OBJS := mainClient.o funcClient.o funcServer.o
SERVER_OBJS := mainServer.o funcServer.o

TARGETS := client.out server.out

.PHONY: all clean rebuild

# Si haces "make", compila ejecutables y luego limpia objetos
all: $(TARGETS) clean

# Ejecutables
client.out: $(CLIENT_OBJS)
	$(CC) $(CFLAGS) -o $@ $^

server.out: $(SERVER_OBJS)
	$(CC) $(CFLAGS) -o $@ $^

# Regla patrón para objetos
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Dependencias de headers
mainClient.o: funcClient.h
funcClient.o: funcClient.h
mainServer.o: funcServer.h
funcServer.o: funcServer.h

# Limpieza de objetos y binarios
clean:
	rm -f *.o

rebuild: clean all
