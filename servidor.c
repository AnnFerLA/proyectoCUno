// servidor.c  - servidor simple de autenticación para Windows (Winsock)
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <winsock2.h>
#include <ws2tcpip.h>

#pragma comment(lib, "ws2_32.lib") // Ignorado por MinGW, útil para MSVC

struct Credenciales {
    char usuario[50];
    char contrasena[50];
};

// Usuario: admin
// Contraseña: 1234

int main(void) {
    WSADATA wsa;
    SOCKET server_fd = INVALID_SOCKET;
    SOCKET client_fd = INVALID_SOCKET;
    struct sockaddr_in server;
    struct sockaddr_in client;
    int client_len = sizeof(client);
    struct Credenciales cred;
    char respuesta[128];

    // 1) Inicializar Winsock
    if (WSAStartup(MAKEWORD(2,2), &wsa) != 0) {
        fprintf(stderr, "WSAStartup falló. Código: %d\n", WSAGetLastError());
        return 1;
    }

    // 2) Crear socket TCP
    server_fd = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (server_fd == INVALID_SOCKET) {
        fprintf(stderr, "Error al crear socket. Código: %d\n", WSAGetLastError());
        WSACleanup();
        return 1;
    }

    // 3) Opcional: permitir reutilizar la dirección (evita "address already in use")
    {
        int opt = 1;
        setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, (const char*)&opt, sizeof(opt));
    }

    // 4) Preparar dirección del servidor
    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY; // acepta conexiones desde cualquier interfaz
    server.sin_port = htons(8080);

    // 5) bind
    if (bind(server_fd, (struct sockaddr*)&server, sizeof(server)) == SOCKET_ERROR) {
        fprintf(stderr, "bind falló. Código: %d\n", WSAGetLastError());
        closesocket(server_fd);
        WSACleanup();
        return 1;
    }

    // 6) listen
    if (listen(server_fd, 5) == SOCKET_ERROR) {
        fprintf(stderr, "listen falló. Código: %d\n", WSAGetLastError());
        closesocket(server_fd);
        WSACleanup();
        return 1;
    }

    printf("Servidor de autenticación esperando en el puerto 8080...\n");

    // 7) accept (bloqueante)
    client_fd = accept(server_fd, (struct sockaddr*)&client, &client_len);
    if (client_fd == INVALID_SOCKET) {
        fprintf(stderr, "accept falló. Código: %d\n", WSAGetLastError());
        closesocket(server_fd);
        WSACleanup();
        return 1;
    }

    // (Opcional) mostrar IP del cliente
    {
        char client_ip[INET_ADDRSTRLEN];
        inet_ntop(AF_INET, &client.sin_addr, client_ip, sizeof(client_ip));
        printf("Cliente conectado: %s:%d\n", client_ip, ntohs(client.sin_port));
    }

    // 8) Recibir credenciales (bloqueante)
    memset(&cred, 0, sizeof(cred));
    int bytes = recv(client_fd, (char*)&cred, (int)sizeof(cred), 0);
    if (bytes <= 0) {
        fprintf(stderr, "Error al recibir datos (recv). Código: %d\n", WSAGetLastError());
        closesocket(client_fd);
        closesocket(server_fd);
        WSACleanup();
        return 1;
    }

    printf("Usuario recibido: %s\n", cred.usuario);
    printf("Contraseña recibida: %s\n", cred.contrasena);

    // 9) Validar credenciales (simulado)
    if (strcmp(cred.usuario, "admin") == 0 && strcmp(cred.contrasena, "1234") == 0) {
        strcpy(respuesta, "Acceso concedido\n");
        printf("Credenciales correctas\n");
    } else {
        strcpy(respuesta, "Acceso denegado\n");
        printf("Credenciales incorrectas\n");
    }

    // 10) Enviar respuesta (incluimos el byte '\0')
    if (send(client_fd, respuesta, (int)strlen(respuesta) + 1, 0) == SOCKET_ERROR) {
        fprintf(stderr, "Error en send(). Código: %d\n", WSAGetLastError());
    } else {
        printf("Respuesta enviada al cliente...\n");
    }

    // 11) Cerrar conexiones y limpiar
    closesocket(client_fd);
    closesocket(server_fd);
    WSACleanup();

    printf("Conexion cerrada, servidor finalizado...\n");
    return 0;
}
//aqio marca error ya que falta el cierre del main en el cliente.c
    