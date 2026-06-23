#pragma once

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <string>

namespace ss {

// Window settings
inline constexpr unsigned int WINDOW_WIDTH = 1280;
inline constexpr unsigned int WINDOW_HEIGHT = 720;
inline constexpr unsigned int FRAME_RATE_LIMIT = 60;
inline const std::string WINDOW_TITLE = "Survival Shooter";

// Player settings
inline constexpr float PLAYER_SPEED = 300.0f;
inline constexpr float PLAYER_SIZE = 24.0f;
inline constexpr int PLAYER_MAX_HEALTH = 100;
inline constexpr float PLAYER_INVINCIBILITY_TIME = 1.5f;
inline constexpr float PLAYER_SHOOT_COOLDOWN = 0.15f;

// Bullet settings
inline constexpr float BULLET_SPEED = 600.0f;
inline constexpr float BULLET_SIZE = 6.0f;
inline constexpr float BULLET_LIFETIME = 2.0f;

// Enemy settings
inline constexpr float ENEMY_BASE_SPEED = 80.0f;
inline constexpr float ENEMY_SIZE = 20.0f;
inline constexpr float ENEMY_SPAWN_INTERVAL = 1.5f;
inline constexpr float ENEMY_MIN_SPAWN_DIST = 400.0f;
inline constexpr int ENEMY_DAMAGE = 20;
inline constexpr float ENEMY_SPAWN_INTERVAL_MIN = 0.3f;

// Game mechanics
inline constexpr int SCORE_PER_KILL = 100;
inline constexpr int SCORE_PER_SECOND = 10;
inline constexpr float DIFFICULTY_SCALE_INTERVAL = 15.0f;

// Colors
inline const sf::Color PLAYER_COLOR{50, 200, 50};
inline const sf::Color ENEMY_COLOR{200, 50, 50};
inline const sf::Color BULLET_COLOR{255, 255, 100};
inline const sf::Color BACKGROUND_COLOR{20, 20, 30};
inline const sf::Color UI_TEXT_COLOR{255, 255, 255};

// Asset paths
inline const std::string ASSETS_DIR = "assets/";

} // namespace ss
