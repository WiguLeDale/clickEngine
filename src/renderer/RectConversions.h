#ifndef RECTCONVERSIONS_H
#define RECTCONVERSIONS_H

// SDL
#include <SDL3/SDL.h>

// Engine
#include "math/Rectangle.h"

namespace click
{

// The game describes a rectangle by its center and half-sizes; SDL by its
// top-left corner and full sizes, with y pointing down. These conversions sit
// apart so that the math library never depends on SDL.
SDL_FRect toSDLRect(const engmath::Rectangle& rectangle);
engmath::Rectangle fromSDLRect(const SDL_FRect& rectangle);

} // click
#endif // RECTCONVERSIONS_H
