#ifndef TEXTURE_H
#define TEXTURE_H

// stl
#include <cstdint>

// Only a pointer is stored: game code including this header does not need SDL.
struct SDL_Texture;

namespace click
{

class Renderer;

// An image stored on the GPU, ready to be drawn by the Renderer.
// Created by the Renderer, owned by the ResourceManager: game code only
// borrows it.
class Texture
{
public:
    // Constructor
    // Takes ownership of an SDL texture, which must not be null.
    explicit Texture(SDL_Texture* texture);

    // Owns an SDL resource: neither copyable nor movable.
    Texture(const Texture& other) = delete;
    Texture& operator=(const Texture& other) = delete;

    // Destructor
    ~Texture();

    // Methods
    // Size of the image, in pixels.
    int32_t width() const;
    int32_t height() const;

private:
    // Only the Renderer handles the underlying SDL texture.
    friend class Renderer;
    SDL_Texture* sdlTexture() const;

    // Members
    SDL_Texture* m_texture = nullptr;
};

} // click
#endif // TEXTURE_H
