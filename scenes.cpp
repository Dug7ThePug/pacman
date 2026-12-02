#include "scenes.hpp"
#include "game_parameters.hpp"
#include "renderer.hpp"
#include "components.hpp"
#include "level_system.hpp"

#include <stdexcept>
#include <array>
#include <cmath>
#include <random>
#include <algorithm>
#include <string>

using param = Parameters;
using gs = GameSystem;
using ls = LevelSystem;


// Define shared scenes
std::shared_ptr<Scene> Scenes::menu;

std::shared_ptr<Scene> Scenes::game;


// ====================
// Menu Scene
// ====================

void MenuScene::load() {

    if (!_font.loadFromFile(param::font_path)) {

        throw std::runtime_error(
            "Failed to load menu font"
        );
    }

    _text.setFont(_font);

    _text.setString("Almost Pacman");

    _text.setCharacterSize(
        param::menu_text_size
    );

    _text.setFillColor(sf::Color::White);

    sf::FloatRect bounds =
        _text.getLocalBounds();

    _text.setOrigin(
        bounds.left + bounds.width / 2.f,
        bounds.top + bounds.height / 2.f
    );

    _text.setPosition(
        param::game_width / 2.f,
        param::game_height / 2.f
    );
}

void MenuScene::update(const float& dt) {

    if (sf::Keyboard::isKeyPressed(
        sf::Keyboard::Space)) {

        gs::set_active_scene(Scenes::game);

        return;
    }

    Scene::update(dt);
}

void MenuScene::render() {

    Renderer::queue(&_text);

    Scene::render();
}


// ====================
// Load Game Scene
// ====================

