//------------------
#include "Texture.h"
//------------------

// SDL
#include <SDL3/SDL.h>

// namespaces used
using namespace click;

// Constructor -----------------------------------------------------------------
Texture::Texture(SDL_Texture* texture)
    : m_texture(texture)
{
}

// Destructor ------------------------------------------------------------------
Texture::~Texture()
{
    if(m_texture != nullptr)
        SDL_DestroyTexture(m_texture);
}

// Methods ---------------------------------------------------------------------
int32_t Texture::width() const
{
    return m_texture->w;
}

int32_t Texture::height() const
{
    return m_texture->h;
}

// Private methods -------------------------------------------------------------
SDL_Texture* Texture::sdlTexture() const
{
    return m_texture;
}
