#include <stdio.h>
#include <string.h>         // strcmp(), strcpy()
#include <stdlib.h>
#include <winsock2.h>       // Socket, send(), recv(), etc.
#include <ws2tcpip.h>       // inet_pton(), sockaddr_in, etc.

#pragma comment(lib, "ws2_32.lib")  // Enlaza Winsock automáticamente al compilar

struct Credenciales {
    char usuario[50];
    char contrasena[50];
};

// Usuario: admin
// Contraseña: 1234

int main() {
    WSADATA wsa;              // Estructura para inicializar Winsock
    SOCKET sock = 0;
    struct sockaddr_in server;
    char buffer[100] = {0};

    /*-------------------------------------
    | Iniciar la librería Winsock (Windows)
    -------------------------------------*/
    if (WSAStartup(MAKEWORD(2,2), &wsa) != 0) {
        printf("Error al iniciar Winsock. Código: %d\n", WSAGetLastError());
        return 1;
    }

    /*-------------------------------------
    | Crear nuestro socket TCP del cliente |
    | AF_INET = IPv4, SOCK_STREAM = TCP    |
    --------------------------------------*/
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == INVALID_SOCKET) {
        printf("Error al crear el socket. Código: %d\n", WSAGetLastError());
        WSACleanup();
        return 1;
    }

    /*-------------------------------------------------------------
    | Configuramos la dirección del servidor                       |
    | IP y puerto deben coincidir con los del servidor             |    
    --------------------------------------------------------------*/
    server.sin_family = AF_INET;
    server.sin_port = htons(8080);

    if (inet_pton(AF_INET, "127.0.0.1", &server.sin_addr) <= 0) {
        printf("Error: IP o puerto no válidos.\n");
        closesocket(sock);
        WSACleanup();
        return 1;
    }

    /*-------------------------------------------------------------------
    | Conectamos al servidor mediante connect()                         |
    --------------------------------------------------------------------*/
    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) == SOCKET_ERROR) {
        printf("Error al conectarse al servidor. Código: %d\n", WSAGetLastError());
        closesocket(sock);
        WSACleanup();
        return 1;
    }

    printf("Conectado al servidor de autenticación.\n");

    /*---------------------------------------------------------------------------
    | Solicitar credenciales al usuario                                          |
    ---------------------------------------------------------------------------*/   
    struct Credenciales cred;
    printf("Ingrese el usuario: ");
    scanf("%49s", cred.usuario);
    printf("Ingrese la contraseña: ");
    scanf("%49s", cred.contrasena);

    /*---------------------------------------------------------------------------
    | Enviamos la estructura completa de credenciales al servidor                |
    ---------------------------------------------------------------------------*/
    if (send(sock, (char*)&cred, sizeof(cred), 0) == SOCKET_ERROR) {
        printf("Error al enviar datos. Código: %d\n", WSAGetLastError());
        closesocket(sock);
        WSACleanup();
        return 1;
    }

    printf("Credenciales enviadas al servidor...\n");

    /*---------------------------------------------------------------------------
    | Esperamos la respuesta del servidor                                        |
    ---------------------------------------------------------------------------*/
    int bytes = recv(sock, buffer, sizeof(buffer) - 1, 0);
    if (bytes > 0) {
        buffer[bytes] = '\0';
        printf("Respuesta del servidor: %s\n", buffer);
    } else {
        printf("Error al leer la respuesta del servidor o conexión cerrada.\n");
    }

    /*---------------------------------------------------------------------------
    | Cerramos la conexión y limpiamos Winsock                                   |
    ---------------------------------------------------------------------------*/
    closesocket(sock);
    WSACleanup();

    printf("Conexión cerrada. Cliente finalizado.\n");
    return 0;
}
