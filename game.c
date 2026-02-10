#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "game.h"

void arxikopoiisideck(struct Card *deck) {
    int i, rank, index = 0;
    char suits[] = {'H', 'S', 'D', 'C'};
    for (i = 0; i < 4; i++) {
        for (rank = 2; rank <= 14; rank++) {
            deck[index].rank = rank;
            deck[index].suit = suits[i];
            index++;
        }
    }
    printf("Deck initialized with %d cards.\n", index);
}

void anakatemadeck(struct Card *deck, int size) {
    if (deck == NULL || size <= 0) {
        printf("The deck is empty or the size of the deck is invalid.\n");
        return;
    }
    srand((unsigned int)time(NULL));
    int j, randindex;
    for (j = 0; j < size; j++) {
        randindex = rand() % size;
        struct Card k = deck[j];
        deck[j] = deck[randindex];
        deck[randindex] = k;
    }
    printf("The deck was shuffled.\n");
}

void moirasmakarton(struct Card *deck, struct Player *player, struct Player *computer, int numberofcards) {
    if (deck == NULL || player == NULL || computer == NULL || numberofcards <= 0) {
        printf("Error: Invalid data for dealing cards.\n");
        return;
    }
    int l;
    player->deck = (struct Card *)malloc(numberofcards * sizeof(struct Card));
    computer->deck = (struct Card *)malloc(numberofcards * sizeof(struct Card));
    if (player->deck == NULL || computer->deck == NULL) {
        printf("Error: loading each player's deck");
        exit(1);
    }
    for (l = 0; l < numberofcards; l++) {
        player->deck[l] = deck[l];
        computer->deck[l] = deck[l + numberofcards];
    }
    player->deckSize = numberofcards;
    computer->deckSize = numberofcards;
    memmove(deck, deck + 2 * numberofcards, (DECK_SIZE - 2 * numberofcards) * sizeof(struct Card));
    printf("Cards dealt successfully: %d to player and %d to computer.\n", numberofcards, numberofcards);
}

void apouikeusigame(struct GameState *gamestate, const char *filename) {
    if (gamestate == NULL || filename == NULL) {
        printf("Error: Invalid data to save.\n");
        return;
    }
    int m;
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        printf("File isn't opening: %s", filename);
        return;
    }
    fprintf(file, "player name %s\n", gamestate->player.id);
    fprintf(file, "Deck\n");
    for (m = 0; m < gamestate->deckSize; m++) {
        fprintf(file, "%d %c\n", gamestate->main_deck[m].rank, gamestate->main_deck[m].suit);
    }
    fprintf(file, "Hand of player 1:\n");
    if (gamestate->player.deckSize > 0) {
        for (m = 0; m < gamestate->player.deckSize; m++) {
            fprintf(file, "%d %c\n", gamestate->player.deck[m].rank, gamestate->player.deck[m].suit);
        }
    } else {
        fprintf(file, "N/A\n");
    }
    fprintf(file, "Hand of player 2:\n");
    if (gamestate->computer.deckSize > 0) {
        for (m = 0; m < gamestate->computer.deckSize; m++) {
            fprintf(file, "%d %c\n", gamestate->computer.deck[m].rank, gamestate->computer.deck[m].suit);
        }
    } else {
        fprintf(file, "N/A\n");
    }
    fprintf(file, "Rounds completed: %d\n", gamestate->rounds);
    fprintf(file, "score player 1 %d\n", gamestate->player.score);
    fprintf(file, "score player 2 %d\n", gamestate->computer.score);
    fclose(file);
    printf("Game state successfully saved to file: %s\n", filename);
}

