#include <stdio.h>
#include "Engine.h"
   
int main() {
   Type Types[18];
   initializeTypes(Types);
/* printf("%s\n", Types[1].name);  test kodu
   printf("%s %.1f\n", Types[1].effects[2].defName, Types[1].effects[2].multiplier);
   printf("%s\n", Types[1].effects[2].atkName);
   printf("%s %s %.1f\n", Types[1].effects[18].atkName, Types[1].effects[18].defName,Types[1].effects[18].multiplier);
*/
   int moveCount;
   initializeMoves(&moveCount);
   printf("%d\n", moveCount);
   

   


   return 0;
} 