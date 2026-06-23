#include "Game.hpp"
#include "MenuState.hpp"
#include "PlayState.hpp"
#include "GameOverState.hpp"
#include <iostream>

namespace ss {

Game::Game()
    : m_window(sf::VideoMode(WINDOW_WIDTH, WINDOW_HEIGHT), WINDOW_TITLE, sf::Style::Close)
    , m_running(true) {
    
    m_window.setFramerateLimit(FRAME_RATE_LIMIT);
    m_window.setVerticalSyncEnabled(true);
    
    loadResources();
    
    // Start with menu state
    pushState(std::make_unique<MenuState>());
}

Game::~Game() {
    // States cleaned up automatically by unique_ptr
}

void Game::run() {
    while (m_running && m_window.isOpen()) {
        const float deltaTime = m_clock.restart().asSeconds();
        
        processEvents();
        update(deltaTime);
        render();
    }
}

void Game::pushState(StatePtr state) {
    if (!m_states.empty()) {
        m_states.top()->onExit();
    }
    state->onEnter();
    m_states.push(std::move(state));
}

void Game::popState() {
    if (!m_states.empty()) {
        m_states.top()->onExit();
        m_states.pop();
    }
    if (!m_states.empty()) {
        m_states.top()->onEnter();
    }
}

void Game::changeState(StatePtr state) {
    while (!m_states.empty()) {
        m_states.pop();
    }
    state->onEnter();
    m_states.push(std::move(state));
}

void Game::processEvents() {
    sf::Event event;
    while (m_window.pollEvent(event)) {
        if (event.type == sf::Event::Closed) {
            m_running = false;
        }
        
        if (!m_states.empty()) {
            m_states.top()->handleInput(*this, event);
        }
    }
}

void Game::update(float deltaTime) {
    // Clamp delta time to prevent spiral of death
    const float dt = std::min(deltaTime, 0.1f);
    
    if (!m_states.empty()) {
        m_states.top()->update(*this, dt);
    }
}

void Game::render() {
    m_window.clear(BACKGROUND_COLOR);
    
    if (!m_states.empty()) {
        m_states.top()->render(*this, m_window);
    }
    
    m_window.display();
}

void Game::loadResources() {
    // Create procedural textures (no external files needed for basic shapes)
    // Fonts will need to be available or we use default
    
    try {
        // Try to load system font as fallback
        const std::vector<std::string> fontPaths = {
            "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",
            "/usr/share/fonts/TTF/DejaVuSans.ttf",
            "/usr/share/fonts/dejavu/DejaVuSans.ttf",
            "assets/arial.ttf",
            "C:/Windows/Fonts/arial.ttf"
        };
        
        bool fontLoaded = false;
        for (const auto& path : fontPaths) {
            sf::Font testFont;
            if (testFont.loadFromFile(path)) {
                m_fonts.load("main", path);
                fontLoaded = true;
                break;
            }
        }
        
        if (!fontLoaded) {
            std::cerr << "Warning: No font found, UI text will not display\n";
        }
    } catch (const std::exception& e) {
        std::cerr << "Resource warning: " << e.what() << "\n";
    }
}

} // namespace ss
