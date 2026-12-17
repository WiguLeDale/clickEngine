#ifndef ASSETSDIRECTORY_H
#define ASSETSDIRECTORY_H

// stl
#include <filesystem>

namespace click
{

// Folder holding the game data (images, manifest...), never resolved from the
// current working directory:
// - in development, CMake gives the assets folder of the repository, so that
//   nothing has to be copied at each build;
// - otherwise, the "assets" folder next to the executable.
std::filesystem::path assetsDirectory();

} // click
#endif // ASSETSDIRECTORY_H
