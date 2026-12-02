#include "components.hpp"
#include "renderer.hpp"
#include "game_parameters.hpp"
#include "level_system.hpp"

#include <cmath>
#include <random>
#include <algorithm>
#include <stdexcept>

using param = Parameters;
using ls = LevelSystem;


// ====================
// Shape Component
// ====================

ShapeComponent::ShapeComponent(Entity* const p)
    : Component(p),
    _shape(std::make_shared<sf::CircleShape>()) {
}

void ShapeComponent::_sync_transform() {

    _shape->setPosition(
        _parent->get_position()
    );

    _shape->setRotation(
        _parent->get_rotation()
    );
}

void ShapeComponent::update(const float& dt) {

    _sync_transform();
}

void ShapeComponent::render() {

    _sync_transform();

    Renderer::queue(_shape.get());
}

sf::Shape& ShapeComponent::get_shape() const {

    return *_shape;
}


// ==========================
// Actor Movement Component
// ==========================

ActorMovementComponent::ActorMovementComponent(Entity* p)
    : Component(p),
    _speed(100.f),
    _target(0.f, 0.f),
    _travelling(false) {
}

void ActorMovementComponent::update(const float& dt) {
}

float ActorMovementComponent::get_speed() const {

    return _speed;
}

void ActorMovementComponent::set_speed(float speed) {

    // Prevent negative or excessive movement speeds
    _speed = std::max(
        0.f,
        std::min(
            speed,
            static_cast<float>(param::max_speed)
        )
    );
}


// Check for wall collisions
bool ActorMovementComponent::_valid_move(
    const sf::Vector2f& pos
) {

    const float r = param::entity_size;

    try {

        // Check all four corners of the entity
        return
            ls::get_tile_at(
                sf::Vector2f(pos.x - r, pos.y - r)
            ) != ls::WALL &&

            ls::get_tile_at(
                sf::Vector2f(pos.x + r, pos.y - r)
            ) != ls::WALL &&

            ls::get_tile_at(
                sf::Vector2f(pos.x - r, pos.y + r)
            ) != ls::WALL &&

            ls::get_tile_at(
                sf::Vector2f(pos.x + r, pos.y + r)
            ) != ls::WALL;
    }
    catch (const std::out_of_range&) {

        // Outside the maze
        return false;
    }
}


// Move entity
void ActorMovementComponent::move(
    const sf::Vector2f& p
) {

    sf::Vector2f new_pos =
        _parent->get_position() + p;

    if (_valid_move(new_pos)) {

        _parent->set_position(new_pos);
    }
}

void ActorMovementComponent::move(float x, float y) {

    move(sf::Vector2f(x, y));
}


// Reset movement after respawning
void ActorMovementComponent::reset_motion() {

    _target = _parent->get_position();

    _travelling = false;
}


// Check adjacent tile
bool ActorMovementComponent::_can_step(
    const sf::Vector2f& direction
) {

    return _valid_move(
        _parent->get_position() +
        direction * param::tile_size
    );
}


// Begin movement towards next tile
void ActorMovementComponent::_begin_step(
    const sf::Vector2f& direction
) {

    _target =
        _parent->get_position() +
        direction * param::tile_size;

    _travelling = true;
}


// Move smoothly towards target tile
void ActorMovementComponent::_advance(
    float& distance
) {

    sf::Vector2f pos =
        _parent->get_position();

    sf::Vector2f delta = _target - pos;

    float remaining = std::sqrt(
        delta.x * delta.x +
        delta.y * delta.y
    );

    if (remaining <= 0.001f) {

        _parent->set_position(_target);

        _travelling = false;

        return;
    }

    float amount = std::min(
        distance,
        remaining
    );

    sf::Vector2f movement =
        delta * (amount / remaining);

    move(movement);

    // Stop if movement is blocked
    if (_parent->get_position() == pos) {

        distance = 0.f;

        _travelling = false;

        return;
    }

    distance -= amount;

    // Reached the centre of the next tile
    if (amount >= remaining) {

        _parent->set_position(_target);

        _travelling = false;
    }
}


// ===========================
// Player Movement Component
// ===========================

PlayerMovementComponent::PlayerMovementComponent(Entity* p)
    : ActorMovementComponent(p) {
}

