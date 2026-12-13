#ifndef WINDOW_H
#define WINDOW_H

// stl
#include <cstdint>
#include <string>

// SDL
#include <SDL3/SDL.h>

namespace click
{

class Window
{
public:
    // Constructor
    Window() = default;

    Window(const Window& other) = delete;
    Window& operator=(const Window& other) = delete;

    // Destructor
    ~Window();

    // Methods
    bool init(const std::string& title, int32_t width, int32_t height);

    SDL_Window* sdlWindow() const;

private:
    // Members
    SDL_Window* m_window = nullptr;
};

} // click
#endif // WINDOW_H
