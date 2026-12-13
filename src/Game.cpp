//---------------
#include "Game.h"
//---------------

// stl
#include <stdint.h>

// SDL
#include <SDL3/SDL.h>
#include "Input.h"

namespace {
    constexpr uint32_t fps = 60;
    constexpr uint64_t frameTime = 1000/fps;
}

using namespace click;

// Methods ---------------------------------------------------------------------
Game::Game()
{
    SDL_InitSubSystem(SDL_INIT_EVENTS);
}

Game::~Game()
{
    SDL_Quit();
}

bool click::Game::init()
{
    // init
    return true;
}

void click::Game::run()
{
    uint64_t exceededTicks = 0;

    /// Game loop
    while(!m_quit)
    {
        const uint64_t startTime = SDL_GetTicks();

        ///Handle inputs
        m_inputs.update();

        if(m_inputs.quitRequested())
            m_quit = true;

        /// update : update every subsystem
        /// draw to screen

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

void click::Game::exit()
{

}

void Game::manualQuit()
{
    m_quit = true;
}
