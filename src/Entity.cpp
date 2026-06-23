#include "Entity.hpp"
#include <cmath>

namespace ss {

Entity::Entity(Type type, float x, float y)
    : m_type(type)
    , m_shape(0.0f)
    , m_radius(0.0f)
    , m_alive(true) {
    m_shape.setPosition(x, y);
}

bool Entity::intersects(const Entity& other) const {
    const sf::Vector2f pos1 = getPosition();
    const sf::Vector2f pos2 = other.getPosition();

    const float dx = pos1.x - pos2.x;
    const float dy = pos1.y - pos2.y;
    const float distance = std::sqrt(dx * dx + dy * dy);

    return distance < (m_radius + other.m_radius);
}

} // namespace ss
