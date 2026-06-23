#pragma once

#include "GameState.hpp"
#include "GameWorld.hpp"
#include "ResourceManager.hpp"
#include "Constants.hpp"
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <memory>
#include <stack>

namespace ss {

// Main game class using State Machine pattern
class Game {
public:
    Game();
    ~Game();

    // Non-copyable, non-movable (singleton-like ownership)
    Game(const Game&) = delete;
    Game& operator=(const Game&) = delete;
    Game(Game&&) = delete;
    Game& operator=(Game&&) = delete;

    // Main loop
    void run();

    // State management
    void pushState(StatePtr state);
    void popState();
    void changeState(StatePtr state);

    // Resource access
    TextureManager& getTextures() { return m_textures; }
    SoundBufferManager& getSounds() { return m_sounds; }
    FontManager& getFonts() { return m_fonts; }

    // Game world access
    GameWorld& getWorld() { return m_world; }

    // Window access
    sf::RenderWindow& getWindow() { return m_window; }

    // Quit
    void quit() { m_running = false; }

private:
    sf::RenderWindow m_window;
    bool m_running;

    // State stack
    std::stack<StatePtr> m_states;

    // Game world
    GameWorld m_world;

    // Resource managers (RAII)
    TextureManager m_textures;
    SoundBufferManager m_sounds;
    FontManager m_fonts;

    // Background music
    sf::Music m_music;

    // Timing
    sf::Clock m_clock;

    // Private methods
    void processEvents();
    void update(float deltaTime);
    void render();
    void loadResources();
};

} // namespace ss
