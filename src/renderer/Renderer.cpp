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
bool Renderer::init(const Window& window,
                    int32_t logicalWidth,
                    int32_t logicalHeight,
                    const std::string& driverName)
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

    if(!configure(logicalWidth, logicalHeight))
    {
        shutdown();
        return false;
    }

    return true;
}

bool Renderer::isVSyncEnabled() const
{
    return m_vsyncEnabled;
}

void Renderer::toLogicalCoordinates(SDL_Event& event) const
{
    SDL_ConvertEventToRenderCoordinates(m_renderer, &event);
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

// Private methods -------------------------------------------------------------
bool Renderer::configure(int32_t logicalWidth, int32_t logicalHeight)
{
    if(!SDL_SetRenderLogicalPresentation(m_renderer,
                                         logicalWidth,
                                         logicalHeight,
                                         SDL_LOGICAL_PRESENTATION_LETTERBOX))
    {
        SDL_LogError(SDL_LOG_CATEGORY_RENDER,
                     "Logical presentation failed: %s", SDL_GetError());
        return false;
    }

    // Smooth scaling suits the photo-based visual style.
    if(!SDL_SetDefaultTextureScaleMode(m_renderer, SDL_SCALEMODE_LINEAR))
        SDL_LogWarn(SDL_LOG_CATEGORY_RENDER,
                    "Linear texture filtering unavailable: %s", SDL_GetError());

    // Not fatal: the game loop falls back on pacing itself.
    m_vsyncEnabled = SDL_SetRenderVSync(m_renderer, 1);
    if(!m_vsyncEnabled)
        SDL_LogWarn(SDL_LOG_CATEGORY_RENDER,
                    "Vertical synchronisation unavailable: %s", SDL_GetError());

    return true;
}

void Renderer::shutdown()
{
    if(m_renderer != nullptr)
    {
        SDL_DestroyRenderer(m_renderer);
        m_renderer = nullptr;
    }

    m_vsyncEnabled = false;
}
