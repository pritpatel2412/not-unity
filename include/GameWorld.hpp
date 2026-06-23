#pragma once

#include "Entity.hpp"
#include "Player.hpp"
#include "Enemy.hpp"
#include "Bullet.hpp"
#include "Particle.hpp"
#include "Constants.hpp"
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <vector>
#include <memory>
#include <random>

namespace ss {

// Forward declaration
class Game;

// Manages all game entities, spawning, and collision
class GameWorld {
public:
    GameWorld();

    // Non-copyable (contains unique resources)
    GameWorld(const GameWorld&) = delete;
    GameWorld& operator=(const GameWorld&) = delete;

    // Movable
    GameWorld(GameWorld&&) noexcept = default;
    GameWorld& operator=(GameWorld&&) noexcept = default;

    ~GameWorld() = default;

    void update(float deltaTime);
    void render(sf::RenderWindow& window) const;
    void reset();

    // Entity spawning
    void spawnBullet(float x, float y, const sf::Vector2f& direction);
    void spawnEnemy();
    void spawnParticles(float x, float y, const sf::Color& color, int count = 8);

    // Accessors
    Player& getPlayer() { return *m_player; }
    const Player& getPlayer() const { return *m_player; }
    bool isGameOver() const { return m_player->isDead(); }
    float getSurvivalTime() const noexcept { return m_survivalTime; }
    int getWave() const noexcept { return m_wave; }

private:
    // Entity containers using smart pointers for memory safety
    std::vector<std::unique_ptr<Bullet>> m_bullets;
    std::vector<std::unique_ptr<Enemy>> m_enemies;
    std::vector<std::unique_ptr<Particle>> m_particles;
    std::unique_ptr<Player> m_player;

    // Spawning system
    float m_spawnTimer;
    float m_survivalTime;
    int m_wave;
    float m_difficultyMultiplier;

    // Random number generation
    std::mt19937 m_rng;
    std::uniform_real_distribution<float> m_distX;
    std::uniform_real_distribution<float> m_distY;
    std::uniform_real_distribution<float> m_distAngle;

    // Systems
    void updateEntities(float deltaTime);
    void handleCollisions();
    void spawnEnemies(float deltaTime);
    void removeDeadEntities();
    void increaseDifficulty();
    sf::Vector2f getRandomSpawnPosition() const;
    bool isTooCloseToPlayer(const sf::Vector2f& pos) const;
};

} // namespace ss
