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
  
   RoundLog log;
   for (int r = 0; r < 3; r++) {
      playRound(&Player1, &Player2, &log, r + 1);
      printf("%d: %s\n", log.roundNumber, log.summary);
   }
   freeMemory(Moves, Pokemons);

   return 0;
} 