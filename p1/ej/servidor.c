#include <stdio.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <time.h>
#include <locale.h>
#define TAM 100



int main ()
{

	int Socket_Servidor;
	struct sockaddr_in Servidor;

    struct sockaddr_in Cliente;
	socklen_t Longitud_Cliente=sizeof(Cliente);
    

    char mensaje[TAM];
    char respuesta[TAM];
	

	time_t tiempo;
	struct tm * stTm;
	tiempo = time(NULL);
	stTm = localtime(&tiempo);

	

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

        if(strcmp(mensaje,"DAY")==0){
			strftime(respuesta,TAM,"%A, %d de %B de %Y", stTm);
        }else if(strcmp(mensaje,"TIME")==0){
			strftime(respuesta,TAM,"%H:%M:%S", stTm);
		}else if(strcmp(mensaje,"DAYTIME")==0){
			strftime(respuesta,TAM,"%A, %d de %B de %Y;%H:%M:%S", stTm);
		}else{
			printf("Instruccion no reconocida");
			strcpy(respuesta, "Instruccion no reconocida");
		}

		printf("%s",respuesta);

		int enviado = sendto (Socket_Servidor, &respuesta, sizeof(respuesta), 0,(struct sockaddr *) &Cliente, Longitud_Cliente);

    }

	close(Socket_Servidor);

}