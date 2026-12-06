#include <stdio.h>
#include <stdlib.h>
#include "Engine.h"
   
int main() {
   Type Types[18];
   initializeTypes(Types);

   Move *Moves;
   int moveCount;
   initializeMoves(&moveCount, &Moves, Types);
   
   free(Moves);
   return 0;
} 