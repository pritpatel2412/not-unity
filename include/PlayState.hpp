#pragma once

#include "GameState.hpp"
#include <SFML/Graphics.hpp>

namespace ss {

class PlayState : public GameState {
public:
    PlayState();

    void handleInput(Game& game, const sf::Event& event) override;
    void update(Game& game, float deltaTime) override;
    void render(Game& game, sf::RenderWindow& window) override;
    void onEnter() override;
    void onExit() override;

private:
    sf::Text m_scoreText;
    sf::Text m_healthText;
    sf::Text m_timeText;
    sf::Text m_waveText;
    sf::RectangleShape m_healthBarBg;
    sf::RectangleShape m_healthBarFill;

    void updateUI(const Game& game);
    void drawUI(sf::RenderWindow& window, const Game& game);
};

} // namespace ss
