// clickEngine
#include "Game.h"

int main()
{
    click::Game game;

    if(!game.init())
        return 1;

    game.run();

    return 0;
}
