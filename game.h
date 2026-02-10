#ifndef GAME_H
#define GAME_H

#define DECK_SIZE 52

struct Card {
    int rank;
    char suit;
};

struct Player {
    char *id;
    struct Card *deck;
    int deckSize;
    int score;
};

struct GameState {
    struct Card *main_deck;
    struct Player player;
    struct Player computer;
    int deckSize;
    int rounds;
};

void arxikopoiisideck(struct Card *deck);
void anakatemadeck(struct Card *deck, int size);
void moirasmakarton(struct Card *deck, struct Player *player, struct Player *computer, int numberofcards);
void apouikeusigame(struct GameState *gamestate, const char *filename);
void fortosigame(struct GameState *gamestate, const char *filename);
void paixnidi(struct Player *player, struct Player *computer, struct GameState *gamestate, struct Player *players, int playercount);
void sygrouseis(int *conflictCount, struct Player *player, struct Player *computer);
void dimiourgialogariasmou(struct Player *player);
int sygrisi(const void *a, const void *b);
int sygrisi_score(const void *a, const void *b);
void quicksortplayers(struct Player players[], int left, int right);
int partition(struct Player players[], int left, int right);
int binarysearch(struct Player *players, int n, const char *id);

#endif
