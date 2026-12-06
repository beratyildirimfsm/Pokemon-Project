#include <stdio.h>
#include <stdlib.h>
#include "Engine.h"
   
int main() {
   Type Types[18];
   initializeTypes(Types);

   Move *Moves;
   int moveCount;
   initializeMoves(&moveCount, &Moves, Types);

   Pokemon *Pokemons;
   int pokemonCount;
   initializePokemons(&pokemonCount, &Pokemons, Types, Moves, moveCount);
   
   free(Moves);
   free(Pokemons);


   return 0;
} 