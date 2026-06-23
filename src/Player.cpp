#include "Player.hpp"
#include "GameWorld.hpp"
#include <cmath>
#include <algorithm>

namespace ss {

Player::Player(float x, float y)
    : Entity(Type::Player, x, y)
    , m_velocity(0.0f, 0.0f)
    , m_health(PLAYER_MAX_HEALTH)
    , m_score(0)
    , m_kills(0)
    , m_shootTimer(0.0f)
    , m_invincibleTimer(0.0f) {

    m_radius = PLAYER_SIZE;
    m_shape.setRadius(PLAYER_SIZE);
    m_shape.setOrigin(PLAYER_SIZE, PLAYER_SIZE);
    m_shape.setPosition(x, y);
    m_shape.setFillColor(PLAYER_COLOR);
    m_shape.setOutlineColor(sf::Color::White);
    m_shape.setOutlineThickness(2.0f);
}

void Player::update(float deltaTime) {
    updateTimers(deltaTime);

    // Apply velocity
    move(m_velocity.x * deltaTime, m_velocity.y * deltaTime);

    // Reset velocity for next frame
    m_velocity = sf::Vector2f(0.0f, 0.0f);

    // Clamp to screen
    clampToScreen();

    // Visual feedback for invincibility
    if (m_invincibleTimer > 0.0f) {
        const float alpha = static_cast<float>(
            128 + 127 * std::sin(m_invincibleTimer * 10.0f)
        );
        sf::Color color = PLAYER_COLOR;
        color.a = static_cast<sf::Uint8>(alpha);
        m_shape.setFillColor(color);
    } else {
        m_shape.setFillColor(PLAYER_COLOR);
    }
}

void Player::onCollision(Entity& other) {
    if (other.getType() == Type::Enemy && !isInvincible()) {
        takeDamage(ENEMY_DAMAGE);
    }
}

void Player::handleInput(const sf::RenderWindow& window) {
    // Movement with WASD
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::W)) {
        m_velocity.y -= PLAYER_SPEED;
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::S)) {
        m_velocity.y += PLAYER_SPEED;
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::A)) {
        m_velocity.x -= PLAYER_SPEED;
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::D)) {
        m_velocity.x += PLAYER_SPEED;
    }

    // Normalize diagonal movement
    const float len = std::sqrt(m_velocity.x * m_velocity.x + m_velocity.y * m_velocity.y);
    if (len > PLAYER_SPEED) {
        m_velocity.x = (m_velocity.x / len) * PLAYER_SPEED;
        m_velocity.y = (m_velocity.y / len) * PLAYER_SPEED;
    }
}

void Player::takeDamage(int damage) {
    m_health -= damage;
    m_invincibleTimer = PLAYER_INVINCIBILITY_TIME;

    if (m_health < 0) {
        m_health = 0;
    }
}

void Player::reset(float x, float y) {
    m_health = PLAYER_MAX_HEALTH;
    m_score = 0;
    m_kills = 0;
    m_shootTimer = 0.0f;
    m_invincibleTimer = 0.0f;
    m_velocity = sf::Vector2f(0.0f, 0.0f);
    setPosition(x, y);
    m_alive = true;
}

sf::Vector2f Player::getAimDirection() const {
    // Aim toward mouse position
    const sf::Vector2f playerPos = getPosition();
    const sf::Vector2i mousePos = sf::Mouse::getPosition();

    // We need window context for proper mouse position
    // For now, aim right as default (will be overridden by world)
    return sf::Vector2f(1.0f, 0.0f);
}

void Player::clampToScreen() {
    sf::Vector2f pos = getPosition();
    pos.x = std::clamp(pos.x, m_radius, static_cast<float>(WINDOW_WIDTH) - m_radius);
    pos.y = std::clamp(pos.y, m_radius, static_cast<float>(WINDOW_HEIGHT) - m_radius);
    setPosition(pos.x, pos.y);
}

void Player::updateTimers(float deltaTime) {
    if (m_shootTimer > 0.0f) {
        m_shootTimer -= deltaTime;
    }
    if (m_invincibleTimer > 0.0f) {
        m_invincibleTimer -= deltaTime;
    }
}

} // namespace ss
