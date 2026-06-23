#include "MenuState.hpp"
#include "Game.hpp"
#include "PlayState.hpp"
#include <cmath>

namespace ss {

MenuState::MenuState()
    : m_blinkTimer(0.0f)
    , m_showPrompt(true) {}

void MenuState::handleInput(Game& game, const sf::Event& event) {
    if (event.type == sf::Event::KeyPressed) {
        if (event.key.code == sf::Keyboard::Enter || 
            event.key.code == sf::Keyboard::Space) {
            game.changeState(std::make_unique<PlayState>());
        }
        if (event.key.code == sf::Keyboard::Escape) {
            game.quit();
        }
    }
}

void MenuState::update(Game& game, float deltaTime) {
    m_blinkTimer += deltaTime;
    if (m_blinkTimer > 0.6f) {
        m_blinkTimer = 0.0f;
        m_showPrompt = !m_showPrompt;
    }
}

void MenuState::render(Game& game, sf::RenderWindow& window) {
    try {
        const sf::Font& font = game.getFonts().get("main");
        
        // Title
        m_titleText.setFont(font);
        m_titleText.setString("SURVIVAL SHOOTER");
        m_titleText.setCharacterSize(72);
        m_titleText.setFillColor(sf::Color(255, 200, 50));
        m_titleText.setStyle(sf::Text::Bold);
        m_titleText.setPosition(
            WINDOW_WIDTH / 2.0f - m_titleText.getLocalBounds().width / 2.0f,
            150.0f
        );
        window.draw(m_titleText);
        
        // Start prompt with blink
        if (m_showPrompt) {
            m_startText.setFont(font);
            m_startText.setString("Press ENTER to Start");
            m_startText.setCharacterSize(32);
            m_startText.setFillColor(sf::Color::White);
            m_startText.setPosition(
                WINDOW_WIDTH / 2.0f - m_startText.getLocalBounds().width / 2.0f,
                350.0f
            );
            window.draw(m_startText);
        }
        
        // Controls
        m_controlsText.setFont(font);
        m_controlsText.setString(
            "WASD - Move\n"
            "MOUSE - Aim\n"
            "LEFT CLICK - Shoot\n"
            "ESC - Quit"
        );
        m_controlsText.setCharacterSize(24);
        m_controlsText.setFillColor(sf::Color(200, 200, 200));
        m_controlsText.setPosition(
            WINDOW_WIDTH / 2.0f - m_controlsText.getLocalBounds().width / 2.0f,
            450.0f
        );
        window.draw(m_controlsText);
        
    } catch (const std::exception&) {
        // Font not available, render colored rectangles as fallback
        sf::RectangleShape fallback(sf::Vector2f(400, 50));
        fallback.setFillColor(sf::Color(255, 200, 50));
        fallback.setPosition(WINDOW_WIDTH / 2.0f - 200, 150);
        window.draw(fallback);
    }
}

void MenuState::onEnter() {
    m_blinkTimer = 0.0f;
    m_showPrompt = true;
}

} // namespace ss
