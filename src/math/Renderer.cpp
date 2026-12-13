//-------------------
#include "Renderer.h"
//-------------------

#include "../Constants.h"

// namespaces used
using namespace click;


// Constructor -----------------------------------------------------------------
Renderer::Renderer(int32_t screenWidth, int32_t screenHeight)
{
    m_window = SDL_CreateWindow(gameName.c_str(),
                                m_screenWidth,
                                m_screenHeight,
                                SDL_WINDOW_RESIZABLE);
    m_renderer = SDL_CreateRenderer(m_window,"Renderer");

    SDL_SetRenderDrawColor(m_renderer, 0, 0, 0, 255);
    SDL_RenderClear(m_renderer);
    SDL_RenderPresent(m_renderer);
}

Renderer::~Renderer()
{
    SDL_DestroyRenderer(m_renderer);
    SDL_DestroyWindow(m_window);
}

// Methods -----------------------------------------------------------------
