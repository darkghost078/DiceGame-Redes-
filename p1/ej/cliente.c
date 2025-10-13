#include <stdio.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <arpa/inet.h>
#include <string.h>
#include <sys/time.h>
#define TAM 100


int main ( )
{
	int Socket_Cliente;
	char respuesta[TAM];
	int contador=0;

   	struct sockaddr_in Servidor;  
   	socklen_t Longitud_Servidor;

	struct timeval timeout;
	fd_set lectura;
	//Inicializar la estructua timeval
	timeout.tv_sec = 5;
	timeout.tv_usec = 0;
	
	//Inicializar los conjuntos fd_set
	FD_ZERO(&lectura);
	FD_SET(0,&lectura);
	int salida;


	Socket_Cliente = socket (AF_INET, SOCK_DGRAM, 0);
	if (Socket_Cliente == -1){
			printf ("No se puede abrir el socket cliente\n");
    		exit (-1);	
		}

		Servidor.sin_family = AF_INET;
		Servidor.sin_port = htons(2000);
		Servidor.sin_addr.s_addr =  inet_addr("127.0.0.1");
  	 	Longitud_Servidor = sizeof(Servidor);
	


	while(contador<3){
		timeout.tv_sec = 5;
		timeout.tv_usec = 0;
		FD_ZERO(&lectura);
		FD_SET(0,&lectura);
		salida = select(1,&lectura,NULL,NULL,&timeout);
		if(salida == -1){
			printf("Se ha producido un error en select\n");
		}
		else if(salida == 0){
			printf("Se ha agotado el tiempo\n");
			contador++;
		}
		else{
			char mensaje[TAM];
			fgets(mensaje, TAM, stdin);
			mensaje[strcspn(mensaje, "\n")] = 0;

			int enviado = sendto (Socket_Cliente, (char *) mensaje, sizeof(mensaje), 0,(struct sockaddr *) &Servidor, Longitud_Servidor);
	
			if (enviado < 0){
				printf("Error al solicitar el servicio\n");
			}
			else{
			int recibido = recvfrom (Socket_Cliente, (char *)respuesta, sizeof(respuesta), 0,(struct sockaddr *) &Servidor, &Longitud_Servidor);
			if (recibido > 0)
				printf ("%s\n", respuesta);
			else
				printf ("Error al leer del servidor\n");
			
			}
		}	
	}
		close(Socket_Cliente);

	return 0;
}
