#include "scenes.hpp"
#include "game_parameters.hpp"
#include "renderer.hpp"
#include <stdexcept>

#include "components.hpp"
#include <array>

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

    // Remove any previously created entities
    em.list.clear();

    const float radius = param::entity_size;

    // ====================
    // Create Pacman
    // ====================

    {
        std::shared_ptr<Entity> player =
            std::make_shared<Entity>();

        // Add shape component
        std::shared_ptr<ShapeComponent> shape =
            player->add_component<ShapeComponent>();

        // Create circle
        shape->set_shape<sf::CircleShape>(radius);

        // Set player colour
        shape->get_shape().setFillColor(
            sf::Color::Yellow
        );

        // Set origin to centre
        shape->get_shape().setOrigin(
            radius,
            radius
        );

        // Set player starting position
        player->set_position(
            sf::Vector2f(
                param::game_width / 2.f,
                param::game_height * 2.f / 3.f
            )
        );

        // Add player to entity manager
        em.list.push_back(player);
    }


    // ====================
    // Ghost colours
    // ====================

    const std::array<sf::Color, 4> ghost_cols = {

        sf::Color(208, 62, 25),    // Blinky

        sf::Color(219, 133, 28),   // Clyde

        sf::Color(70, 191, 238),   // Inky

        sf::Color(234, 130, 229)   // Pinky
    };


    // Calculate starting horizontal position
    const float start_x =
        (param::game_width -
            (param::ghost_count - 1) *
            param::ghost_spacing) / 2.f;


    // ====================
    // Create ghosts
    // ====================

    for (int i = 0; i < param::ghost_count; ++i) {

        std::shared_ptr<Entity> ghost =
            std::make_shared<Entity>();

        // Add shape component
        std::shared_ptr<ShapeComponent> shape =
            ghost->add_component<ShapeComponent>();

        // Create circle
        shape->set_shape<sf::CircleShape>(radius);

        // Set ghost colour
        shape->get_shape().setFillColor(
            ghost_cols[i % ghost_cols.size()]
        );

        // Set origin to centre
        shape->get_shape().setOrigin(
            radius,
            radius
        );

        // Set ghost starting position
        ghost->set_position(
            sf::Vector2f(
                start_x + i * param::ghost_spacing,
                param::game_height / 3.f
            )
        );

        // Add ghost to entity manager
        em.list.push_back(ghost);
    }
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