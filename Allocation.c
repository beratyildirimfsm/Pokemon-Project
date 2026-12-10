#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "Engine.h"

void initializeTypes(Type Types[]){
    FILE *file = fopen("types.txt", "r");
    if (file == NULL){
        printf("Error opening types.txt file.\n");
        exit(1);
    }
    for(int i = 0; i < 18; i++){
        fscanf(file, "%s", Types[i].name);
        for(int j=0; j<18; j++){
            fscanf(file, "%s %f", Types[i].effects[j].defName, &Types[i].effects[j].multiplier);
            strcpy(Types[i].effects[j].atkName, Types[i].name);
        }
        strcpy(Types[i].effects[18].atkName, Types[i].name);
        strcpy(Types[i].effects[18].defName, "None");
        Types[i].effects[18].multiplier = 1;
    }
    fclose(file);
}

void initializeMoves(int *moveCount, Move **Moves, Type Types[]){
    char line[256];
    int count = 0;
    FILE *fptr = fopen("moves.txt", "r");
    if(fptr == NULL){
        printf("Error opening moves.txt file. The program will now exit.\n");
        exit(1);
    }
    while(fgets(line, sizeof(line), fptr) != NULL){
        count++;
    }
    *moveCount = count;

    Move *list;
    list = (Move *)malloc(count * sizeof(Move));
    if (list == NULL) {
    printf("Memory is not allocated. The program will now exit.\n");
    exit(1);
}   
    char typeName[40];
    char categoryName[40];
    rewind(fptr);
    for(int i=0; i<count; i++){
        fscanf(fptr, "%s %s %s %f", list[i].name, typeName, categoryName, &list[i].power);
        for(int j=0; j<18; j++){
            if(strcmp(typeName, Types[j].name) == 0){
                list[i].type = Types[j];
            }
        }
        if(strcmp(categoryName, "Physical")==0){
            list[i].category = Physical_Attack;
            list[i].range = 2;
        } else {    
            list[i].category = Special_Attack;
            list[i].range = 4; 
        }

    }
    *Moves = list;
    fclose(fptr); 
}

    void initializePokemons(int *pokemonCount, Pokemon **Pokemons, Type Types[], Move *Moves, int moveCount){
    char line[256];
    int count = 0;
    FILE *tr = fopen("pokemon.txt", "r");
    if(tr == NULL){
        printf("Error opening pokemon.txt file. The program will now exit.\n");
        exit(1);
    }
    while(fgets(line, sizeof(line), tr) != NULL){
        count++;
    }
    *pokemonCount = count;

    Pokemon *list;
    list = (Pokemon *)malloc(count * sizeof(Pokemon));
    if (list == NULL) {
    printf("Memory is not allocated. The program will now exit.\n");
    exit(1);
}   
    char type1Name[40];
    char type2Name[40];
    rewind(tr);
    for(int i=0; i<count; i++){
        fscanf(tr, "%s %s %s %d %d %d %d %d %d", list[i].name, type1Name, type2Name, &list[i].maxHP, &list[i].attack, &list[i].defense, &list[i].spAtk, &list[i].spDef, &list[i].speed);
        list[i].currentHP = list[i].maxHP;
        for(int j=0; j<18; j++){
            if(strcmp(type1Name, Types[j].name) == 0){
                list[i].types[0] = Types[j];
            }
            
            if(strcmp(type2Name, Types[j].name) == 0){
                list[i].types[1] = Types[j];
            }
        }       
                if(strcmp(type2Name, "-") == 0){
                strcpy(list[i].types[1].name, "None");
                for (int k = 0; k < 19; k++) {
                list[i].types[1].effects[k].multiplier = 1;
                }
            }
            int chosen[4];
            int m = 0;
            while (m<4)
            {
                int index= rand() % moveCount;
                int same = 0;
                for(int k=0; k<m; k++){
                    if(chosen[k] == index){
                        same=1;
                    }
                }
                if(same==0){
                    chosen[m]=index;
                    list[i].moves[m] = Moves[index];
                    m++;
                }
            }
            
    }
    *Pokemons = list;
    fclose(tr);
}

