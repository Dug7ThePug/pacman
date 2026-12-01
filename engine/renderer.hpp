#pragma once

#include <SFML/Graphics.hpp>

namespace Renderer {

    // Initialise the renderer
    void initialise(sf::RenderWindow& window);

    // Access the render window
    sf::RenderWindow& get_window();

    // Clean up renderer
    void shutdown();

    // Update renderer
    void update(const float& dt);

    // Add an object to the rendering queue
    void queue(const sf::Drawable* drawable);

    // Draw all queued objects
    void render();
}