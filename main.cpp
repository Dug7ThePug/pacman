#include "game_parameters.hpp"
#include "game_system.hpp"
#include "scenes.hpp"
#include <iostream>
#include <exception>

using param = Parameters;

int main() {

    try {

        // Create menu scene
        Scenes::menu =
            std::make_shared<MenuScene>();

        Scenes::menu->load();

        // Create game scene
        Scenes::game =
            std::make_shared<GameScene>();

        Scenes::game->load();

        // Start on menu scene
        GameSystem::set_active_scene(
            Scenes::menu
        );

        // Start game engine
        GameSystem::start(
            param::game_width,
            param::game_height,
            "Pacman",
            static_cast<float>(param::time_step)
        );
    }
    catch (const std::exception& error) {

        std::cerr << error.what() << std::endl;

        return 1;
    }

    return 0;
}