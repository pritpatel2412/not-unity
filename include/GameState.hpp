#pragma once

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <memory>

namespace ss {

// Forward declarations
class Game;

// Abstract base class for game states (State Pattern)
class GameState {
public:
    virtual ~GameState() = default;

    // Pure virtual interface
    virtual void handleInput(Game& game, const sf::Event& event) = 0;
    virtual void update(Game& game, float deltaTime) = 0;
    virtual void render(Game& game, sf::RenderWindow& window) = 0;
    virtual void onEnter() {}
    virtual void onExit() {}
};

using StatePtr = std::unique_ptr<GameState>;

} // namespace ss
