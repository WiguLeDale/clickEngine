#ifndef TEXTUREMANIFEST_H
#define TEXTUREMANIFEST_H

// stl
#include <filesystem>
#include <string>
#include <unordered_map>
#include <vector>

namespace click
{

// One texture listed in the manifest.
struct TextureDescription
{
    std::string id;   // logical name used by the game, e.g. "kitchen.background"
    std::string path; // file path, relative to the assets folder
};

// Textures listed by group: a group is loaded and unloaded as a whole.
using TextureGroups = std::unordered_map<std::string, std::vector<TextureDescription>>;

// Reads a JSON manifest of this form:
//   { "groups": { "kitchen": [ { "id": "kitchen.background",
//                                "path": "rooms/kitchen/background.jpg" } ] } }
// The same id may appear in several groups, always with the same path.
// On failure, logs the error, leaves groups untouched and returns false.
bool readTextureManifest(const std::filesystem::path& manifestPath,
                         TextureGroups& groups);

} // click
#endif // TEXTUREMANIFEST_H
