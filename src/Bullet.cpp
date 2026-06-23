#include "Bullet.hpp"
#include <cmath>

namespace ss {

Bullet::Bullet(float x, float y, const sf::Vector2f& direction)
    : Entity(Type::Bullet, x, y)
    , m_direction(direction)
    , m_lifetime(BULLET_LIFETIME) {

    m_radius = BULLET_SIZE;
    m_shape.setRadius(BULLET_SIZE);
    m_shape.setOrigin(BULLET_SIZE, BULLET_SIZE);
    m_shape.setPosition(x, y);
    m_shape.setFillColor(BULLET_COLOR);

    // Normalize direction
    const float len = std::sqrt(m_direction.x * m_direction.x + m_direction.y * m_direction.y);
    if (len > 0.0f) {
        m_direction.x /= len;
        m_direction.y /= len;
    }
}

void Bullet::update(float deltaTime) {
    move(m_direction.x * BULLET_SPEED * deltaTime, 
         m_direction.y * BULLET_SPEED * deltaTime);

    m_lifetime -= deltaTime;

    // Destroy if out of bounds or lifetime expired
    const sf::Vector2f pos = getPosition();
    if (m_lifetime <= 0.0f || 
        pos.x < 0 || pos.x > WINDOW_WIDTH || 
        pos.y < 0 || pos.y > WINDOW_HEIGHT) {
        destroy();
    }
}

void Bullet::onCollision(Entity& other) {
    if (other.getType() == Type::Enemy) {
        destroy();
    }
}

} // namespace ss
