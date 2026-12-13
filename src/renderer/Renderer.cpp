//-------------------
#include "Renderer.h"
//-------------------

// Engine
#include "platform/Window.h"

// namespaces used
using namespace click;

// Destructor ------------------------------------------------------------------
Renderer::~Renderer()
{
    shutdown();
}

// Methods ---------------------------------------------------------------------
bool Renderer::init(const Window& window, const std::string& driverName)
{
    // Calling init() twice must not leak the previous renderer.
    shutdown();

    if(window.sdlWindow() == nullptr)
    {
        SDL_LogError(SDL_LOG_CATEGORY_RENDER,
                     "Renderer creation failed: the window is not created");
        return false;
    }

    // SDL expects nullptr, not an empty string, to choose the driver itself.
    const char* driver = driverName.empty() ? nullptr : driverName.c_str();
    m_renderer = SDL_CreateRenderer(window.sdlWindow(), driver);

    if(m_renderer == nullptr)
    {
        SDL_LogError(SDL_LOG_CATEGORY_RENDER,
                     "Renderer creation failed: %s", SDL_GetError());
        return false;
    }

    return true;
}

void Renderer::setClearColor(const SDL_Color& color)
{
    m_clearColor = color;
}

void Renderer::beginFrame()
{
    SDL_SetRenderDrawColor(m_renderer,
                           m_clearColor.r,
                           m_clearColor.g,
                           m_clearColor.b,
                           m_clearColor.a);
    SDL_RenderClear(m_renderer);
}

void Renderer::endFrame()
{
    SDL_RenderPresent(m_renderer);
}

void Renderer::shutdown()
{
    if(m_renderer != nullptr)
    {
        SDL_DestroyRenderer(m_renderer);
        m_renderer = nullptr;
    }
}
