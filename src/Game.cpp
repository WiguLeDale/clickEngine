//---------------
#include "Game.h"
//---------------

// stl
#include <cstdint>

// SDL
#include <SDL3/SDL.h>

// Engine
#include "Constants.h"

namespace {
    constexpr uint32_t fps = 60;
    constexpr uint64_t frameTime = 1000/fps;
    constexpr double frameDt = 1.0/fps;
}

using namespace click;

// Methods ---------------------------------------------------------------------
bool Game::init()
{
    if(!m_sdl.isInitialized())
        return false;

    if(!m_window.init(gameName, windowWidth, windowHeight))
        return false;

    return m_renderer.init(m_window);
}

void Game::run()
{
    uint64_t exceededTicks = 0;

    while(!m_quit)
    {
        const uint64_t startTime = SDL_GetTicks();

        processInput();
        update(frameDt);
        draw();

        // Compute frame time
        const uint64_t elapsed = SDL_GetTicks() - startTime + exceededTicks;

        if(elapsed < frameTime)
        {
            exceededTicks = 0;
            SDL_Delay(static_cast<uint32_t>(frameTime-elapsed));
        }
        else
            exceededTicks = elapsed - frameTime;
    }
}

void Game::exit()
{

}

void Game::manualQuit()
{
    m_quit = true;
}

// Private methods -------------------------------------------------------------
void Game::processInput()
{
    m_inputs.update();

    if(m_inputs.quitRequested())
        m_quit = true;
}

void Game::update(double dt)
{
    // update every subsystem (scenes, animations...)
}

void Game::draw()
{
    m_renderer.beginFrame();
    // draw the current scene
    m_renderer.endFrame();
}
