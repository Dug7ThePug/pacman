#pragma once

#include "game_system.hpp"


// ====================
// Menu Scene
// ====================

class MenuScene : public Scene {
public:

    MenuScene() = default;

    void update(const float& dt) override;

    void render() override;

    void load() override;

private:

    sf::Font _font;

    sf::Text _text;
};


// ====================
// Game Scene
// ====================

class GameScene : public Scene {
public:

    GameScene() = default;

    void update(const float& dt) override;

    void render() override;

    void load() override;

    void unload() override;

private:

    sf::Font _font;

    sf::Text _text;

    sf::Clock _score_clock;

    // Reference to Pacman
    std::shared_ptr<Entity> _player;

    // References to all ghosts
    std::vector<std::shared_ptr<Entity>> _ghosts;

    // Scores
    int _score = 0;

    int _high_score = 0;

    // Separate manager for nibbles
    EntityManager _nibbles;

    // Reset game
    void respawn();

    // Create a nibble
    std::shared_ptr<Entity> _make_nibble(
        const sf::Vector2i& pos,
        bool big
    );

    // Update score display
    void _update_score();
};


// ====================
// Available Scenes
// ====================

struct Scenes {

    static std::shared_ptr<Scene> menu;

    static std::shared_ptr<Scene> game;
};