//---------------------
#include "SdlContext.h"
//---------------------

// SDL
#include <SDL3/SDL.h>

// namespaces used
using namespace click;

// Constructor -----------------------------------------------------------------
SdlContext::SdlContext()
{
    m_initialized = SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS);

    if(!m_initialized)
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,
                     "SDL initialisation failed: %s", SDL_GetError());
}

// Destructor ------------------------------------------------------------------
SdlContext::~SdlContext()
{
    if(m_initialized)
        SDL_Quit();
}

// Methods ---------------------------------------------------------------------
bool SdlContext::isInitialized() const
{
    return m_initialized;
}
