//-----------------
#include "Window.h"
//-----------------

// namespaces used
using namespace click;

// Destructor ------------------------------------------------------------------
Window::~Window()
{
    if(m_window != nullptr)
        SDL_DestroyWindow(m_window);
}

// Methods ---------------------------------------------------------------------
bool Window::init(const std::string& title, int32_t width, int32_t height)
{
    // Creates the window. Can only be called once: a renderer may already be
    // attached to the window, so it must not be recreated under its feet.
    // On failure, logs the SDL error and returns false.
    if(m_window != nullptr)
    {
        SDL_LogError(SDL_LOG_CATEGORY_VIDEO, "Window already created");
        return false;
    }

    m_window = SDL_CreateWindow(title.c_str(), width, height,
                                SDL_WINDOW_RESIZABLE);

    if(m_window == nullptr)
    {
        SDL_LogError(SDL_LOG_CATEGORY_VIDEO,
                     "Window creation failed: %s", SDL_GetError());
        return false;
    }

    return true;
}

SDL_Window* Window::sdlWindow() const
{
    return m_window;
}
