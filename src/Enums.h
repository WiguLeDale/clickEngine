#ifndef ENUMS_H
#define ENUMS_H

namespace click
{

enum class GameState
{
    RUNNING = 0,
    INVENTORY,
    MAP,
    TELEPORTER,
    MAIN_MENU,
    PAUSE,
    LOADING
};

} // click

#endif // ENUMS_H
