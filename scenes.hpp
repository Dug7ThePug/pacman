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

private:

    sf::Text _text;

    sf::Clock _score_clock;

    void respawn();
};


// ====================
// Available Scenes
// ====================

struct Scenes {

    static std::shared_ptr<Scene> menu;

    static std::shared_ptr<Scene> game;
};