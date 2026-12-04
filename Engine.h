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


















#endif