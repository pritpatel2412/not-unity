#include "GameOverState.hpp"
#include "Game.hpp"
#include "MenuState.hpp"
#include "PlayState.hpp"

namespace ss {

GameOverState::GameOverState()
    : m_blinkTimer(0.0f)
    , m_showPrompt(true) {}

void GameOverState::handleInput(Game& game, const sf::Event& event) {
    if (event.type == sf::Event::KeyPressed) {
        if (event.key.code == sf::Keyboard::Enter || 
            event.key.code == sf::Keyboard::Space) {
            game.changeState(std::make_unique<PlayState>());
        }
        if (event.key.code == sf::Keyboard::Escape) {
            game.changeState(std::make_unique<MenuState>());
        }
    }
}

void GameOverState::update(Game& game, float deltaTime) {
    m_blinkTimer += deltaTime;
    if (m_blinkTimer > 0.6f) {
        m_blinkTimer = 0.0f;
        m_showPrompt = !m_showPrompt;
    }
}

void GameOverState::render(Game& game, sf::RenderWindow& window) {
    // Darken background
    sf::RectangleShape overlay(sf::Vector2f(WINDOW_WIDTH, WINDOW_HEIGHT));
    overlay.setFillColor(sf::Color(0, 0, 0, 180));
    window.draw(overlay);
    
    try {
        const sf::Font& font = game.getFonts().get("main");
        const auto& player = game.getWorld().getPlayer();
        const auto& world = game.getWorld();
        
        // Game Over
        m_gameOverText.setFont(font);
        m_gameOverText.setString("GAME OVER");
        m_gameOverText.setCharacterSize(72);
        m_gameOverText.setFillColor(sf::Color::Red);
        m_gameOverText.setStyle(sf::Text::Bold);
        m_gameOverText.setPosition(
            WINDOW_WIDTH / 2.0f - m_gameOverText.getLocalBounds().width / 2.0f,
            150.0f
        );
        window.draw(m_gameOverText);
        
        // Final score
        m_scoreText.setFont(font);
        m_scoreText.setString("Final Score: " + std::to_string(player.getScore()));
        m_scoreText.setCharacterSize(36);
        m_scoreText.setFillColor(UI_TEXT_COLOR);
        m_scoreText.setPosition(
            WINDOW_WIDTH / 2.0f - m_scoreText.getLocalBounds().width / 2.0f,
            280.0f
        );
        window.draw(m_scoreText);
        
        // Kills
        m_killsText.setFont(font);
        m_killsText.setString("Enemies Defeated: " + std::to_string(player.getKills()));
        m_killsText.setCharacterSize(28);
        m_killsText.setFillColor(UI_TEXT_COLOR);
        m_killsText.setPosition(
            WINDOW_WIDTH / 2.0f - m_killsText.getLocalBounds().width / 2.0f,
            340.0f
        );
        window.draw(m_killsText);
        
        // Survival time
        const int minutes = static_cast<int>(world.getSurvivalTime()) / 60;
        const int seconds = static_cast<int>(world.getSurvivalTime()) % 60;
        m_timeText.setFont(font);
        m_timeText.setString("Survived: " + 
            std::to_string(minutes) + ":" + 
            (seconds < 10 ? "0" : "") + std::to_string(seconds));
        m_timeText.setCharacterSize(28);
        m_timeText.setFillColor(UI_TEXT_COLOR);
        m_timeText.setPosition(
            WINDOW_WIDTH / 2.0f - m_timeText.getLocalBounds().width / 2.0f,
            390.0f
        );
        window.draw(m_timeText);
        
        // Wave
        m_waveText.setFont(font);
        m_waveText.setString("Reached Wave: " + std::to_string(world.getWave()));
        m_waveText.setCharacterSize(28);
        m_waveText.setFillColor(sf::Color(255, 200, 50));
        m_waveText.setPosition(
            WINDOW_WIDTH / 2.0f - m_waveText.getLocalBounds().width / 2.0f,
            440.0f
        );
        window.draw(m_waveText);
        
        // Restart prompt
        if (m_showPrompt) {
            m_restartText.setFont(font);
            m_restartText.setString("Press ENTER to Restart");
            m_restartText.setCharacterSize(28);
            m_restartText.setFillColor(sf::Color::Green);
            m_restartText.setPosition(
                WINDOW_WIDTH / 2.0f - m_restartText.getLocalBounds().width / 2.0f,
                520.0f
            );
            window.draw(m_restartText);
        }
        
        // Menu option
        m_menuText.setFont(font);
        m_menuText.setString("Press ESC for Menu");
        m_menuText.setCharacterSize(24);
        m_menuText.setFillColor(sf::Color(200, 200, 200));
        m_menuText.setPosition(
            WINDOW_WIDTH / 2.0f - m_menuText.getLocalBounds().width / 2.0f,
            570.0f
        );
        window.draw(m_menuText);
        
    } catch (const std::exception&) {
        // Fallback rendering
    }
}

void GameOverState::onEnter() {
    m_blinkTimer = 0.0f;
    m_showPrompt = true;
}

} // namespace ss
