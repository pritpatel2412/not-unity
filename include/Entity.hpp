#pragma once

#include "Constants.hpp"
#include <SFML/Graphics.hpp>
#include <memory>

namespace ss {

// Forward declarations
class GameWorld;

// Pure virtual base class for all game entities
// Demonstrates polymorphism and inheritance
class Entity : public sf::Drawable {
public:
    enum class Type {
        Player,
        Enemy,
        Bullet,
        Particle
    };

    Entity(Type type, float x, float y);
    virtual ~Entity() = default;

    // Non-copyable (entities are unique objects)
    Entity(const Entity&) = delete;
    Entity& operator=(const Entity&) = delete;

    // Movable (for container efficiency)
    Entity(Entity&&) noexcept = default;
    Entity& operator=(Entity&&) noexcept = default;

    // Pure virtual update - each entity defines its own behavior
    virtual void update(float deltaTime) = 0;

    // Virtual for collision response
    virtual void onCollision(Entity& other) = 0;

    // Mark entity for destruction
    void destroy() noexcept { m_alive = false; }
    bool isAlive() const noexcept { return m_alive; }

    // Getters
    Type getType() const noexcept { return m_type; }
    const sf::Vector2f& getPosition() const { return m_shape.getPosition(); }
    float getRadius() const noexcept { return m_radius; }
    sf::FloatRect getBounds() const { return m_shape.getGlobalBounds(); }

    // Distance check for collision
    bool intersects(const Entity& other) const;

    // Move entity
    void move(float dx, float dy) { m_shape.move(dx, dy); }
    void setPosition(float x, float y) { m_shape.setPosition(x, y); }

protected:
    Type m_type;
    sf::CircleShape m_shape;
    float m_radius;
    bool m_alive = true;

    // Draw implementation (sf::Drawable)
    void draw(sf::RenderTarget& target, sf::RenderStates states) const override {
        target.draw(m_shape, states);
    }
};

// Smart pointer alias for entity ownership
using EntityPtr = std::unique_ptr<Entity>;

} // namespace ss
