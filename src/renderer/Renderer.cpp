//-------------------
#include "Renderer.h"
//-------------------

// Engine
#include "Constants.h"

// namespaces used
using namespace click;

// Destructor ------------------------------------------------------------------
Renderer::~Renderer()
{
    shutdown();
}

// Methods ---------------------------------------------------------------------
bool Renderer::init(int32_t screenWidth,
                    int32_t screenHeight,
                    const std::string& driverName)
{
    // Calling init() twice must not leak the previous window.
    shutdown();

    m_screenWidth = screenWidth;
    m_screenHeight = screenHeight;

    // SDL reference-counts subsystems: the matching SDL_QuitSubSystem
    // in shutdown() only stops video once nobody else uses it.
    if(!SDL_InitSubSystem(SDL_INIT_VIDEO))
    {
        SDL_LogError(SDL_LOG_CATEGORY_VIDEO,
                     "SDL video initialisation failed: %s", SDL_GetError());
        return false;
    }
    m_videoInitialized = true;

    m_window = SDL_CreateWindow(gameName.c_str(),
                                m_screenWidth,
                                m_screenHeight,
                                SDL_WINDOW_RESIZABLE);
    if(m_window == nullptr)
    {
        SDL_LogError(SDL_LOG_CATEGORY_VIDEO,
                     "Window creation failed: %s", SDL_GetError());
        shutdown();
        return false;
    }

    // SDL expects nullptr, not an empty string, to choose the driver itself.
    const char* driver = driverName.empty() ? nullptr : driverName.c_str();
    m_renderer = SDL_CreateRenderer(m_window, driver);
    if(m_renderer == nullptr)
    {
        SDL_LogError(SDL_LOG_CATEGORY_RENDER,
                     "Renderer creation failed: %s", SDL_GetError());
        shutdown();
        return false;
    }

    SDL_SetRenderDrawColor(m_renderer, 0, 0, 0, 255);
    SDL_RenderClear(m_renderer);
    SDL_RenderPresent(m_renderer);

    return true;
}

void Renderer::shutdown()
{
    if(m_renderer != nullptr)
    {
        SDL_DestroyRenderer(m_renderer);
        m_renderer = nullptr;
    }

    if(m_window != nullptr)
    {
        SDL_DestroyWindow(m_window);
        m_window = nullptr;
    }

    if(m_videoInitialized)
    {
        SDL_QuitSubSystem(SDL_INIT_VIDEO);
        m_videoInitialized = false;
    }
}
