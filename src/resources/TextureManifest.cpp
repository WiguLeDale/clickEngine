//--------------------------
#include "TextureManifest.h"
//--------------------------

// stl
#include <fstream>
#include <iterator>
#include <utility>

// SDL
#include <SDL3/SDL.h>

// bsoncxx
#include <bsoncxx/array/element.hpp>
#include <bsoncxx/array/view.hpp>
#include <bsoncxx/document/element.hpp>
#include <bsoncxx/document/view.hpp>
#include <bsoncxx/exception/exception.hpp>
#include <bsoncxx/json.hpp>
#include <bsoncxx/types.hpp>

namespace {

using click::TextureDescription;
using click::TextureGroups;

std::string toString(bsoncxx::stdx::string_view text)
{
    return std::string(text.data(), text.size());
}

bool readFile(const std::filesystem::path& path, std::string& content)
{
    std::ifstream file(path, std::ios::binary);

    if(!file)
        return false;

    content.assign(std::istreambuf_iterator<char>(file), std::istreambuf_iterator<char>());
    return !file.bad();
}

bool isString(const bsoncxx::document::element& element)
{
    return element && element.type() == bsoncxx::type::k_string;
}

// Reads one { "id": "...", "path": "..." } entry.
bool readDescription(const bsoncxx::array::element& entry,
                     TextureDescription& description)
{
    if(entry.type() != bsoncxx::type::k_document)
        return false;

    const bsoncxx::document::view fields = entry.get_document().view();
    const bsoncxx::document::element id = fields["id"];
    const bsoncxx::document::element path = fields["path"];

    if(!isString(id) || !isString(path))
        return false;

    description.id = toString(id.get_string().value);
    description.path = toString(path.get_string().value);
    return true;
}

bool readGroups(const bsoncxx::document::view& root, TextureGroups& groups)
{
    const bsoncxx::document::element groupsElement = root["groups"];

    if(!groupsElement || groupsElement.type() != bsoncxx::type::k_document)
    {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,
                     "Manifest: a \"groups\" object is expected at the root");
        return false;
    }

    // A texture shared by several groups is loaded once, from a single file.
    std::unordered_map<std::string, std::string> pathById;

    for(const bsoncxx::document::element& group : groupsElement.get_document().view())
    {
        const std::string groupName = toString(group.key());

        if(group.type() != bsoncxx::type::k_array)
        {
            SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,
                         "Manifest: group '%s' must be an array", groupName.c_str());
            return false;
        }

        std::vector<TextureDescription>& descriptions = groups[groupName];

        for(const bsoncxx::array::element& entry : group.get_array().value)
        {
            TextureDescription description;

            if(!readDescription(entry, description))
            {
                SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,
                             "Manifest: in group '%s', each entry needs a string "
                             "\"id\" and a string \"path\"", groupName.c_str());
                return false;
            }

            const auto [known, inserted] = pathById.emplace(description.id,
                                                            description.path);
            if(!inserted && known->second != description.path)
            {
                SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,
                             "Manifest: texture '%s' is given two different paths",
                             description.id.c_str());
                return false;
            }

            descriptions.push_back(std::move(description));
        }
    }

    return true;
}

} // anonymous

bool click::readTextureManifest(const std::filesystem::path& manifestPath,
                                TextureGroups& groups)
{
    const std::string source = manifestPath.generic_string();
    std::string json;

    if(!readFile(manifestPath, json))
    {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,
                     "Cannot read the manifest '%s'", source.c_str());
        return false;
    }

    // bsoncxx reports errors with exceptions: they are caught here, at the
    // boundary with the library, and turned into a logged error.
    try
    {
        const bsoncxx::document::value document = bsoncxx::from_json(json);
        TextureGroups parsedGroups;

        if(!readGroups(document.view(), parsedGroups))
            return false;

        groups = std::move(parsedGroups);
        return true;
    }
    catch(const bsoncxx::exception& error)
    {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,
                     "Invalid manifest '%s': %s", source.c_str(), error.what());
        return false;
    }
}
