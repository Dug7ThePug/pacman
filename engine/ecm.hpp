#pragma once

#include <SFML/Graphics.hpp>
#include <memory>
#include <vector>
#include <type_traits>
#include <typeinfo>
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

    // Retrieve components of an exact type
    template <typename T>
    std::vector<std::shared_ptr<T>>
        get_components() const;

    // Retrieve components of compatible types
    template <typename T>
    std::vector<std::shared_ptr<T>>
        get_compatible_component() const;

protected:

    // Components belonging to the entity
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

    // Parent entity
    Entity* const _parent;

    // Whether component should be removed
    bool _for_deletion;
};


// ====================
// Add component
// ====================

template <typename T, typename... Targs>
std::shared_ptr<T> Entity::add_component(
    Targs&&... params
) {

    // Check that T inherits from Component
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

    // Add component to the entity
    _components.push_back(sp);

    return sp;
}


// ====================
// Get exact components
// ====================

template <typename T>
std::vector<std::shared_ptr<T>>
Entity::get_components() const {

    // Check that T inherits from Component
    static_assert(
        std::is_base_of<Component, T>::value,
        "T must inherit from Component"
        );

    // Store matching components
    std::vector<std::shared_ptr<T>> ret;

    // Loop through all components
    for (const auto& c : _components) {

        // Ignore components marked for deletion
        if (c->is_for_deletion()) {
            continue;
        }

        // Compare exact component types
        if (typeid(*c) == typeid(T)) {

            ret.push_back(
                std::dynamic_pointer_cast<T>(c)
            );
        }
    }

    return ret;
}


// ==========================
// Get compatible components
// ==========================

template <typename T>
std::vector<std::shared_ptr<T>>
Entity::get_compatible_component() const {

    // Check that T inherits from Component
    static_assert(
        std::is_base_of<Component, T>::value,
        "T must inherit from Component"
        );

    // Store matching components
    std::vector<std::shared_ptr<T>> ret;

    // Loop through all components
    for (const auto& c : _components) {

        // Ignore components marked for deletion
        if (c->is_for_deletion()) {
            continue;
        }

        // Attempt to cast to requested type
        auto component =
            std::dynamic_pointer_cast<T>(c);

        // Add successful matches
        if (component) {

            ret.push_back(component);
        }
    }

    return ret;
}


// ====================
// Entity Manager
// ====================

struct EntityManager {

    // Collection of entities
    std::vector<std::shared_ptr<Entity>> list;

    // Update all entities
    void update(const float& dt);

    // Render all entities
    void render();
};