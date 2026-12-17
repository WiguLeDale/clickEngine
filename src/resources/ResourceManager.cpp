//--------------------------
#include "ResourceManager.h"
//--------------------------

// SDL
#include <SDL3/SDL.h>

// Engine
#include "renderer/Renderer.h"

namespace {

constexpr const char* manifestFileName = "manifest.json";

} // anonymous

// namespaces used
using namespace click;

// Methods ---------------------------------------------------------------------
bool ResourceManager::init(Renderer& renderer,
                           const std::filesystem::path& assetsDirectory)
{
    if(m_renderer != nullptr)
    {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,
                     "The resource manager is already initialised");
        return false;
    }

    m_placeholder = renderer.createPlaceholderTexture();
    if(m_placeholder == nullptr)
        return false;

    if(!readTextureManifest(assetsDirectory / manifestFileName, m_groups))
        return false;

    m_renderer = &renderer;
    m_assetsDirectory = assetsDirectory;
    return true;
}

bool ResourceManager::loadGroup(const std::string& group)
{
    const auto descriptions = m_groups.find(group);

    if(descriptions == m_groups.end())
    {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,
                     "Unknown texture group '%s'", group.c_str());
        return false;
    }

    // A group counts once: loading it twice must not keep its textures alive
    // after a single unloadGroup().
    if(!m_loadedGroups.insert(group).second)
        return true;

    bool allLoaded = true;

    for(const TextureDescription& description : descriptions->second)
    {
        CachedTexture& cached = m_cache[description.id];

        if(cached.loadedGroupCount == 0)
            cached.texture = m_renderer->loadTexture(m_assetsDirectory / description.path);

        ++cached.loadedGroupCount;
        allLoaded = allLoaded && cached.texture != nullptr;
    }

    return allLoaded;
}

void ResourceManager::unloadGroup(const std::string& group)
{
    if(m_loadedGroups.erase(group) == 0)
    {
        SDL_LogWarn(SDL_LOG_CATEGORY_APPLICATION,
                    "Texture group '%s' is not loaded", group.c_str());
        return;
    }

    for(const TextureDescription& description : m_groups.at(group))
    {
        const auto cached = m_cache.find(description.id);

        if(--cached->second.loadedGroupCount == 0)
            m_cache.erase(cached);
    }
}

bool ResourceManager::isGroupLoaded(const std::string& group) const
{
    return m_loadedGroups.contains(group);
}

const Texture& ResourceManager::texture(const std::string& id) const
{
    const auto cached = m_cache.find(id);

    if(cached != m_cache.end() && cached->second.texture != nullptr)
        return *cached->second.texture;

    // A failed load was already reported by the Renderer.
    if(cached == m_cache.end() && m_reportedIds.insert(id).second)
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,
                     "Texture '%s' belongs to no loaded group", id.c_str());

    return *m_placeholder;
}
