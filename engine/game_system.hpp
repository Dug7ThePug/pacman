#pragma once

#include <SFML/Graphics.hpp>
#include <memory>
#include <string>
#include "entity.hpp"

// Forward declaration
class Scene;


// ====================
// GameSystem
// ====================

class GameSystem {
public:

    GameSystem() = delete;

    static void start(
        unsigned int width,
        unsigned int height,
        const std::string& name,
        const float& time_step
    );

    static void clean();

    static void reset();

    static void set_active_scene(
        const std::shared_ptr<Scene>& act_sc
    );

private:

    static void _init();

    static void _update(const float& dt);

    static void _render();

    static std::shared_ptr<Scene> _active_scene;
};


// ====================
// Scene
// ====================

class Scene {
public:

    Scene() = default;

    virtual ~Scene() = default;

    virtual void update(const float& dt);

    virtual void render();

    virtual void load() = 0;

    virtual void unload();

    // Access entities through the entity manager
    std::vector<std::shared_ptr<Entity>>& get_entities() {

        return em.list;
    }

protected:

    // Entity manager for this scene
    EntityManager em;
};