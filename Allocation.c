#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Engine.h"

void initializeTypes(Type Types[]){
    FILE* file = fopen("types.txt", "r");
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

