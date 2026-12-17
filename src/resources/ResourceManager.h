#ifndef RESOURCEMANAGER_H
#define RESOURCEMANAGER_H

// stl
#include <cstdint>
#include <filesystem>
#include <memory>
#include <string>
#include <unordered_map>
#include <unordered_set>

// Engine
#include "renderer/Texture.h"
#include "resources/TextureManifest.h"

namespace click
{

class Renderer;

// Owns every loaded texture and shares it by logical id.
// Textures are loaded and unloaded by group, as listed in the manifest. A
// texture stays in memory as long as one loaded group uses it: on a room
// change, load the new group before unloading the old one, so that shared
// textures are never reloaded.
//
// Lifetime rule: texture() returns a reference that stays valid until every
// group listing that texture is unloaded. A scene only keeps textures of its
// own groups.
class ResourceManager
{
public:
    // Constructor
    ResourceManager() = default;

    // Owns SDL resources: neither copyable nor movable.
    ResourceManager(const ResourceManager& other) = delete;
    ResourceManager& operator=(const ResourceManager& other) = delete;

    // Methods
    // Reads assetsDirectory/manifest.json. The renderer must outlive the
    // manager: in Game, declare the manager after the renderer.
    // On failure, logs the error and returns false.
    bool init(Renderer& renderer, const std::filesystem::path& assetsDirectory);

    // Loads every texture of the group that is not in memory yet. Loading an
    // already loaded group does nothing.
    // Returns false if the group is unknown, or if a texture failed to load:
    // the group is then still loaded, with the placeholder in place of the
    // missing textures.
    bool loadGroup(const std::string& group);

    // Releases the textures of the group that no other loaded group uses.
    void unloadGroup(const std::string& group);

    bool isGroupLoaded(const std::string& group) const;

    // The texture with this id, or the placeholder (magenta checkerboard) if
    // it failed to load or belongs to no loaded group.
    const Texture& texture(const std::string& id) const;

private:
    // Members
    struct CachedTexture
    {
        std::unique_ptr<Texture> texture; // null if loading failed
        uint32_t loadedGroupCount = 0;
    };

    Renderer* m_renderer = nullptr;
    std::filesystem::path m_assetsDirectory;
    TextureGroups m_groups;
    std::unordered_set<std::string> m_loadedGroups;
    std::unordered_map<std::string, CachedTexture> m_cache;
    std::unique_ptr<Texture> m_placeholder;

    // Ids already reported as not loaded: texture() is called every frame and
    // must not flood the log.
    mutable std::unordered_set<std::string> m_reportedIds;
};

} // click
#endif // RESOURCEMANAGER_H
