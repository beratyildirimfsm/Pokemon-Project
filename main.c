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
   
   printf("%d\n", pokemonCount);
   printf("%s %s %s %d %d %d\n", Pokemons[0].name, Pokemons[0].types[0].name, Pokemons[0].types[1].name, Pokemons[0].maxHP, Pokemons[0].currentHP, Pokemons[0].speed);
   printf("%s %s %s %d %d %d\n", Pokemons[3].name, Pokemons[3].types[0].name, Pokemons[3].types[1].name, Pokemons[3].maxHP, Pokemons[3].currentHP, Pokemons[3].speed);
   printf("%f\n", Pokemons[3].types[1].effects[0].multiplier);
   printf("%s %s %s %s\n", Pokemons[0].moves[0].name, Pokemons[0].moves[1].name, Pokemons[0].moves[2].name, Pokemons[0].moves[3].name);

   free(Moves);
   free(Pokemons);


   return 0;
} 