void PlayerMovementComponent::update(const float& dt) {

    ActorMovementComponent::update(dt);

    // Limit unusually large frame times
    float distance =
        std::min(dt, 0.05f) * _speed;

    sf::Vector2f direction(0.f, 0.f);

    if (sf::Keyboard::isKeyPressed(
        sf::Keyboard::Left)) {

        direction = sf::Vector2f(-1.f, 0.f);
    }
    else if (sf::Keyboard::isKeyPressed(
        sf::Keyboard::Right)) {

        direction = sf::Vector2f(1.f, 0.f);
    }
    else if (sf::Keyboard::isKeyPressed(
        sf::Keyboard::Up)) {

        direction = sf::Vector2f(0.f, -1.f);
    }
    else if (sf::Keyboard::isKeyPressed(
        sf::Keyboard::Down)) {

        direction = sf::Vector2f(0.f, 1.f);
    }

    while (distance > 0.001f) {

        // Choose direction at the centre of a tile
        if (!_travelling) {

            if (direction == sf::Vector2f(0.f, 0.f)) {
                break;
            }

            if (!_can_step(direction)) {
                break;
            }

            _begin_step(direction);
        }

        _advance(distance);
    }
}


// ====================
// Enemy AI Component
// ====================

EnemyAIComponent::EnemyAIComponent(Entity* p)
    : ActorMovementComponent(p),
    _direction(0.f, 0.f),
    _state(ROAMING) {
}

void EnemyAIComponent::reset_ai() {

    reset_motion();

    _direction = sf::Vector2f(0.f, 0.f);

    _state = ROAMING;
}

void EnemyAIComponent::update(const float& dt) {

    static const sf::Vector2f directions[] = {

        sf::Vector2f(1.f, 0.f),

        sf::Vector2f(0.f, 1.f),

        sf::Vector2f(0.f, -1.f),

        sf::Vector2f(-1.f, 0.f)
    };

    static std::mt19937 generator(
        std::random_device{}()
    );

    float distance =
        std::min(dt, 0.05f) * _speed;

    while (distance > 0.001f) {

        // Continue towards the next tile
        if (_travelling) {

            _advance(distance);

            // Allow another decision at next tile
            if (!_travelling) {

                _state = ROAMING;
            }

            continue;
        }

        switch (_state) {

        case ROAMING:

            // Choose a direction at waypoints
            // or whenever forward movement is blocked
            if (
                _direction == sf::Vector2f(0.f, 0.f) ||

                ls::get_tile_at(
                    _parent->get_position()
                ) == ls::WAYPOINT ||

                !_can_step(_direction)
                ) {

                _state = ROTATING;
            }
            else {

                // Continue in the same direction
                _begin_step(_direction);
            }

            break;


        case ROTATING:
        {
            std::vector<sf::Vector2f> choices;

            // Opposite of current direction
            sf::Vector2f reverse(
                -_direction.x,
                -_direction.y
            );

            // Find all valid non-reversing directions
            for (const auto& dir : directions) {

                if (dir != reverse &&
                    _can_step(dir)) {

                    choices.push_back(dir);
                }
            }

            // Allow reversing at a dead end
            if (choices.empty() &&
                reverse != sf::Vector2f(0.f, 0.f) &&
                _can_step(reverse)) {

                choices.push_back(reverse);
            }

            // No available direction
            if (choices.empty()) {

                return;
            }

            std::uniform_int_distribution<int>
                random_choice(
                    0,
                    static_cast<int>(choices.size()) - 1
                );

            // Select a valid random direction
            _direction =
                choices[random_choice(generator)];

            _state = ROTATED;

            break;
        }


        case ROTATED:

            // Move away from the current waypoint
            if (!_can_step(_direction)) {

                _state = ROAMING;

                return;
            }

            _begin_step(_direction);

            break;
        }
    }

    ActorMovementComponent::update(dt);
}


// ====================
// Pickup Component
// ====================

PickupComponent::PickupComponent(
    Entity* p,
    bool big,
    const EntityManager& actors,
    int& score
)
    : Component(p),
    _points(
        big
        ? param::big_speed_boost
        : param::small_speed_boost
    ),
    _score_value(
        big
        ? param::big_nibble_score
        : param::small_nibble_score
    ),
    _actors(actors),
    _score(score) {
}

void PickupComponent::update(const float& dt) {

    if (_parent->is_for_deletion()) {
        return;
    }

    // Check all player and ghost entities
    for (const auto& e : _actors.list) {

        if (!e->is_alive() ||
            e->is_for_deletion()) {

            continue;
        }

        sf::Vector2f difference =
            e->get_position() -
            _parent->get_position();

        float distance_squared =
            difference.x * difference.x +
            difference.y * difference.y;

        // Check whether an actor reached the nibble
        const float pickup_distance = 12.f;

        if (distance_squared <
            pickup_distance * pickup_distance) {

            auto comp =
                e->get_compatible_component<
                ActorMovementComponent
                >();

            if (!comp.empty()) {

                // Increase movement speed
                comp[0]->set_speed(
                    comp[0]->get_speed() + _points
                );

                // Award score only to Pacman
                if (!e->get_components<
                    PlayerMovementComponent
                >().empty()) {

                    _score += _score_value;
                }

                // Remove collected nibble
                _parent->set_for_delete();

                break;
            }
        }
    }
}