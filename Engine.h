#ifndef ENGINE_H
#define ENGINE_H
#include <stdio.h>
#include <string.h>

typedef struct TypeEffect {
    char atkName[40];
    char defName[40];
    float multiplier;
} TypeEffect;

typedef struct Type {
    char name[40];
    TypeEffect effects[19];
    
} Type;

enum category {Physical_Attack, Special_Attack};

typedef struct Move{
    char name[40];
    Type type;
    enum category category;
    float power;
    int range;
} Move;

typedef struct Position {
    int x;
    int y;    
} Position;

typedef struct Pokemon {
    char name[40];
    Type types[2];
    int maxHP;
    int currentHP;
    int attack;
    int defense;
    int spAtk;
    int spDef;
    int speed;
    Move moves[4];
} Pokemon;

typedef struct Player {
    char name[40];
    Pokemon Pokemons[6];
    int currentIndex;
    Position position;
} Player;

typedef struct RoundLog {
    int roundNumber;
    char summary[200];
} RoundLog;

void initializeTypes(Type Types[]);
void initializeMoves(int *moveCount, Move **Moves, Type Types[]);
void initializePokemons(int *pokemonCount, Pokemon **Pokemons, Type Types[], Move *Moves, int moveCount);
void initialize(Type Types[], Move **Moves, int *moveCount, Pokemon **Pokemons, int *pokemonCount, Player *Player1, Player *Player2);

int calculateDistance(Position a, Position b);
void printBoard(Player *Player1, Player *Player2);

void freeMemory(Move *Moves, Pokemon *Pokemons);

int readNumber(int min, int max);
int askChoice(Player *Player);
void playRound(Player *Player1, Player *Player2, RoundLog *log, int roundNumber);

void askDetails(Player *me, Player *other, int choice, int *pick, Position *target);
void movePlayer(Player *me, Player *other, int choice, Position target);

float typeEffect(Type from, Type to);
void attackOnce(Player *attacker, Player *defender, int pick, char text[]);
void applyDamage(Player *Player1, Player *Player2, int choice1, int pick1, int choice2, int pick2, char text1[], char text2[]);

void describeAction(Player *me, int choice, Position target, char text[]);
void checkFaint(Player *me, char text[]);

int hasAlive(Player *me);
void game(Player *Player1, Player *Player2);
#endif