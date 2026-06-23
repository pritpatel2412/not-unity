#pragma once

#include "Entity.hpp"
#include "Constants.hpp"
#include <SFML/Audio.hpp>

namespace ss {

class Bullet : public Entity {
public:
    Bullet(float x, float y, const sf::Vector2f& direction);

    void update(float deltaTime) override;
    void onCollision(Entity& other) override;

private:
    sf::Vector2f m_direction;
    float m_lifetime;
};

} // namespace ss
