// clickEngine
#include "Game.h"

int main(int argc,char* argv[])
{
    click::Game game;

    if(!game.init())
        return 1;

    game.run();

    return 0;
}
