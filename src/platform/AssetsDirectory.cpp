//--------------------------
#include "AssetsDirectory.h"
//--------------------------

// stl
#include <string>

// SDL
#include <SDL3/SDL.h>

namespace {

// SDL gives UTF-8 strings: going through char8_t keeps accented folder names
// intact on Windows.
std::filesystem::path fromUtf8(const char* text)
{
    return std::filesystem::path(std::u8string(reinterpret_cast<const char8_t*>(text)));
}

} // anonymous

std::filesystem::path click::assetsDirectory()
{
#ifdef CLICK_ASSETS_DIR
    return fromUtf8(CLICK_ASSETS_DIR);
#else
    // SDL_GetBasePath() ends with a separator, and SDL keeps the string.
    const char* basePath = SDL_GetBasePath();

    if(basePath == nullptr)
    {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,
                     "Cannot find the executable folder: %s", SDL_GetError());
        return "assets";
    }

    return fromUtf8(basePath) / "assets";
#endif
}
