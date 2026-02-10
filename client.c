#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080

void send_and_receive(int socket, const char *message, char *buffer, size_t buffer_size) {
    send(socket, message, strlen(message), 0);
    recv(socket, buffer, buffer_size, 0);
}

int main() {
    int client_socket;
    struct sockaddr_in server_addr;
    char buffer[1024] = {0};


    if ((client_socket = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Socket creation error");
        return -1;
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);


    if (inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr) <= 0) {
        perror("Invalid address/ Address not supported");
        return -1;
    }


    if (connect(client_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection failed");
        return -1;
    }

    while (1) {

        recv(client_socket, buffer, 1024, 0);
        printf("%s", buffer);

        int choice;
        scanf("%d", &choice);
        sprintf(buffer, "%d", choice);
        send(client_socket, buffer, strlen(buffer), 0);

        if (choice == 5) {
            recv(client_socket, buffer, 1024, 0);
            printf("%s", buffer);
            break;
        }

        switch (choice) {
            case 1:
                printf("Enter your name: ");
                scanf("%s", buffer);
                send_and_receive(client_socket, buffer, buffer, 1024);
                printf("%s", buffer);
                break;
            case 2:
                printf("Enter your player ID: ");
                scanf("%s", buffer);
                send_and_receive(client_socket, buffer, buffer, 1024);
                printf("%s", buffer);

                while (1) {
                    recv(client_socket, buffer, 1024, 0);
                    printf("%s", buffer);

                    if (strstr(buffer, "The batch is over") != NULL) {
                        break;
                    }

                    printf("Do you want to play the next round (y/n): ");
                    scanf("%s", buffer);
                    send(client_socket, buffer, strlen(buffer), 0);

                    if (buffer[0] == 'n') {
                        recv(client_socket, buffer, 1024, 0);
                        printf("%s", buffer);
                        break;
                    }
                }
                break;
            case 3:
                printf("Enter the number of cards to be dealt (1-26): ");
                scanf("%s", buffer);
                send_and_receive(client_socket, buffer, buffer, 1024);
                printf("%s", buffer);

                while (1) {
                    recv(client_socket, buffer, 1024, 0);
                    printf("%s", buffer);

                    if (strstr(buffer, "The batch is over") != NULL) {
                        break;
                    }

                    printf("Do you want to play the next round (y/n): ");
                    scanf("%s", buffer);
                    send(client_socket, buffer, strlen(buffer), 0);

                    if (buffer[0] == 'n') {
                        recv(client_socket, buffer, 1024, 0);
                        printf("%s", buffer);
                        break;
                    }
                }
                break;
            case 4:
                send_and_receive(client_socket, "", buffer, 1024);
                printf("%s", buffer);
                break;
           case 5:
               recv(client_socket,buffer,1024,0);
               printf("%s",buffer);
               close(client_socket);
               return 0;
           default:
                break;
        }
    }

    close(client_socket);
    return 0;
}
