// This file is modified by Andre Tolentino - N01633111

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
#define sleep(x) Sleep(1000 * (x))
#else
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#endif

#define PORT 8080

// Creating a struct to what client_data should have: socket and id for the client
typedef struct {
    SOCKET client_socket;
    int client_id;
} client_data;

// Changed the function to handle any type of data
void *handle_client(void *arg) {
    client_data *data = (client_data *)arg; // data pointer
    SOCKET client_socket = data->client_socket; // accessing the socket from the struct
    int client_id = data->client_id; // accessing the id from the struct
    char *message = "HTTP/1.1 200 OK\r\nContent-Type: text/plain\r\nContent-Length: 13\r\nConnection: close\r\n\r\nHello Client!";
    
    printf("[Server] Handling client %d...\n", client_id);
    
    // Simulating "bottleneck" or heavy processing
    printf("[Server] Processing request for 5 seconds...\n");
    sleep(5); 
    
    send(client_socket, message, (int)strlen(message), 0);
    printf("[Server] Response sent to client %d. Closing connection.\n", client_id);
    
#ifdef _WIN32
    closesocket(client_socket);
#else
    close(client_socket);
#endif

    free(data); // releasing back data
    return NULL;
}

int main() {
#ifdef _WIN32
    WSADATA wsaData;
    WSAStartup(MAKEWORD(2, 2), &wsaData);
#endif

    SOCKET server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    int addr_len = sizeof(client_addr);
    int client_count = 0;

    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr));
    listen(server_socket, 10);

    printf("Server listening on port %d...\n", PORT);
    printf("NOTE: This server is THREADED. It can only handle one client at a time!\n\n");

    while (1) {
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addr_len);
        if (client_socket != INVALID_SOCKET) {
            client_count++;
            client_data *data = malloc(sizeof(client_data)); // allocating memory for the client_data struct
            data->client_socket = client_socket; // assigning socket to the client_data struct
            data->client_id = client_count; // assigning id to the client_data struct

            // Creating a thread id for each client
            pthread_t thread_id;
            // Creating a thread for each client
            pthread_create(&thread_id , NULL, handle_client, data); // passing id, data struct, and handle_client function to the thread
            pthread_detach(thread_id); // ensuring resources are reclaimed
        }
    }

#ifdef _WIN32
    closesocket(server_socket);
    WSACleanup();
#else
    close(server_socket);
#endif
    return 0;
}
