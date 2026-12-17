#ifndef GAME_H
#define GAME_H

// Engine
#include "Enums.h"
#include "Input.h"
#include "platform/SdlContext.h"
#include "platform/Window.h"
#include "renderer/Renderer.h"
#include "resources/ResourceManager.h"

namespace click {

class Game
{
public:
    // Constructor
    Game() = default;

    // Methods
    bool init();
    void run();
    void exit();

    void manualQuit();

private:
    // Methods
    void processInput();
    void update(double dt);
    void draw();

    // Members
    // Declaration order matters! members are destroyed in reverse order!
    // Textures must be destroyed before the renderer that created them.
    SdlContext m_sdl;
    Window m_window;
    Renderer m_renderer;
    ResourceManager m_resources;
    Input m_inputs;
//    SceneManager m_sceneManager;

    bool m_quit = false;
    GameState m_state = GameState::RUNNING;
};

} // click
#endif // GAME_H
