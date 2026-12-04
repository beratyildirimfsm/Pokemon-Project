#include <stdio.h>
#include <stdlib.h>
#include "Engine.h"

void initializeTypes(Type types[]){
    FILE* file = fopen("types.txt", "r");
    if (file == NULL){
        printf("Error opening types.txt file.\n");
        exit(1);
    }
    for(int i = 0; i < 18; i++){
        fscanf(file, "%s", types[i].name);
        for(int j=0; j<18; j++){
            fscanf(file, "%s %f", types[i].effects[j].defName, &types[i].effects[j].multiplier);
        }

    }
    fclose(file);
}

