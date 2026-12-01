#include "renderer.hpp"
#include <queue>
#include <stdexcept>

namespace {

    // Queue of objects waiting to be drawn
    std::queue<const sf::Drawable*> sprites;

    // Pointer to the game window
    sf::RenderWindow* rw = nullptr;
}

// Initialise renderer
void Renderer::initialise(sf::RenderWindow& window) {

    rw = &window;
}

// Return reference to game window
sf::RenderWindow& Renderer::get_window() {

    if (rw == nullptr) {

        throw std::runtime_error(
            "No render window set!"
        );
    }

    return *rw;
}

// Clean up renderer
void Renderer::shutdown() {

    while (!sprites.empty()) {

        sprites.pop();
    }

    rw = nullptr;
}

// Update renderer
void Renderer::update(const float& dt) {

    // Future renderer logic
}

// Add object to render queue
void Renderer::queue(const sf::Drawable* drawable) {

    if (drawable != nullptr) {

        sprites.push(drawable);
    }
}

// Draw queued objects
void Renderer::render() {

    sf::RenderWindow& window = get_window();

    while (!sprites.empty()) {

        window.draw(*sprites.front());

        sprites.pop();
    }
}