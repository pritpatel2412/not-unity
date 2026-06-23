#pragma once

#include "Constants.hpp"
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <unordered_map>
#include <string>
#include <memory>
#include <stdexcept>

namespace ss {

// Exception for resource loading failures
class ResourceLoadException : public std::runtime_error {
public:
    explicit ResourceLoadException(const std::string& msg) 
        : std::runtime_error("Resource Error: " + msg) {}
};

// RAII-based resource manager using unique ownership
template<typename ResourceType>
class ResourceManager {
public:
    ResourceManager() = default;

    // Non-copyable (unique resources)
    ResourceManager(const ResourceManager&) = delete;
    ResourceManager& operator=(const ResourceManager&) = delete;

    // Movable
    ResourceManager(ResourceManager&&) noexcept = default;
    ResourceManager& operator=(ResourceManager&&) noexcept = default;

    ~ResourceManager() = default;

    // Load a resource from file, throws on failure
    void load(const std::string& id, const std::string& filepath);

    // Get resource by ID (const-correct)
    const ResourceType& get(const std::string& id) const;
    ResourceType& get(const std::string& id);

    // Check if resource exists
    bool has(const std::string& id) const;

    // Clear all resources
    void clear();

private:
    std::unordered_map<std::string, std::unique_ptr<ResourceType>> m_resources;
};

// Type aliases for specific resource types
using TextureManager = ResourceManager<sf::Texture>;
using SoundBufferManager = ResourceManager<sf::SoundBuffer>;
using FontManager = ResourceManager<sf::Font>;

} // namespace ss
