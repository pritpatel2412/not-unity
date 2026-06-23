#pragma once

#include "Entity.hpp"
#include "Constants.hpp"
#include <SFML/Window.hpp>
#include <SFML/Audio.hpp>

namespace ss {

class Player : public Entity {
public:
    Player(float x, float y);

    // Override pure virtuals
    void update(float deltaTime) override;
    void onCollision(Entity& other) override;

    // Player-specific methods
    void handleInput(const sf::RenderWindow& window);
    bool canShoot() const noexcept { return m_shootTimer <= 0.0f; }
    void resetShootTimer() { m_shootTimer = PLAYER_SHOOT_COOLDOWN; }

    // Health management
    int getHealth() const noexcept { return m_health; }
    void takeDamage(int damage);
    bool isInvincible() const noexcept { return m_invincibleTimer > 0.0f; }
    bool isDead() const noexcept { return m_health <= 0; }

    // Score
    int getScore() const noexcept { return m_score; }
    void addScore(int points) noexcept { m_score += points; }
    void addKill() noexcept { ++m_kills; }
    int getKills() const noexcept { return m_kills; }

    // Reset for restart
    void reset(float x, float y);

    // Get aim direction (for bullet spawning)
    sf::Vector2f getAimDirection() const;

private:
    sf::Vector2f m_velocity;
    int m_health;
    int m_score;
    int m_kills;
    float m_shootTimer;
    float m_invincibleTimer;
    sf::Sound m_hitSound;

    void clampToScreen();
    void updateTimers(float deltaTime);
};

} // namespace ss