void fortosigame(struct GameState *gamestate, const char *filename) {
    if (gamestate == NULL || filename == NULL) {
        printf("Error: Invalid data to save.\n");
        return;
    }
    int i;
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("File isn't opening");
        return;
    }
    char buffer[100];
    if (fgets(buffer, sizeof(buffer), file) != NULL) {
        sscanf(buffer, "player name:%s\n", gamestate->player.id);
    }
    if (fgets(buffer, sizeof(buffer), file) != NULL && strcmp(buffer, "Deck:\n") == 0) {
        int i = 0;
        while (i < DECK_SIZE && fscanf(file, "%d %c\n", &gamestate->main_deck[i].rank, &gamestate->main_deck[i].suit) == 2) {
            i++;
        }
        gamestate->deckSize = i;
    }
    if (fgets(buffer, sizeof(buffer), file) != NULL && strcmp(buffer, "Hand player 1:\n") == 0) {
        gamestate->player.deck = (struct Card *)malloc(DECK_SIZE * sizeof(struct Card));
        if (gamestate->player.deck == NULL) {
            printf("Error: loading memory.\n");
            fclose(file);
            return;
        }
        int count = 0;
        while (fscanf(file, "%d %c\n", &gamestate->player.deck[count].rank, &gamestate->player.deck[count].suit) == 2) {
            count++;
        }
        gamestate->player.deckSize = count;
    } else {
        gamestate->player.deckSize = 0;
    }
    if (fgets(buffer, sizeof(buffer), file) != NULL && strcmp(buffer, "Hand player 2:\n") == 0) {
        gamestate->computer.deck = (struct Card *)malloc(DECK_SIZE * sizeof(struct Card));
        if (gamestate->computer.deck == NULL) {
            printf("Error: loading memory.\n");
            fclose(file);
            return;
        }
        int count = 0;
        while (fscanf(file, "%d %c\n", &gamestate->computer.deck[count].rank, &gamestate->computer.deck[count].suit) == 2) {
            count++;
        }
        gamestate->computer.deckSize = count;
    } else {
        gamestate->computer.deckSize = 0;
    }
    if (fgets(buffer, sizeof(buffer), file) != NULL) {
        sscanf(buffer, "Rounds completed: %d\n", &gamestate->rounds);
    }
    if (fgets(buffer, sizeof(buffer), file) != NULL) {
        sscanf(buffer, "score player 1: %d\n", &gamestate->player.score);
    }
    if (fgets(buffer, sizeof(buffer), file) != NULL) {
        sscanf(buffer, "Score player 2: %d\n", &gamestate->computer.score);
    }
    fclose(file);
    printf("Game state successfully loaded from file: %s\n", filename);
    if (gamestate->rounds == 0) {
        printf("There are no rounds that have been played. New game has started\n");
    } else {
        printf("We continue the game... Round %d\n", gamestate->rounds + 1);
    }
}

