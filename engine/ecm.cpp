#include "ecm.hpp"
#include <algorithm>

// ====================
// Entity implementation
// ====================

// Constructor
Entity::Entity()
    : _position(0.f, 0.f),
    _rotation(0.f),
    _alive(true),
    _visible(true),
    _for_deletion(false) {
}

// Destructor
Entity::~Entity() = default;


// Update all components
void Entity::update(const float& dt) {

    // Do not update inactive entities
    if (!_alive || _for_deletion) {
        return;
    }

    for (const auto& component : _components) {

        if (!component->is_for_deletion()) {

            component->update(dt);
        }
    }

    // Remove components marked for deletion
    _components.erase(

        std::remove_if(
            _components.begin(),
            _components.end(),

            [](const std::shared_ptr<Component>& c) {

                return c->is_for_deletion();
            }
        ),

        _components.end()
    );
}


// Render all components
void Entity::render() {

    // Do not render invisible entities
    if (!_visible || _for_deletion) {
        return;
    }

    for (const auto& component : _components) {

        if (!component->is_for_deletion()) {

            component->render();
        }
    }
}


// ====================
// Position functions
// ====================

const sf::Vector2f& Entity::get_position() const {

    return _position;
}

void Entity::set_position(
    const sf::Vector2f& position
) {

    _position = position;
}


// ====================
// Rotation functions
// ====================

float Entity::get_rotation() const {

    return _rotation;
}

void Entity::set_rotation(float rotation) {

    _rotation = rotation;
}


// ====================
// Alive functions
// ====================

bool Entity::is_alive() const {

    return _alive;
}

void Entity::set_alive(bool alive) {

    _alive = alive;
}


// ====================
// Visibility functions
// ====================

bool Entity::is_visible() const {

    return _visible;
}

void Entity::set_visible(bool visible) {

    _visible = visible;
}


// ====================
// Deletion functions
// ====================

bool Entity::is_for_deletion() const {

    return _for_deletion;
}

void Entity::set_for_delete() {

    _for_deletion = true;
}


// ====================
// Component implementation
// ====================

Component::Component(Entity* const p)
    : _parent(p),
    _for_deletion(false) {
}

Component::~Component() = default;

bool Component::is_for_deletion() const {

    return _for_deletion;
}

void Component::set_for_delete() {

    _for_deletion = true;
}


// ====================
// Entity Manager
// ====================

void EntityManager::update(const float& dt) {

    // Update all entities
    for (const auto& ent : list) {

        if (!ent->is_for_deletion()) {

            ent->update(dt);
        }
    }

    // Remove entities marked for deletion
    list.erase(

        std::remove_if(
            list.begin(),
            list.end(),

            [](const std::shared_ptr<Entity>& ent) {

                return ent->is_for_deletion();
            }
        ),

        list.end()
    );
}

void EntityManager::render() {

    // Render all entities
    for (const auto& ent : list) {

        ent->render();
    }
}