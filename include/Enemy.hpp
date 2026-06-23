#pragma once

#include "Entity.hpp"
#include "Constants.hpp"
#include <SFML/Audio.hpp>

namespace ss {

// Forward declaration
class Player;

class Enemy : public Entity {
public:
    Enemy(float x, float y, float speedMultiplier = 1.0f);

    void update(float deltaTime) override;
    void onCollision(Entity& other) override;

    // Target tracking
    void setTarget(const Player* player) { m_target = player; }

    // Difficulty scaling
    void setSpeedMultiplier(float mult) noexcept { m_speedMultiplier = mult; }

private:
    const Player* m_target = nullptr;
    float m_speedMultiplier;
    sf::Sound m_deathSound;

    void moveTowardTarget(float deltaTime);
};

} // namespace ss
