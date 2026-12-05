#include <stdio.h>
#include <stdlib.h>
#include <string.h>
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

void initializeMoves(int *moveCount, Move **Moves){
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
    }
    *Moves = list;
    fclose(fptr);
}    

