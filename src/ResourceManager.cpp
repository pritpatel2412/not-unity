#include "ResourceManager.hpp"
#include <iostream>

namespace ss {

// Template implementation for ResourceManager
template<typename ResourceType>
void ResourceManager<ResourceType>::load(const std::string& id, const std::string& filepath) {
    auto resource = std::make_unique<ResourceType>();
    if (!resource->loadFromFile(filepath)) {
        throw ResourceLoadException("Failed to load: " + filepath);
    }
    m_resources[id] = std::move(resource);
}

template<typename ResourceType>
const ResourceType& ResourceManager<ResourceType>::get(const std::string& id) const {
    auto it = m_resources.find(id);
    if (it == m_resources.end()) {
        throw ResourceLoadException("Resource not found: " + id);
    }
    return *(it->second);
}

template<typename ResourceType>
ResourceType& ResourceManager<ResourceType>::get(const std::string& id) {
    auto it = m_resources.find(id);
    if (it == m_resources.end()) {
        throw ResourceLoadException("Resource not found: " + id);
    }
    return *(it->second);
}

template<typename ResourceType>
bool ResourceManager<ResourceType>::has(const std::string& id) const {
    return m_resources.find(id) != m_resources.end();
}

template<typename ResourceType>
void ResourceManager<ResourceType>::clear() {
    m_resources.clear();
}

// Explicit instantiations for supported types
template class ResourceManager<sf::Texture>;
template class ResourceManager<sf::SoundBuffer>;
template class ResourceManager<sf::Font>;

} // namespace ss
