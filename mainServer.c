#include <arpa/inet.h>
#include <netdb.h>
#include <netinet/in.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <time.h>
#include <unistd.h>
#include <sys/select.h>
#include "common.h"

#define MAX_CLIENTS 20

/*
 * El servidor ofrece el servicio de un chat
 */


int main ()
{

	int Socket_Servidor;
	struct sockaddr_in Servidor;

  struct sockaddr_in Cliente;
	socklen_t Longitud_Cliente=sizeof(Cliente);
    

    char mensaje[MSG_SIZE];
	

	

	if ((Socket_Servidor=socket (AF_INET, SOCK_DGRAM, 0)) == -1){
		printf ("No se puede abrir socket servidor\n");
		exit (-1);	
	}

  Servidor.sin_family = AF_INET;
	Servidor.sin_port = htons(2000);
	Servidor.sin_addr.s_addr = htonl(INADDR_ANY); 


    if (bind (Socket_Servidor, (struct sockaddr *)&Servidor, sizeof (Servidor)) == -1){
		printf ("Error de asociación del puerto\n");
		close (Socket_Servidor);
		exit (-1);
	}



   	
	while (1){
        int recibido = recvfrom (Socket_Servidor, &mensaje, sizeof(mensaje), 0,(struct sockaddr *) &Cliente, &Longitud_Cliente);

    	if (recibido <= 0){
            printf("Error al recibir el mensaje");
            close(Socket_Servidor);
            exit(-1);
        }



		printf("%s",mensaje);


    }

	close(Socket_Servidor);

}