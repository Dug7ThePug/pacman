#include "components.hpp"
#include "renderer.hpp"

// Constructor
ShapeComponent::ShapeComponent(Entity* const p)
    : Component(p),
    _shape(std::make_shared<sf::CircleShape>()) {
}


// Synchronise the shape with its parent entity
void ShapeComponent::_sync_transform() {

    _shape->setPosition(
        _parent->get_position()
    );

    _shape->setRotation(
        _parent->get_rotation()
    );
}


// Update shape
void ShapeComponent::update(const float& dt) {

    _sync_transform();
}


// Render shape
void ShapeComponent::render() {

    _sync_transform();

    Renderer::queue(_shape.get());
}


// Return shape
sf::Shape& ShapeComponent::get_shape() const {

    return *_shape;
}