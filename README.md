# What is this game
Its a game built in C++ using opengl framework, It allows you to upload any image and it will put your image as a 
2D charater running towards you while you try to run from it.

The game is not completed yet and i am still working on it, i uploaded this unfinished version so i don't lose the game if anything happens.

# How to run the game?
Simply just open the pre-compiled file called "cutable.exe".

# How to compile the game?
Run this command in the game directory:
```
g++ -g -std=c++17 -I./include -L./lib ./src/glad.c ./src/*.cpp -lglfw3dll -o ./cutable.exe
```
