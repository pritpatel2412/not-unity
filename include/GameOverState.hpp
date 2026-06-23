#pragma once

#include "GameState.hpp"
#include <SFML/Graphics.hpp>

namespace ss {

class GameOverState : public GameState {
public:
    GameOverState();

    void handleInput(Game& game, const sf::Event& event) override;
    void update(Game& game, float deltaTime) override;
    void render(Game& game, sf::RenderWindow& window) override;
    void onEnter() override;

private:
    sf::Text m_gameOverText;
    sf::Text m_scoreText;
    sf::Text m_killsText;
    sf::Text m_timeText;
    sf::Text m_restartText;
    sf::Text m_menuText;
    float m_blinkTimer;
    bool m_showPrompt;
};

} // namespace ss
