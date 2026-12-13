#ifndef GAME_H
#define GAME_H

// game
#include "Input.h"
#include "Enums.h"


namespace click {

class Game
{
public:
    // constructor
    Game();
    ~Game();

    // Methods
    bool init();
    void run();
    void exit();

    void manualQuit();

private:
    bool m_quit = false;
    GameState m_state = GameState::RUNNING;
    Input m_inputs;
//    SceneManager m_sceneManager;
//    Renderer m_renderer;
};

} // click
#endif // GAME_H
