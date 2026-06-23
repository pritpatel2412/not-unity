#include "PlayState.hpp"
#include "Game.hpp"
#include "GameOverState.hpp"
#include <cmath>

namespace ss {

PlayState::PlayState() {}

void PlayState::handleInput(Game& game, const sf::Event& event) {
    auto& player = game.getWorld().getPlayer();
    auto& window = game.getWindow();
    
    // Shooting on mouse click
    if (event.type == sf::Event::MouseButtonPressed) {
        if (event.mouseButton.button == sf::Mouse::Left && player.canShoot()) {
            const sf::Vector2f playerPos = player.getPosition();
            const sf::Vector2i mousePixelPos = sf::Mouse::getPosition(window);
            const sf::Vector2f mouseWorldPos = window.mapPixelToCoords(mousePixelPos);
            
            sf::Vector2f direction = mouseWorldPos - playerPos;
            const float len = std::sqrt(direction.x * direction.x + direction.y * direction.y);
            if (len > 0.0f) {
                direction.x /= len;
                direction.y /= len;
            }
            
            game.getWorld().spawnBullet(playerPos.x, playerPos.y, direction);
            player.resetShootTimer();
        }
    }
    
    if (event.type == sf::Event::KeyPressed) {
        if (event.key.code == sf::Keyboard::Escape) {
            game.changeState(std::make_unique<MenuState>());
        }
    }
}

void PlayState::update(Game& game, float deltaTime) {
    auto& world = game.getWorld();
    auto& player = world.getPlayer();
    
    // Handle continuous input
    player.handleInput(game.getWindow());
    
    // Update world
    world.update(deltaTime);
    
    // Check game over
    if (world.isGameOver()) {
        game.changeState(std::make_unique<GameOverState>());
        return;
    }
    
    // Update UI
    updateUI(game);
}

void PlayState::render(Game& game, sf::RenderWindow& window) {
    // Render game world
    game.getWorld().render(window);
    
    // Render UI
    drawUI(window, game);
}

void PlayState::onEnter() {
    game.getWorld().reset();
}

void PlayState::onExit() {
    // Cleanup if needed
}

void PlayState::updateUI(const Game& game) {
    try {
        const sf::Font& font = game.getFonts().get("main");
        const auto& player = game.getWorld().getPlayer();
        const auto& world = game.getWorld();
        
        m_scoreText.setFont(font);
        m_scoreText.setString("Score: " + std::to_string(player.getScore()));
        m_scoreText.setCharacterSize(24);
        m_scoreText.setFillColor(UI_TEXT_COLOR);
        m_scoreText.setPosition(20, 20);
        
        m_killsText.setFont(font);
        m_killsText.setString("Kills: " + std::to_string(player.getKills()));
        m_killsText.setCharacterSize(24);
        m_killsText.setFillColor(UI_TEXT_COLOR);
        m_killsText.setPosition(20, 50);
        
        m_timeText.setFont(font);
        const int minutes = static_cast<int>(world.getSurvivalTime()) / 60;
        const int seconds = static_cast<int>(world.getSurvivalTime()) % 60;
        m_timeText.setString("Time: " + 
            std::to_string(minutes) + ":" + 
            (seconds < 10 ? "0" : "") + std::to_string(seconds));
        m_timeText.setCharacterSize(24);
        m_timeText.setFillColor(UI_TEXT_COLOR);
        m_timeText.setPosition(WINDOW_WIDTH - 200, 20);
        
        m_waveText.setFont(font);
        m_waveText.setString("Wave: " + std::to_string(world.getWave()));
        m_waveText.setCharacterSize(24);
        m_waveText.setFillColor(sf::Color(255, 200, 50));
        m_waveText.setPosition(WINDOW_WIDTH - 200, 50);
        
        // Health bar
        const float healthPercent = static_cast<float>(player.getHealth()) / PLAYER_MAX_HEALTH;
        m_healthBarBg.setSize(sf::Vector2f(200, 20));
        m_healthBarBg.setFillColor(sf::Color(50, 50, 50));
        m_healthBarBg.setPosition(20, 90);
        
        m_healthBarFill.setSize(sf::Vector2f(200 * healthPercent, 20));
        m_healthBarFill.setFillColor(healthPercent > 0.5f ? sf::Color::Green : 
                                    healthPercent > 0.25f ? sf::Color::Yellow : sf::Color::Red);
        m_healthBarFill.setPosition(20, 90);
        
    } catch (const std::exception&) {
        // Font unavailable
    }
}

void PlayState::drawUI(sf::RenderWindow& window, const Game& game) {
    window.draw(m_scoreText);
    window.draw(m_killsText);
    window.draw(m_timeText);
    window.draw(m_waveText);
    window.draw(m_healthBarBg);
    window.draw(m_healthBarFill);
}

} // namespace ss