void initialize(Type Types[], Move **Moves, int *moveCount, Pokemon **Pokemons, int *pokemonCount, Player *Player1, Player *Player2){
    srand(time(NULL));
    initializeTypes(Types);
    initializeMoves(moveCount, Moves, Types);
    initializePokemons(pokemonCount, Pokemons, Types, *Moves, *moveCount);

    Pokemon *list = *Pokemons;
    int count = *pokemonCount;

    strcpy(Player1->name, "PlayerA");
    Player1->currentIndex = 1;
    Player1->position.x = 0;
    Player1->position.y = 4;

    int chosen[12];
    int m = 0;
    while (m < 6) {
        int index = rand() % count;
        int same = 0;
        for (int k = 0; k < m; k++) {
            if (chosen[k] == index) {
                same = 1;
            }
        }
        if (same == 0) {
            chosen[m] = index;
            Player1->Pokemons[m] = list[index];
            m++;
        }
    }

    strcpy(Player2->name, "PlayerB");
    Player2->currentIndex = 1;
    Player2->position.x = 9;
    Player2->position.y = 4;

    m = 6;
    while (m < 12) {
        int index = rand() % count;
        int same = 0;
        for (int k = 0; k < m; k++) {
            if (chosen[k] == index) {
                same = 1;
            }
        }
        if (same == 0) {
            chosen[m] = index;
            Player2->Pokemons[m-6] = list[index];
            m++;
        }
    }
}

