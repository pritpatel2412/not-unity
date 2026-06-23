#pragma once

#include "GameState.hpp"
#include <SFML/Graphics.hpp>

namespace ss {

class MenuState : public GameState {
public:
    MenuState();

    void handleInput(Game& game, const sf::Event& event) override;
    void update(Game& game, float deltaTime) override;
    void render(Game& game, sf::RenderWindow& window) override;
    void onEnter() override;

private:
    sf::Text m_titleText;
    sf::Text m_startText;
    sf::Text m_quitText;
    sf::Text m_controlsText;
    float m_blinkTimer;
    bool m_showPrompt;
};

} // namespace ss
