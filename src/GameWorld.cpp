#include "GameWorld.hpp"
#include "Game.hpp"
#include <cmath>
#include <algorithm>

namespace ss {

GameWorld::GameWorld()
    : m_spawnTimer(0.0f)
    , m_survivalTime(0.0f)
    , m_wave(1)
    , m_difficultyMultiplier(1.0f)
    , m_rng(std::random_device{}())
    , m_distX(0.0f, static_cast<float>(WINDOW_WIDTH))
    , m_distY(0.0f, static_cast<float>(WINDOW_HEIGHT))
    , m_distAngle(0.0f, 6.283185f) {
    
    // Initialize player at center
    m_player = std::make_unique<Player>(
        WINDOW_WIDTH / 2.0f, 
        WINDOW_HEIGHT / 2.0f
    );
}

void GameWorld::update(float deltaTime) {
    if (isGameOver()) return;
    
    m_survivalTime += deltaTime;
    increaseDifficulty();
    
    // Update player
    m_player->update(deltaTime);
    
    // Update all entities
    updateEntities(deltaTime);
    
    // Spawn enemies
    spawnEnemies(deltaTime);
    
    // Handle collisions
    handleCollisions();
    
    // Remove dead entities
    removeDeadEntities();
}

void GameWorld::render(sf::RenderWindow& window) const {
    // Render particles first (background layer)
    for (const auto& particle : m_particles) {
        if (particle->isAlive()) {
            window.draw(*particle);
        }
    }
    
    // Render bullets
    for (const auto& bullet : m_bullets) {
        if (bullet->isAlive()) {
            window.draw(*bullet);
        }
    }
    
    // Render enemies
    for (const auto& enemy : m_enemies) {
        if (enemy->isAlive()) {
            window.draw(*enemy);
        }
    }
    
    // Render player
    if (!m_player->isDead()) {
        window.draw(*m_player);
    }
}

void GameWorld::reset() {
    m_bullets.clear();
    m_enemies.clear();
    m_particles.clear();
    m_player->reset(WINDOW_WIDTH / 2.0f, WINDOW_HEIGHT / 2.0f);
    m_spawnTimer = 0.0f;
    m_survivalTime = 0.0f;
    m_wave = 1;
    m_difficultyMultiplier = 1.0f;
}

void GameWorld::spawnBullet(float x, float y, const sf::Vector2f& direction) {
    m_bullets.push_back(std::make_unique<Bullet>(x, y, direction));
}

void GameWorld::spawnEnemy() {
    sf::Vector2f spawnPos = getRandomSpawnPosition();
    
    // Keep trying if too close to player
    int attempts = 0;
    while (isTooCloseToPlayer(spawnPos) && attempts < 50) {
        spawnPos = getRandomSpawnPosition();
        ++attempts;
    }
    
    auto enemy = std::make_unique<Enemy>(spawnPos.x, spawnPos.y, m_difficultyMultiplier);
    enemy->setTarget(m_player.get());
    m_enemies.push_back(std::move(enemy));
}

void GameWorld::spawnParticles(float x, float y, const sf::Color& color, int count) {
    for (int i = 0; i < count; ++i) {
        const float lifetime = 0.3f + (m_distAngle(m_rng) / 6.283185f) * 0.5f;
        const float size = 2.0f + (m_distAngle(m_rng) / 6.283185f) * 4.0f;
        m_particles.push_back(std::make_unique<Particle>(x, y, color, lifetime, size));
    }
}

void GameWorld::updateEntities(float deltaTime) {
    for (auto& bullet : m_bullets) {
        bullet->update(deltaTime);
    }
    for (auto& enemy : m_enemies) {
        enemy->update(deltaTime);
    }
    for (auto& particle : m_particles) {
        particle->update(deltaTime);
    }
}

void GameWorld::handleCollisions() {
    // Bullet-Enemy collisions
    for (auto& bullet : m_bullets) {
        if (!bullet->isAlive()) continue;
        
        for (auto& enemy : m_enemies) {
            if (!enemy->isAlive()) continue;
            
            if (bullet->intersects(*enemy)) {
                bullet->onCollision(*enemy);
                enemy->onCollision(*bullet);
                
                // Score and effects
                if (!enemy->isAlive()) {
                    m_player->addScore(SCORE_PER_KILL);
                    m_player->addKill();
                    
                    const sf::Vector2f pos = enemy->getPosition();
                    spawnParticles(pos.x, pos.y, ENEMY_COLOR, 12);
                }
                break; // Bullet hits one enemy
            }
        }
    }
    
    // Player-Enemy collisions
    if (!m_player->isInvincible() && !m_player->isDead()) {
        for (auto& enemy : m_enemies) {
            if (!enemy->isAlive()) continue;
            
            if (m_player->intersects(*enemy)) {
                m_player->onCollision(*enemy);
                
                // Push enemy back slightly
                sf::Vector2f pushDir = enemy->getPosition() - m_player->getPosition();
                const float len = std::sqrt(pushDir.x * pushDir.x + pushDir.y * pushDir.y);
                if (len > 0.0f) {
                    pushDir.x /= len;
                    pushDir.y /= len;
                    enemy->move(pushDir.x * 50.0f, pushDir.y * 50.0f);
                }
                
                spawnParticles(m_player->getPosition().x, m_player->getPosition().y, 
                              sf::Color::Red, 8);
                break;
            }
        }
    }
}

void GameWorld::spawnEnemies(float deltaTime) {
    m_spawnTimer -= deltaTime;
    
    if (m_spawnTimer <= 0.0f) {
        spawnEnemy();
        
        // Spawn additional enemies at higher waves
        int extraSpawns = (m_wave - 1) / 2;
        for (int i = 0; i < extraSpawns && i < 5; ++i) {
            spawnEnemy();
        }
        
        const float interval = std::max(ENEMY_SPAWN_INTERVAL_MIN,
            ENEMY_SPAWN_INTERVAL / m_difficultyMultiplier);
        m_spawnTimer = interval;
    }
}

void GameWorld::removeDeadEntities() {
    // Erase-remove idiom with smart pointers
    m_bullets.erase(
        std::remove_if(m_bullets.begin(), m_bullets.end(),
            [](const auto& b) { return !b->isAlive(); }),
        m_bullets.end()
    );
    
    m_enemies.erase(
        std::remove_if(m_enemies.begin(), m_enemies.end(),
            [](const auto& e) { return !e->isAlive(); }),
        m_enemies.end()
    );
    
    m_particles.erase(
        std::remove_if(m_particles.begin(), m_particles.end(),
            [](const auto& p) { return !p->isAlive() || p->isExpired(); }),
        m_particles.end()
    );
}

void GameWorld::increaseDifficulty() {
    const int newWave = static_cast<int>(m_survivalTime / DIFFICULTY_SCALE_INTERVAL) + 1;
    if (newWave > m_wave) {
        m_wave = newWave;
        m_difficultyMultiplier = 1.0f + (m_wave - 1) * 0.3f;
    }
}

sf::Vector2f GameWorld::getRandomSpawnPosition() const {
    // Spawn at edges of screen
    const int edge = static_cast<int>(m_distAngle(m_rng) * 4.0f / 6.283185f) % 4;
    
    switch (edge) {
        case 0: return sf::Vector2f(-ENEMY_SIZE, m_distY(m_rng)); // Left
        case 1: return sf::Vector2f(WINDOW_WIDTH + ENEMY_SIZE, m_distY(m_rng)); // Right
        case 2: return sf::Vector2f(m_distX(m_rng), -ENEMY_SIZE); // Top
        default: return sf::Vector2f(m_distX(m_rng), WINDOW_HEIGHT + ENEMY_SIZE); // Bottom
    }
}

bool GameWorld::isTooCloseToPlayer(const sf::Vector2f& pos) const {
    const sf::Vector2f playerPos = m_player->getPosition();
    const float dx = pos.x - playerPos.x;
    const float dy = pos.y - playerPos.y;
    const float dist = std::sqrt(dx * dx + dy * dy);
    return dist < ENEMY_MIN_SPAWN_DIST;
}

} // namespace ss
