#include <stdio.h>
#include <stdlib.h>
#include "Engine.h"
   
int main() {
   Type Types[18];

   Move *Moves;
   int moveCount;

   Pokemon *Pokemons;
   int pokemonCount;

   Player Player1;
   Player Player2;
   initialize(Types, &Moves, &moveCount, &Pokemons, &pokemonCount, &Player1, &Player2);

   playRound(&Player1, &Player2);
   
   freeMemory(Moves, Pokemons);


   return 0;
} 