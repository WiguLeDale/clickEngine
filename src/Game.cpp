//---------------
#include "Game.h"
//---------------

// stl
#include <algorithm>
#include <cstdint>

// SDL
#include <SDL3/SDL.h>

// Engine
#include "Constants.h"

namespace {

constexpr uint64_t nsPerSecond = 1'000'000'000;
constexpr uint64_t updatesPerSecond = 60;
constexpr uint64_t fixedStepNs = nsPerSecond / updatesPerSecond;
constexpr double fixedDt = 1.0 / static_cast<double>(updatesPerSecond);

// Upper bound on the time fed to the logic in one frame: after a hiccup
// (window dragged, loading...), the game slows down instead of jumping ahead.
constexpr uint64_t maxFrameNs = nsPerSecond / 4;

// Fallback pacing when vertical synchronisation is unavailable: sleep until
// one fixed step has elapsed since the start of the frame.
void waitForNextFrame(uint64_t frameStartNs)
{
    const uint64_t frameDurationNs = SDL_GetTicksNS() - frameStartNs;

    if(frameDurationNs < fixedStepNs)
        SDL_DelayPrecise(fixedStepNs - frameDurationNs);
}

} // anonymous

using namespace click;

// Methods ---------------------------------------------------------------------
bool Game::init()
{
    if(!m_sdl.isInitialized())
        return false;

    if(!m_window.init(gameName, windowWidth, windowHeight))
        return false;

    return m_renderer.init(m_window, logicalWidth, logicalHeight);
}

void Game::run()
{
    uint64_t previousTimeNs = SDL_GetTicksNS();
    uint64_t accumulatedNs = 0;

    while(!m_quit)
    {
        const uint64_t frameStartNs = SDL_GetTicksNS();
        accumulatedNs += std::min(frameStartNs - previousTimeNs, maxFrameNs);
        previousTimeNs = frameStartNs;

        processInput();

        while(accumulatedNs >= fixedStepNs)
        {
            update(fixedDt);
            // Only now are "pressed"/"released" consumed: with a fast display,
            // some frames run no update at all and must not lose them.
            m_inputs.clearInputsForFrame();
            accumulatedNs -= fixedStepNs;
        }

        draw();

        // With vertical synchronisation, SDL_RenderPresent already waited.
        if(!m_renderer.isVSyncEnabled())
            waitForNextFrame(frameStartNs);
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
    SDL_Event event;

    while(SDL_PollEvent(&event))
    {
        m_renderer.toLogicalCoordinates(event);
        m_inputs.processEvent(event);
    }

    if(m_inputs.quitRequested())
        m_quit = true;
}

void Game::update([[maybe_unused]] double dt)
{
    // update every subsystem (scenes, animations...)
}

void Game::draw()
{
    m_renderer.beginFrame();
    // draw the current scene
    m_renderer.endFrame();
}
