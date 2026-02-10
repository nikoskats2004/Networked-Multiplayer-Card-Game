#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <sys/wait.h>
#include "game.h" 

#define PORT 8080
#define MAX_CLIENTS 10

void handle_client(int client_socket, struct Player *players, int *playercount) {
    struct GameState gamestate;
    gamestate.main_deck = (struct Card*)malloc(DECK_SIZE * sizeof(struct Card));
    if (gamestate.main_deck == NULL) {
        printf("Error: loading memory\n");
        close(client_socket);
        return;
    }

    gamestate.player.score = 0;
    gamestate.computer.score = 0;

    char buffer[1024];
    int choice;

    while (1) {
         char *menu = "1. Create account\n2. Login\n3. New batch\n4. Score\n5. Exit\n";
        send(client_socket, menu, strlen(menu), 0);

         recv(client_socket, buffer, 1024, 0);
        choice = atoi(buffer);

        switch (choice) {
            case 1: {
                send(client_socket, "Enter your name: ", 17, 0);
                recv(client_socket, buffer, 1024, 0);
                gamestate.player.id = strdup(buffer);
                dimiourgialogariasmou(&gamestate.player);
                players = (struct Player *)realloc(players, (*playercount + 1) * sizeof(struct Player));
                if (players == NULL) {
                    printf("Error allocating memory for players.\n");
                    exit(1);
                }
                players[*playercount] = gamestate.player;
                (*playercount)++;
                quicksortplayers(players, 0, *playercount - 1);
                send(client_socket, "Account created successfully\n", 29, 0);
                break;
            }
            case 2: {
                 send(client_socket, "Enter your player ID: ", 22, 0);
                recv(client_socket, buffer, 1024, 0);
                char loginid[100];
                strcpy(loginid, buffer);

                int found = -1;
                for (int i = 0; i < *playercount; i++) {
                    if (strcmp(players[i].id, loginid) == 0) {
                        found = i;
                        break;
                    }
                }

                if (found != -1) {
                    gamestate.player = players[found];
                    send(client_socket, "Login successful\n", 18, 0);

                     FILE *file = fopen("gamestate.txt", "r");
                    if (file != NULL) {
                        fclose(file);
                        fortosigame(&gamestate, "gamestate.txt");
                        send(client_socket, "A saved batch was found!\n", 25, 0);
                    } else {
                        send(client_socket, "A saved batch wasn't found\n", 27, 0);
                    }

                    char continueplay = 'y';
                    while (gamestate.player.deckSize > 0 && gamestate.computer.deckSize > 0 && continueplay == 'y') {
                        paixnidi(&gamestate.player, &gamestate.computer, &gamestate, players, *playercount);

                        send(client_socket, "Do you want to play the next round (y/n): ", 42, 0);
                        recv(client_socket, buffer, 1024, 0);
                        continueplay = buffer[0];

                        if (continueplay == 'n') {
                            send(client_socket, "Do you want to save the batch (y/n): ", 36, 0);
                            recv(client_socket, buffer, 1024, 0);
                            if (buffer[0] == 'y') {
                                apouikeusigame(&gamestate, "gamestate.txt");
                                send(client_socket, "The batch is over\n", 18, 0);
                            }
                            break;
                        }

                        gamestate.rounds++;
                    }
                } else {
                    send(client_socket, "Player not found\n", 17, 0);
                }
                break;
            }
            case 3: {
                arxikopoiisideck(gamestate.main_deck);
                anakatemadeck(gamestate.main_deck, DECK_SIZE);
                gamestate.deckSize = DECK_SIZE;
                gamestate.rounds = 0;

                send(client_socket, "Enter the number of cards to be dealt (1-26): ", 45, 0);
                recv(client_socket, buffer, 1024, 0);
                int numberofcards = atoi(buffer);
                if (numberofcards <= 0 || numberofcards > 26) {
                    send(client_socket, "Invalid card number.\n", 21, 0);
                    break;
                }

                moirasmakarton(gamestate.main_deck, &gamestate.player, &gamestate.computer, numberofcards);

                char continueplay = 'y';
                while (gamestate.player.deckSize > 0 && gamestate.computer.deckSize > 0 && continueplay == 'y') {
                    paixnidi(&gamestate.player, &gamestate.computer, &gamestate, players, *playercount);

                    send(client_socket, "Do you want to play the next round (y/n): ", 42, 0);
                    recv(client_socket, buffer, 1024, 0);
                    continueplay = buffer[0];

                    if (continueplay == 'n') {
                        send(client_socket, "Do you want to save the batch (y/n): ", 36, 0);
                        recv(client_socket, buffer, 1024, 0);
                        if (buffer[0] == 'y') {
                            apouikeusigame(&gamestate, "gamestate.txt");
                            send(client_socket, "The batch is over\n", 18, 0);
                        }
                        break;
                    }

                    gamestate.rounds++;
                }
                break;
            }
            case 4: {
                if (*playercount == 0) {
                    send(client_socket, "There are no registered players.\n", 33, 0);
                    break;
                }

                qsort(players, *playercount, sizeof(struct Player), sygrisi_score);

                char score_buffer[256];
                snprintf(score_buffer, sizeof(score_buffer), "Top 3 players:\n1. %s - %d\n2. %s - %d\n3. %s - %d\n",
                         players[0].id, players[0].score,
                         (*playercount > 1 ? players[1].id : "N/A"), (*playercount > 1 ? players[1].score : 0),
                         (*playercount > 2 ? players[2].id : "N/A"), (*playercount > 2 ? players[2].score : 0));
                send(client_socket, score_buffer, strlen(score_buffer), 0);
                break;
            }
            case 5:
                send(client_socket, "Exit\n", 5, 0);
                close(client_socket);
                return;
            default:
                send(client_socket, "Invalid selection, try again\n", 29, 0);
        }
    }
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);
    pid_t child_pid;

    struct Player *players = NULL;
    int playercount = 0;


    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket failed");
        exit(EXIT_FAILURE);
    }


    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }


    if (listen(server_socket, MAX_CLIENTS) < 0) {
        perror("Listen failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    printf("Server listening on port %d\n", PORT);

    while (1) {

        if ((client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addr_len)) < 0) {
            perror("Accept failed");
            continue;
        }

        if ((child_pid = fork()) == 0) {
            close(server_socket);
            handle_client(client_socket, players, &playercount);
            exit(0);
        } else if (child_pid < 0) {
            perror("Fork failed");
        }

        close(client_socket);
        waitpid(-1, NULL, WNOHANG);
    }

    close(server_socket);
    return 0;
}
