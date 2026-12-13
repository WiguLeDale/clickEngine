#ifndef RENDERER_H
#define RENDERER_H

// stl
#include <cstdint>
#include <string>

// SDL
#include <SDL3/SDL.h>

namespace click
{

class Renderer
{
public:
    // Constructor
    Renderer() = default;

    // Owns SDL resources: neither copyable nor movable.
    Renderer(const Renderer& other) = delete;
    Renderer& operator=(const Renderer& other) = delete;

    // Destructor
    ~Renderer();

    // Methods
    // Creates the window and its renderer. An empty driverName lets SDL pick
    // the best available driver. On failure, logs the SDL error, releases
    // whatever was created and returns false.
    bool init(int32_t screenWidth,
              int32_t screenHeight,
              const std::string& driverName = "");

private:
    // Methods
    void shutdown();

    // Members
    SDL_Renderer* m_renderer = nullptr;
    SDL_Window* m_window = nullptr;
    bool m_videoInitialized = false;
    int32_t m_screenWidth = 640;
    int32_t m_screenHeight = 480;
};

} // click
#endif // RENDERER_H
