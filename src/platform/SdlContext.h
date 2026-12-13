#ifndef SDLCONTEXT_H
#define SDLCONTEXT_H

namespace click
{

// Owns the SDL library lifetime: SDL_Init in the constructor, SDL_Quit in the
// destructor. Declare it before any member holding SDL resources, so that it
// is destroyed last.
class SdlContext
{
public:
    // Constructor
    SdlContext();

    SdlContext(const SdlContext& other) = delete;
    SdlContext& operator=(const SdlContext& other) = delete;

    // Destructor
    ~SdlContext();

    // Methods
    bool isInitialized() const;

private:
    // Members
    bool m_initialized = false;
};

} // click
#endif // SDLCONTEXT_H