void paixnidi(struct Player *player, struct Player *computer, struct GameState *gamestate, struct Player *players, int playercount) {
    static int conflictcount = 0;
    int i;
    if (player->deckSize == 0 || computer->deckSize == 0) {
        printf("The game ended. One of the players is out.\n");
        return;
    }
    printf("Reveal player 1 card: %d %c", player->deck[0].rank, player->deck[0].suit);
    printf("\n");
    printf("Reveal player 2 card: %d %c", computer->deck[0].rank, computer->deck[0].suit);
    printf("\n");
    if (player->deck[0].rank > computer->deck[0].rank) {
        printf("Player 1 wins!\n");
        player->score += 3;
        computer->score -= 1;
        for (i = 0; i < playercount; i++) {
            if (strcmp(players[i].id, player->id) == 0) {
                players[i].score = player->score;
            }
            if (strcmp(players[i].id, computer->id) == 0) {
                players[i].score = computer->score;
            }
        }
        struct Card *tempDeck = (struct Card *)realloc(player->deck, (player->deckSize + 2) * sizeof(struct Card));
        if (tempDeck != NULL) {
            player->deck = tempDeck;
            player->deck[player->deckSize] = player->deck[0];
            player->deck[player->deckSize + 1] = computer->deck[0];
            player->deckSize += 2;
        } else {
            printf("Error: loading memory\n");
        }
        conflictcount = 0;
    } else if (player->deck[0].rank < computer->deck[0].rank) {
        printf("Player 2 wins!\n");
        computer->score += 3;
        player->score -= 1;
        for (i = 0; i < playercount; i++) {
            if (strcmp(players[i].id, player->id) == 0) {
                players[i].score = player->score;
            }
            if (strcmp(players[i].id, computer->id) == 0) {
                players[i].score = computer->score;
            }
        }
        struct Card *tempDeck = (struct Card *)realloc(computer->deck, (computer->deckSize + 2) * sizeof(struct Card));
        if (tempDeck != NULL) {
            computer->deck = tempDeck;
            computer->deck[computer->deckSize] = computer->deck[0];
            computer->deck[computer->deckSize + 1] = player->deck[0];
            computer->deckSize += 2;
        } else {
            printf("Error: loading memory\n");
        }
        conflictcount = 0;
    } else {
        printf("It's a tie!\n");
        struct Card *tempDeck = (struct Card *)realloc(gamestate->main_deck, (gamestate->deckSize + 2) * sizeof(struct Card));
        if (tempDeck != NULL) {
            gamestate->main_deck = tempDeck;
            gamestate->main_deck[gamestate->deckSize] = player->deck[0];
            gamestate->main_deck[gamestate->deckSize + 1] = computer->deck[0];
            gamestate->deckSize += 2;
        } else {
            printf("Error: loading memory\n");
        }
        conflictcount++;
        if (conflictcount > 3) {
            printf("We have a conflict.\n");
            sygrouseis(&conflictcount, player, computer);
        }
    }
    memmove(player->deck, player->deck + 1, (player->deckSize - 1) * sizeof(struct Card));
    player->deckSize--;
    memmove(computer->deck, computer->deck + 1, (computer->deckSize - 1) * sizeof(struct Card));
    computer->deckSize--;
}

void sygrouseis(int *conflictcount, struct Player *player, struct Player *computer) {
    if (*conflictcount >= 3) {
        printf("3 consecutive clashes, so shuffle decks\n");
        if (player->deck != NULL && player->deckSize > 0) {
            anakatemadeck(player->deck, player->deckSize);
        }
        if (computer->deck != NULL && computer->deckSize > 0) {
            anakatemadeck(computer->deck, computer->deckSize);
        }
        *conflictcount = 0;
    }
}

void dimiourgialogariasmou(struct Player *player) {
    char buffer[100];
    printf("Input your name: ");
    scanf("%77s", buffer);
    player->id = (char *)malloc((strlen(buffer) + 1) * sizeof(char));
    if (player->id == NULL) {
        printf("Memory error");
        exit(1);
    }
    strcpy(player->id, buffer);
    player->deck = NULL;
    player->deckSize = 0;
    player->score = 0;
    printf("The account was successfully created for the player: %s\n", player->id);
}

int sygrisi(const void *a, const void *b) {
    const struct Player *playerA = (struct Player *)a;
    const struct Player *playerB = (struct Player *)b;
    return strcmp(playerA->id, playerB->id);
}

int sygrisi_score(const void *a, const void *b) {
    const struct Player *playerA = (struct Player *)a;
    const struct Player *playerB = (struct Player *)b;
    return playerB->score - playerA->score;
}

void quicksortplayers(struct Player players[], int left, int right) {
    if (left < right) {
        int pivotindex = partition(players, left, right);
        quicksortplayers(players, left, pivotindex - 1);
        quicksortplayers(players, pivotindex + 1, right);
    }
}

int partition(struct Player players[], int left, int right) {
    struct Player pivot = players[right];
    int i = left - 1, j;
    for (j = left; j < right; j++) {
        if (strcmp(players[j].id, pivot.id) <= 0) {
            i++;
            struct Player temp = players[i];
            players[i] = players[j];
            players[j] = temp;
        }
    }
    struct Player temp = players[i + 1];
    players[i + 1] = players[right];
    players[right] = temp;
    return i + 1;
}

int binarysearch(struct Player *players, int n, const char *id) {
    int left = 0, right = n - 1;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        int cmp = strcmp(players[mid].id, id);
        if (cmp == 0) {
            return mid;
        } else if (cmp < 0) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }
    return -1;
}
