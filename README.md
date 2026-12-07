# Pokemon-Project

Pokemon-Project is a Pokemon themed text-based strategy game.
The main idea of this project is a battle that takes place on a 10×10 board: the active Pokemon of each player stands on a cell
of the board, Pokemons can move around, and an attack only hits if the defender is within
the range of the selected move.

### How to Compile
```
gcc -Wall -Werror -Wextra *.c -o project
```

### How to Run
```
./project
```

### Note
The function that plays one round is named `playRound` instead of `round` because `round` is already a C library function and the compile command above with `-Werror` does not allow using that name again.