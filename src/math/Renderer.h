#ifndef RENDERER_H
#define RENDERER_H

// stl
#include <memory>

//SDL
#include <SDL3/SDL.h>
namespace click
{

class Renderer
{
public:
    // Constructor
    Renderer(int32_t screenWidth, int32_t screenHeight);
    //Destructor
    ~Renderer();

    // Methods


private:
    SDL_Renderer* m_renderer = nullptr;
    SDL_Window* m_window = nullptr;
    int32_t m_screenWidth = 640;
    int32_t m_screenHeight = 480;
};

} // click
#endif // RENDERER_H
