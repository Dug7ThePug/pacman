#pragma once

#include <SFML/Graphics.hpp>
#include <memory>
#include <vector>
#include <type_traits>
#include <utility>

// Forward declaration
class Component;


// ====================
// Entity class
// ====================

class Entity {
public:

    Entity();

    virtual ~Entity();

    Entity(const Entity&) = delete;
    Entity& operator=(const Entity&) = delete;

    virtual void update(const float& dt);

    virtual void render();

    // Position functions
    const sf::Vector2f& get_position() const;

    void set_position(const sf::Vector2f& position);

    // Rotation functions
    float get_rotation() const;

    void set_rotation(float rotation);

    // Alive functions
    bool is_alive() const;

    void set_alive(bool alive);

    // Visibility functions
    bool is_visible() const;

    void set_visible(bool visible);

    // Deletion functions
    bool is_for_deletion() const;

    void set_for_delete();

    // Add a component
    template <typename T, typename... Targs>
    std::shared_ptr<T> add_component(Targs&&... params);

protected:

    std::vector<std::shared_ptr<Component>> _components;

    sf::Vector2f _position;

    float _rotation;

    bool _alive;

    bool _visible;

    bool _for_deletion;
};


// ====================
// Component class
// ====================

class Component {
public:

    Component() = delete;

    virtual ~Component();

    bool is_for_deletion() const;

    void set_for_delete();

    virtual void update(const float& dt) = 0;

    virtual void render() = 0;

protected:

    explicit Component(Entity* const p);

    // Entity that owns this component
    Entity* const _parent;

    bool _for_deletion;
};


// ====================
// Add component template
// ====================

template <typename T, typename... Targs>
std::shared_ptr<T> Entity::add_component(
    Targs&&... params
) {

    // Ensure T inherits from Component
    static_assert(
        std::is_base_of<Component, T>::value,
        "T must inherit from Component"
        );

    // Construct the component
    std::shared_ptr<T> sp =
        std::make_shared<T>(
            this,
            std::forward<Targs>(params)...
        );

    // Store component inside entity
    _components.push_back(sp);

    return sp;
}


// ====================
// Entity Manager
// ====================

struct EntityManager {

    std::vector<std::shared_ptr<Entity>> list;

    void update(const float& dt);

    void render();
};