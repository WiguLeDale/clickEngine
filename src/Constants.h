#ifndef CONSTANTS_H
#define CONSTANTS_H

// stl
#include <cstdint>
#include <string>

namespace click
{
constexpr std::string gameName = "My game :)";

// Initial size of the window, in screen pixels.
constexpr int32_t windowWidth = 1280;
constexpr int32_t windowHeight = 720;

// Resolution the game is designed in: every position is expressed in this
// space, whatever the real size of the window.
constexpr int32_t logicalWidth = 1920;
constexpr int32_t logicalHeight = 1080;

} // click


#endif // CONSTANTS_H
