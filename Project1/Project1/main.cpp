#include <SFML/Graphics.hpp>
#include "Game.h"
#include<time.h>

int main()
{
    srand(static_cast<unsigned>(time(nullptr))); // random seed

    Game game;  // create game
    game.run(); // start loop

    return 0;   // exit
}
