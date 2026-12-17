//-------------------
#include "Renderer.h"
//-------------------

// SDL
#include <SDL3_image/SDL_image.h>

// Engine
#include "platform/Window.h"
#include "renderer/RectConversions.h"

namespace {

// SDL expects UTF-8 file names, whereas path::string() uses the Windows code
// page: an accented folder name would not be found.
std::string toUtf8(const std::filesystem::path& path)
{
    const std::u8string utf8 = path.generic_u8string();
    return std::string(reinterpret_cast<const char*>(utf8.data()), utf8.size());
}

} // anonymous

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

std::unique_ptr<Texture> Renderer::loadTexture(const std::filesystem::path& path)
{
    if(m_renderer == nullptr)
    {
        SDL_LogError(SDL_LOG_CATEGORY_RENDER,
                     "Cannot load a texture: the renderer is not created");
        return nullptr;
    }

    const std::string file = toUtf8(path);
    SDL_Texture* texture = IMG_LoadTexture(m_renderer, file.c_str());

    if(texture == nullptr)
    {
        SDL_LogError(SDL_LOG_CATEGORY_RENDER,
                     "Loading texture '%s' failed: %s", file.c_str(), SDL_GetError());
        return nullptr;
    }

    return std::make_unique<Texture>(texture);
}

std::unique_ptr<Texture> Renderer::createPlaceholderTexture()
{
    constexpr int32_t cellSize = 8;
    constexpr int32_t cellsPerSide = 8;
    constexpr int32_t size = cellSize * cellsPerSide;

    if(m_renderer == nullptr)
    {
        SDL_LogError(SDL_LOG_CATEGORY_RENDER,
                     "Cannot create a texture: the renderer is not created");
        return nullptr;
    }

    SDL_Surface* surface = SDL_CreateSurface(size, size, SDL_PIXELFORMAT_RGBA32);

    if(surface == nullptr)
    {
        SDL_LogError(SDL_LOG_CATEGORY_RENDER,
                     "Placeholder surface creation failed: %s", SDL_GetError());
        return nullptr;
    }

    const SDL_PixelFormatDetails* format = SDL_GetPixelFormatDetails(surface->format);
    const Uint32 magenta = SDL_MapRGBA(format, nullptr, 255, 0, 255, 255);
    const Uint32 black = SDL_MapRGBA(format, nullptr, 0, 0, 0, 255);

    for(int32_t row = 0; row < cellsPerSide; ++row)
    {
        for(int32_t column = 0; column < cellsPerSide; ++column)
        {
            const SDL_Rect cell{.x = column * cellSize,
                                .y = row * cellSize,
                                .w = cellSize,
                                .h = cellSize};
            SDL_FillSurfaceRect(surface, &cell, (row + column) % 2 == 0 ? magenta : black);
        }
    }

    SDL_Texture* texture = SDL_CreateTextureFromSurface(m_renderer, surface);
    SDL_DestroySurface(surface);

    if(texture == nullptr)
    {
        SDL_LogError(SDL_LOG_CATEGORY_RENDER,
                     "Placeholder texture creation failed: %s", SDL_GetError());
        return nullptr;
    }

    // Keeps the cells sharp however much the checkerboard is stretched.
    SDL_SetTextureScaleMode(texture, SDL_SCALEMODE_NEAREST);

    return std::make_unique<Texture>(texture);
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

void Renderer::draw(const Texture& texture, const engmath::Rectangle& destination)
{
    const SDL_FRect rect = toSDLRect(destination);
    SDL_RenderTexture(m_renderer, texture.sdlTexture(), nullptr, &rect);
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
