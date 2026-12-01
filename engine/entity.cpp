#include "entity.hpp"
#include <utility>

// ====================
// Entity
// ====================

Entity::Entity(std::unique_ptr<sf::Shape> shp)
    : _shape(std::move(shp)),
    _position(0.f, 0.f) {
}

sf::Vector2f Entity::get_position() const {

    return _position;
}

void Entity::set_position(const sf::Vector2f& pos) {

    _position = pos;

    _shape->setPosition(_position);
}

void Entity::move(const sf::Vector2f& pos) {

    set_position(_position + pos);
}

void Entity::update(const float& dt) {
}


// ====================
// Entity Manager
// ====================

void EntityManager::update(const float& dt) {

    // Update all entities
    for (std::shared_ptr<Entity>& ent : list) {

        ent->update(dt);
    }
}

void EntityManager::render() {

    // Render all entities
    for (const std::shared_ptr<Entity>& ent : list) {

        ent->render();
    }
}