#include "Enemy.hpp"
#include "Player.hpp"
#include <cmath>

namespace ss {

Enemy::Enemy(float x, float y, float speedMultiplier)
    : Entity(Type::Enemy, x, y)
    , m_speedMultiplier(speedMultiplier) {

    m_radius = ENEMY_SIZE;
    m_shape.setRadius(ENEMY_SIZE);
    m_shape.setOrigin(ENEMY_SIZE, ENEMY_SIZE);
    m_shape.setPosition(x, y);
    m_shape.setFillColor(ENEMY_COLOR);
    m_shape.setOutlineColor(sf::Color(150, 30, 30));
    m_shape.setOutlineThickness(2.0f);
}

void Enemy::update(float deltaTime) {
    moveTowardTarget(deltaTime);

    // Rotate slightly for visual effect
    m_shape.rotate(50.0f * deltaTime);
}

void Enemy::onCollision(Entity& other) {
    if (other.getType() == Type::Bullet) {
        destroy();
    }
}

void Enemy::moveTowardTarget(float deltaTime) {
    if (!m_target) return;

    const sf::Vector2f targetPos = m_target->getPosition();
    const sf::Vector2f currentPos = getPosition();

    sf::Vector2f direction = targetPos - currentPos;
    const float distance = std::sqrt(direction.x * direction.x + direction.y * direction.y);

    if (distance > 0.0f) {
        direction.x /= distance;
        direction.y /= distance;

        const float speed = ENEMY_BASE_SPEED * m_speedMultiplier;
        move(direction.x * speed * deltaTime, direction.y * speed * deltaTime);
    }
}

} // namespace ss
