#include <stdio.h>
#include <stdlib.h>
#include "Engine.h"
   
int main() {
   Type Types[18];
   initializeTypes(Types);
/* printf("%s\n", Types[1].name);  test kodu
   printf("%s %.1f\n", Types[1].effects[2].defName, Types[1].effects[2].multiplier);
   printf("%s\n", Types[1].effects[2].atkName);
   printf("%s %s %.1f\n", Types[1].effects[18].atkName, Types[1].effects[18].defName,Types[1].effects[18].multiplier);
*/
   Move *Moves;
   int moveCount;
   initializeMoves(&moveCount, &Moves);
   printf("%d\n", moveCount);


   printf("%s %.1f\n", Moves[0].name, Moves[0].power);
   printf("%s %.1f\n", Moves[moveCount - 1].name, Moves[moveCount - 1].power);
   
   free(Moves);
   return 0;
} 