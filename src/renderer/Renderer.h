#ifndef RENDERER_H
#define RENDERER_H

// stl
#include <cstdint>
#include <string>

// SDL
#include <SDL3/SDL.h>

namespace click
{

class Window;

// Operator of the image: configures SDL_Renderer and draws what it is given.
// It never loads nor keeps game data (textures, sprites...).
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
    // Creates the renderer for an already created window, which must outlive
    // it. Everything is then drawn in a logicalWidth x logicalHeight space,
    // letterboxed into the window. An empty driverName lets SDL pick the best
    // available driver.
    // On failure, logs the SDL error and returns false.
    bool init(const Window& window,
              int32_t logicalWidth,
              int32_t logicalHeight,
              const std::string& driverName = "");

    // False when the driver refused vertical synchronisation: the game loop
    // must then pace itself.
    bool isVSyncEnabled() const;

    // Converts the window coordinates of a mouse event into logical
    // coordinates.
    void toLogicalCoordinates(SDL_Event& event) const;

    void setClearColor(const SDL_Color& color);

    // Every draw call of a frame goes between these two calls.
    void beginFrame();
    void endFrame();

private:
    // Methods
    bool configure(int32_t logicalWidth, int32_t logicalHeight);
    void shutdown();

    // Members
    SDL_Renderer* m_renderer = nullptr;
    SDL_Color m_clearColor = {0, 0, 0, 255};
    bool m_vsyncEnabled = false;
};

} // click
#endif // RENDERER_H
