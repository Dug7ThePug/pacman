#include "scenes.hpp"
#include "game_parameters.hpp"
#include "renderer.hpp"
#include <stdexcept>

using param = Parameters;
using gs = GameSystem;

// Define shared scene pointers
std::shared_ptr<Scene> Scenes::menu;

std::shared_ptr<Scene> Scenes::game;


// ====================
// Menu Scene
// ====================

void MenuScene::load() {

    // Load the menu font
    if (!_font.loadFromFile(param::font_path)) {

        throw std::runtime_error(
            "Failed to load menu font"
        );
    }

    // Set up menu text
    _text.setFont(_font);

    _text.setString("Almost Pacman");

    _text.setCharacterSize(
        param::menu_text_size
    );

    _text.setFillColor(sf::Color::White);

    // Calculate text dimensions
    sf::FloatRect bounds =
        _text.getLocalBounds();

    // Centre text origin
    _text.setOrigin(
        bounds.left + bounds.width / 2.f,
        bounds.top + bounds.height / 2.f
    );

    // Position text in centre of window
    _text.setPosition(
        param::game_width / 2.f,
        param::game_height / 2.f
    );
}

void MenuScene::update(const float& dt) {

    // Space switches to game scene
    if (sf::Keyboard::isKeyPressed(
        sf::Keyboard::Space)) {

        gs::set_active_scene(Scenes::game);

        return;
    }

    Scene::update(dt);
}

void MenuScene::render() {

    // Add text to renderer queue
    Renderer::queue(&_text);

    // Render scene entities
    Scene::render();
}


// ====================
// Game Scene
// ====================

void GameScene::load() {

    // Pacman gameplay will be added later
}

void GameScene::update(const float& dt) {

    // Tab switches back to menu
    if (sf::Keyboard::isKeyPressed(
        sf::Keyboard::Tab)) {

        gs::set_active_scene(Scenes::menu);

        return;
    }

    Scene::update(dt);
}

void GameScene::render() {

    // Render scene entities
    Scene::render();
}

void GameScene::respawn() {

    // Respawn logic will be added later
}