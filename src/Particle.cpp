#include "Particle.hpp"
#include <cmath>
#include <random>

namespace ss {

Particle::Particle(float x, float y, const sf::Color& color, float lifetime, float size)
    : Entity(Type::Particle, x, y)
    , m_lifetime(lifetime)
    , m_maxLifetime(lifetime) {

    m_radius = size;
    m_shape.setRadius(size);
    m_shape.setOrigin(size, size);
    m_shape.setPosition(x, y);
    m_shape.setFillColor(color);

    // Random velocity
    static std::mt19937 rng(std::random_device{}());
    static std::uniform_real_distribution<float> dist(-100.0f, 100.0f);

    m_velocity = sf::Vector2f(dist(rng), dist(rng));
}

void Particle::update(float deltaTime) {
    move(m_velocity.x * deltaTime, m_velocity.y * deltaTime);

    m_lifetime -= deltaTime;

    // Fade out
    const float ratio = m_lifetime / m_maxLifetime;
    sf::Color color = m_shape.getFillColor();
    color.a = static_cast<sf::Uint8>(255 * std::max(0.0f, ratio));
    m_shape.setFillColor(color);

    if (m_lifetime <= 0.0f) {
        destroy();
    }
}

void Particle::onCollision(Entity& other) {
    // Particles don't collide
    (void)other;
}

} // namespace ss
