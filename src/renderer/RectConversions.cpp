//--------------------------
#include "RectConversions.h"
//--------------------------

SDL_FRect click::toSDLRect(const engmath::Rectangle& rectangle)
{
    return SDL_FRect{
        .x = static_cast<float>(rectangle.centerX() - rectangle.halfWidth()),
        .y = static_cast<float>(rectangle.centerY() - rectangle.halfHeight()),
        .w = static_cast<float>(rectangle.width()),
        .h = static_cast<float>(rectangle.height())};
}

engmath::Rectangle click::fromSDLRect(const SDL_FRect& rectangle)
{
    const double halfWidth = static_cast<double>(rectangle.w) / 2.0;
    const double halfHeight = static_cast<double>(rectangle.h) / 2.0;

    return engmath::Rectangle(static_cast<double>(rectangle.x) + halfWidth,
                              static_cast<double>(rectangle.y) + halfHeight,
                              halfWidth,
                              halfHeight);
}
