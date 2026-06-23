#pragma once

#include "Entity.hpp"
#include <SFML/Graphics.hpp>

namespace ss {

// Simple particle effect for explosions/hits
class Particle : public Entity {
public:
    Particle(float x, float y, const sf::Color& color, float lifetime, float size);

    void update(float deltaTime) override;
    void onCollision(Entity& other) override; // No-op for particles

    bool isExpired() const noexcept { return m_lifetime <= 0.0f; }

private:
    float m_lifetime;
    float m_maxLifetime;
    sf::Vector2f m_velocity;
};

} // namespace ss