int calculateDistance(Position a, Position b) {
    int dx = a.x - b.x;
    if (dx < 0) {
        dx = -dx;
    }
    int dy = a.y - b.y;
    if (dy < 0) {
        dy = -dy;
    }
    return dx + dy;
}
void printBoard(Player *Player1, Player *Player2) {
    printf("  0 1 2 3 4 5 6 7 8 9\n");
    for (int y = 0; y < 10; y++) {
        printf("%d", y);
        for (int x = 0; x < 10; x++) {
            if (x == Player1->position.x && y == Player1->position.y) {
                printf(" 1");
            } else if (x == Player2->position.x && y == Player2->position.y) {
                printf(" 2");
            } else {
                printf(" .");
            }
        }
        printf("\n");
    }
    int i1 = Player1->currentIndex - 1;
    int i2 = Player2->currentIndex - 1;
    printf("1: %s HP %d/%d (%d,%d)\n", Player1->Pokemons[i1].name, Player1->Pokemons[i1].currentHP, Player1->Pokemons[i1].maxHP, Player1->position.x, Player1->position.y);
    printf("2: %s HP %d/%d (%d,%d)\n", Player2->Pokemons[i2].name, Player2->Pokemons[i2].currentHP, Player2->Pokemons[i2].maxHP, Player2->position.x, Player2->position.y);
    printf("Distance: %d\n", calculateDistance(Player1->position, Player2->position));
}

    void freeMemory(Move *Moves, Pokemon *Pokemons) {
    free(Moves);
    free(Pokemons);
}

    int askChoice(Player *Player) {
     int choice;
        printf("%s, choose your action:\n", Player->name);
        printf("1 - Attack\n");
         printf("2 - Change Pokemon\n");
         printf("3 - Move\n");
        choice = readNumber(1, 3);    
    return choice;
}

    void playRound(Player *Player1, Player *Player2, RoundLog *log, int roundNumber) {
    printBoard(Player1, Player2);

    int choice1 = askChoice(Player1);
    int choice2 = askChoice(Player2);

    int pick1 = 0;
    int pick2 = 0;
    Position target1 = Player1->position;
    Position target2 = Player2->position;

    askDetails(Player1, Player2, choice1, &pick1, &target1);
    askDetails(Player2, Player1, choice2, &pick2, &target2);

    if (choice1 == 2) {
        Player1->currentIndex = pick1;
    }
    if (choice2 == 2) {
        Player2->currentIndex = pick2;
    }

    int speed1 = Player1->Pokemons[Player1->currentIndex - 1].speed;
    int speed2 = Player2->Pokemons[Player2->currentIndex - 1].speed;

    if (speed1 >= speed2) {
        movePlayer(Player1, Player2, choice1, target1);
        movePlayer(Player2, Player1, choice2, target2);
    } else {
        movePlayer(Player2, Player1, choice2, target2);
        movePlayer(Player1, Player2, choice1, target1);
    }

    char text1[90] = "";
    char text2[90] = "";
        describeAction(Player1, choice1, target1, text1);
        describeAction(Player2, choice2, target2, text2);

     applyDamage(Player1, Player2, choice1, pick1, choice2, pick2, text1, text2);

     checkFaint(Player1, text1);
     checkFaint(Player2, text2);

     log->roundNumber = roundNumber;
        sprintf(log->summary, "%s - %s", text1, text2);
    }
    void askDetails(Player *me, Player *other, int choice, int *pick, Position *target) {
    int i = me->currentIndex - 1;
        if (choice == 1) {
            for (int k = 0; k < 4; k++) {
                printf("%d - %s (range %d)\n", k + 1, me->Pokemons[i].moves[k].name, me->Pokemons[i].moves[k].range);
        }
        printf("Please select a move: ");
        *pick = readNumber(1, 4);
    } else if (choice == 2) {
        for (int k = 0; k < 6; k++) {
            if (me->Pokemons[k].currentHP > 0) {
                printf("%d - %s\n", k + 1, me->Pokemons[k].name);
            }
        }
        printf("Please select a Pokemon to switch: ");
            *pick = readNumber(1, 6);
            while (me->Pokemons[*pick - 1].currentHP <=0) {
                printf("That Pokemon has died. Please select another Pokemon: ");
                *pick = readNumber(1, 6);
            }
    } else {
        int valid = 0;
        while (valid == 0) {
            printf("Please enter target x and y: ");
            target->x = readNumber(0, 9); 
            target->y = readNumber(0, 9);
            int d = calculateDistance(me->position, *target);
            if (target->x >= 0 && target->x <= 9 && target->y >= 0 && target->y <= 9 && d >= 1 && d <= 3 && (target->x != other->position.x || target->y != other->position.y)) {
                valid = 1;
            }
        }
    }
}
    void movePlayer(Player *me, Player *other, int choice, Position target) {
        if (choice == 3) {
           if (target.x == other->position.x && target.y == other->position.y) {
            printf("%s cannot move, the cell is taken.\n", me->name);
        } else {
            me->position = target;
        }
    }
}

float typeEffect(Type from, Type to) {
    for (int k = 0; k < 19; k++) {
        if (strcmp(from.effects[k].defName, to.name) == 0) {
            return from.effects[k].multiplier;
        }
    }
    return 1;
}

void attackOnce(Player *attacker, Player *defender, int pick, char text[]) {
    Pokemon *a = &attacker->Pokemons[attacker->currentIndex - 1];
    Pokemon *d = &defender->Pokemons[defender->currentIndex - 1];
    Move move = a->moves[pick - 1];

    int distance = calculateDistance(attacker->position, defender->position);
    if (distance > move.range) {
        printf("%s is out of range! (distance %d, range %d)\n", move.name, distance, move.range);
        sprintf(text, "%s missed with %s", a->name, move.name);
    } else {
        float attack;
        float defense;
        if (move.category == Physical_Attack) {
            attack = a->attack;
            defense = d->defense;
        } else {
            attack = a->spAtk;
            defense = d->spDef;
        }
        float rate1 = typeEffect(move.type, d->types[0]);
        float rate2 = typeEffect(move.type, d->types[1]);
        float bonus = 1;
        if (strcmp(move.type.name, a->types[0].name) == 0 || strcmp(move.type.name, a->types[1].name) == 0) {
            bonus = 1.5;
        }
        int damage = move.power * attack / defense * rate1 * rate2 * bonus;
        d->currentHP = d->currentHP - damage;
        sprintf(text, "%s used %s (%d damage)", a->name, move.name, damage);
    }
}