void GameScene::load() {

    // Clear any existing entities
    unload();

    // Load Pacman level
    ls::load_level(
        param::maze_path,
        param::tile_size
    );

    // Set wall colour
    ls::set_color(
        ls::WALL,
        sf::Color(38, 57, 173)
    );

    // Load score font
    if (!_font.loadFromFile(param::font_path)) {

        throw std::runtime_error(
            "Failed to load game font"
        );
    }

    _text.setFont(_font);

    _text.setCharacterSize(
        param::score_text_size
    );

    _text.setFillColor(sf::Color::White);

    _text.setPosition(
        10.f,
        ls::get_height() *
        param::tile_size + 8.f
    );

    const float radius = param::entity_size;


    // ====================
    // Create Pacman
    // ====================

    {
        auto player =
            std::make_shared<Entity>();

        auto shape =
            player->add_component<ShapeComponent>();

        shape->set_shape<sf::CircleShape>(
            radius
        );

        shape->get_shape().setFillColor(
            sf::Color::Yellow
        );

        shape->get_shape().setOrigin(
            radius,
            radius
        );

        player->add_component<
            PlayerMovementComponent
        >();

        // Store reference to player
        _player = player;

        // Add to entity manager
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


    // ====================
    // Create ghosts
    // ====================

    for (int i = 0; i < param::ghost_count; ++i) {

        auto ghost =
            std::make_shared<Entity>();

        auto shape =
            ghost->add_component<ShapeComponent>();

        shape->set_shape<sf::CircleShape>(
            radius
        );

        shape->get_shape().setFillColor(
            ghost_cols[i % ghost_cols.size()]
        );

        shape->get_shape().setOrigin(
            radius,
            radius
        );

        ghost->add_component<EnemyAIComponent>();

        // Store ghost reference
        _ghosts.push_back(ghost);

        // Add to entity manager
        em.list.push_back(ghost);
    }

    // Set starting positions
    // and create collectible nibbles
    respawn();
}


// ====================
// Create a nibble
// ====================

std::shared_ptr<Entity> GameScene::_make_nibble(
    const sf::Vector2i& pos,
    bool big
) {

    auto nibble =
        std::make_shared<Entity>();

    auto shape =
        nibble->add_component<ShapeComponent>();

    const float radius =
        big
        ? param::big_nibble_size
        : param::small_nibble_size;

    shape->set_shape<sf::CircleShape>(
        radius
    );

    // Set nibble colour
    if (big) {

        shape->get_shape().setFillColor(
            sf::Color(70, 191, 238)
        );
    }
    else {

        shape->get_shape().setFillColor(
            sf::Color::White
        );
    }

    // Centre shape origin
    shape->get_shape().setOrigin(
        radius,
        radius
    );

    // Add pickup behaviour
    nibble->add_component<PickupComponent>(
        big,
        em,
        _score
    );

    // Calculate centre of tile
    const float half_tile =
        param::tile_size / 2.f;

    nibble->set_position(

        ls::get_tile_position(pos) +

        sf::Vector2f(
            half_tile,
            half_tile
        )
    );

    return nibble;
}


// ====================
// Respawn
// ====================

void GameScene::respawn() {

    // Preserve high score
    _high_score = std::max(
        _high_score,
        _score
    );

    // Reset current score
    _score = 0;

    _score_clock.restart();


    // ====================
    // Respawn Pacman
    // ====================

    _player->set_position(
        ls::get_start_position()
    );

    auto player_movement =
        _player->get_compatible_component<
        ActorMovementComponent
        >();

    if (!player_movement.empty()) {

        player_movement[0]->set_speed(
            param::player_speed
        );

        player_movement[0]->reset_motion();
    }


    // ====================
    // Respawn ghosts
    // ====================

    std::vector<sf::Vector2i> ghost_spawns =
        ls::find_tiles(ls::ENEMY);

    if (ghost_spawns.empty()) {

        throw std::runtime_error(
            "No ghost spawn tiles found!"
        );
    }

    static std::mt19937 generator(
        std::random_device{}()
    );

    // Randomise spawn positions
    std::shuffle(
        ghost_spawns.begin(),
        ghost_spawns.end(),
        generator
    );

    const float half_tile =
        param::tile_size / 2.f;

    for (size_t i = 0; i < _ghosts.size(); ++i) {

        auto& ghost = _ghosts[i];

        // Centre ghost on selected tile
        ghost->set_position(

            ls::get_tile_position(
                ghost_spawns[
                    i % ghost_spawns.size()
                ]
            ) +

            sf::Vector2f(
                half_tile,
                half_tile
            )
        );

        auto movement =
            ghost->get_components<
            EnemyAIComponent
            >();

        if (!movement.empty()) {

            movement[0]->set_speed(
                param::ghost_speed
            );

            movement[0]->reset_ai();
        }
    }


    // ====================
    // Reset nibbles
    // ====================

    _nibbles.list.clear();


    // Create white nibbles
    std::vector<sf::Vector2i> nibbleLoc =
        ls::find_tiles(ls::EMPTY);

    for (const sf::Vector2i& nl : nibbleLoc) {

        _nibbles.list.push_back(
            _make_nibble(nl, false)
        );
    }


    // Create blue nibbles
    nibbleLoc =
        ls::find_tiles(ls::WAYPOINT);

    for (const sf::Vector2i& nl : nibbleLoc) {

        _nibbles.list.push_back(
            _make_nibble(nl, true)
        );
    }

    _update_score();
}


// ====================
// Update score display
// ====================

void GameScene::_update_score() {

    _high_score = std::max(
        _high_score,
        _score
    );

    _text.setString(

        "Score: " +
        std::to_string(_score) +

        "     High score: " +
        std::to_string(_high_score)
    );
}


// ====================
// Update Game Scene
// ====================

void GameScene::update(const float& dt) {

    // Return to menu
    if (sf::Keyboard::isKeyPressed(
        sf::Keyboard::Tab)) {

        gs::set_active_scene(Scenes::menu);

        return;
    }

    // Update player and ghosts
    Scene::update(dt);


    // Lambda to calculate distance
    auto vect_distance = [](
        sf::Vector2f a,
        sf::Vector2f b
        ) -> float {

            return std::sqrt(

                (a.x - b.x) * (a.x - b.x) +

                (a.y - b.y) * (a.y - b.y)
            );
        };


    // ====================
    // Ghost collisions
    // ====================

    for (const auto& ghost : _ghosts) {

        float distance = vect_distance(

            ghost->get_position(),

            _player->get_position()
        );

        // Check whether the circles overlap
        if (distance < param::entity_size * 2.f) {

            respawn();

            return;
        }
    }


    // Update all collectible nibbles
    _nibbles.update(dt);

    // Update score display
    _update_score();

    // Start a new round when all nibbles are gone
    if (_nibbles.list.empty()) {

        respawn();
    }
}


// ====================
// Render Game Scene
// ====================

void GameScene::render() {

    // Draw maze first
    ls::render(Renderer::get_window());

    // Queue collectible nibbles
    _nibbles.render();

    // Queue Pacman and ghosts
    Scene::render();

    // Queue score text
    Renderer::queue(&_text);
}


// ====================
// Unload Game Scene
// ====================

void GameScene::unload() {

    _nibbles.list.clear();

    _ghosts.clear();

    _player.reset();

    Scene::unload();
}