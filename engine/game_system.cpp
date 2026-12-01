#include "game_system.hpp"
#include "renderer.hpp"

// Define active scene
std::shared_ptr<Scene> GameSystem::_active_scene;


// ====================
// GameSystem
// ====================

void GameSystem::start(
    unsigned int width,
    unsigned int height,
    const std::string& name,
    const float& time_step
) {

    // Create the game window
    sf::RenderWindow window(
        sf::VideoMode(width, height),
        name
    );

    // Initialise the renderer
    Renderer::initialise(window);

    _init();

    sf::Clock clock;

    // Main game loop
    while (window.isOpen()) {

        const float dt =
            clock.restart().asSeconds();

        sf::Event event;

        // Handle window events
        while (window.pollEvent(event)) {

            if (event.type == sf::Event::Closed) {

                window.close();
            }
        }

        // Escape closes the game
        if (sf::Keyboard::isKeyPressed(
            sf::Keyboard::Escape)) {

            window.close();
        }

        if (!window.isOpen()) {

            break;
        }

        // Update game
        _update(dt);

        // Clear previous frame
        window.clear();

        // Render game
        _render();

        // Display completed frame
        window.display();

        // Limit frame duration
        const float remaining =
            time_step -
            clock.getElapsedTime().asSeconds();

        if (remaining > 0.f) {

            sf::sleep(sf::seconds(remaining));
        }
    }

    clean();
}

// Initialise game
void GameSystem::_init() {

    // Scenes are loaded in main.cpp
}

// Update game
void GameSystem::_update(const float& dt) {

    // Keep scene alive during update
    auto scene = _active_scene;

    if (scene) {

        scene->update(dt);
    }

    Renderer::update(dt);
}

// Render game
void GameSystem::_render() {

    if (_active_scene) {

        _active_scene->render();
    }

    // Draw everything in the queue
    Renderer::render();
}

// Change active scene
void GameSystem::set_active_scene(
    const std::shared_ptr<Scene>& act_sc
) {

    _active_scene = act_sc;
}

// Reset active scene
void GameSystem::reset() {

    if (_active_scene) {

        _active_scene->unload();

        _active_scene->load();
    }
}

// Clean game resources
void GameSystem::clean() {

    // Clear renderer before destroying entities
    Renderer::shutdown();

    if (_active_scene) {

        _active_scene->unload();

        _active_scene.reset();
    }
}


// ====================
// Scene
// ====================

void Scene::update(const float& dt) {

    em.update(dt);
}

void Scene::render() {

    em.render();
}

void Scene::unload() {

    em.list.clear();
}