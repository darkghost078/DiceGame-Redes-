# Makefile para client.out y server.out
CC := gcc
CFLAGS := -Wall -Wextra -g -O2
LDFLAGS :=
LDLIBS :=

CLIENT_OBJS := mainClient.o funcClient.o
SERVER_OBJS := mainServer.o funcServer.o
OBJS := $(CLIENT_OBJS) $(SERVER_OBJS)

TARGETS := client.out server.out

.PHONY: all objects clean rebuild

# objetivo por defecto
all: $(TARGETS)

# objetivo para construir sólo los objetos
objects: $(OBJS)

# Ejecutables: se enlazan a partir de sus .o
client.out: $(CLIENT_OBJS)
	$(CC) $(LDFLAGS) -o $@ $^ $(LDLIBS)

server.out: $(SERVER_OBJS)
	$(CC) $(LDFLAGS) -o $@ $^ $(LDLIBS)

# regla patrón para compilar .c -> .o
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# dependencias de headers adicionales (si cambian, recompila los .o correspondientes)
mainClient.o: funcClient.h
funcClient.o: funcClient.h
mainServer.o: funcServer.h
funcServer.o: funcServer.h

# limpiar binarios y objetos
clean:
	rm -f $(OBJS) $(TARGETS)

# limpiar y volver a compilar
rebuild: clean all