void applyDamage(Player *Player1, Player *Player2, int choice1, int pick1, int choice2, int pick2, char text1[], char text2[]) {
    Pokemon *t1 = &Player1->Pokemons[Player1->currentIndex - 1];
    Pokemon *t2 = &Player2->Pokemons[Player2->currentIndex - 1];

    if (t1->speed >= t2->speed) {
        if (choice1 == 1) {
            attackOnce(Player1, Player2, pick1, text1);
        }
        if (choice2 == 1 && t2->currentHP > 0) {
            attackOnce(Player2, Player1, pick2, text2);
        }
    } else {
        if (choice2 == 1) {
            attackOnce(Player2, Player1, pick2, text2);
        }
        if (choice1 == 1 && t1->currentHP > 0) {
            attackOnce(Player1, Player2, pick1, text1);
        }
    }
}

void describeAction(Player *me, int choice, Position target, char text[]) {
    Pokemon *t = &me->Pokemons[me->currentIndex - 1];
    if (choice == 2) {
        sprintf(text, "%s switched to %s", me->name, t->name);
    } else if (choice == 3) {
        if (me->position.x == target.x && me->position.y == target.y) {
            sprintf(text, "%s moved to (%d,%d)", t->name, target.x, target.y);
        } else {
            sprintf(text, "%s could not move", t->name);
        }
    }
}

    void checkFaint(Player *me, char text[]) {
         Pokemon *t = &me->Pokemons[me->currentIndex - 1];
            if (t->currentHP <= 0) {
              printf("%s fainted!\n", t->name);
              if (strlen(text) == 0) {
            sprintf(text, "%s fainted", t->name);
        }
        int found = 0;
        for (int k = 0; k < 6; k++) {
            if (found == 0 && me->Pokemons[k].currentHP > 0) {
                me->currentIndex = k + 1;
                found = 1;
            }
        }
    }
}

int hasAlive(Player *me) {
    int alive = 0;
    for (int k = 0; k < 6; k++) {
        if (me->Pokemons[k].currentHP > 0) {
            alive = 1;
        }
    }
    return alive;
}

    void game(Player *Player1, Player *Player2) {
        RoundLog *history = NULL;
        int roundCount = 0;

        while (hasAlive(Player1) == 1 && hasAlive(Player2) == 1) {
            RoundLog *temp = (RoundLog *)realloc(history, (roundCount + 1) * sizeof(RoundLog));
             if (temp == NULL) {
                printf("Memory is not allocated. The program will now exit.\n");
                free(history);
                exit(1);
        }
        history = temp;
        playRound(Player1, Player2, &history[roundCount], roundCount + 1);
        roundCount++;
    }

            if (hasAlive(Player1) == 1) {
            printf("%s wins!\n", Player1->name);
            } else {
                printf("%s wins!\n", Player2->name);
    }

            printf("Battle history:\n");
        for (int i = 0; i < roundCount; i++) {
        printf("Round %d: %s\n", history[i].roundNumber, history[i].summary);
    }
    free(history);
}

    int readNumber(int min, int max) {
    int number;
    while (1) {
        int result = scanf("%d", &number);
        if (result == EOF) {
            printf("\nInput ended. The program will now exit.\n");
            exit(1);
        }
        if (result == 1 && number >= min && number <= max) {
            return number;
        }
        printf("Invalid input. Please enter a number between %d and %d.\n", min, max);
        int c = getchar();
        while (c != '\n' && c != EOF) {
            c = getchar();
        }
    }
}