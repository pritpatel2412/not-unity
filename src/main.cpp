#include "Game.hpp"
#include <iostream>
#include <exception>

int main() {
    try {
        ss::Game game;
        game.run();
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "Fatal error: " << e.what() << "\n";
        return 1;
    } catch (...) {
        std::cerr << "Unknown fatal error\n";
        return 2;
    }
}
