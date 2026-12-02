#pragma once

#include "ecm.hpp"


// ====================
// Shape Component
// ====================

class ShapeComponent : public Component {
public:

    ShapeComponent() = delete;

    explicit ShapeComponent(Entity* const p);

    void update(const float& dt) override;

    void render() override;

    sf::Shape& get_shape() const;

    template <typename T, typename... Targs>
    void set_shape(Targs&&... params) {

        static_assert(
            std::is_base_of<sf::Shape, T>::value,
            "T must inherit from sf::Shape"
            );

        _shape = std::make_shared<T>(
            std::forward<Targs>(params)...
        );
    }

protected:

    std::shared_ptr<sf::Shape> _shape;

private:

    void _sync_transform();
};


// ==========================
// Actor Movement Component
// ==========================

class ActorMovementComponent : public Component {
public:

    explicit ActorMovementComponent(Entity* p);

    ActorMovementComponent() = delete;

    float get_speed() const;

    void set_speed(float speed);

    void move(const sf::Vector2f& p);

    void move(float x, float y);

    void reset_motion();

    void render() override {}

    void update(const float& dt) override;

protected:

    bool _valid_move(const sf::Vector2f& pos);

    bool _can_step(const sf::Vector2f& direction);

    void _begin_step(const sf::Vector2f& direction);

    void _advance(float& distance);

    float _speed;

    sf::Vector2f _target;

    bool _travelling;
};


// ===========================
// Player Movement Component
// ===========================

class PlayerMovementComponent
    : public ActorMovementComponent {

public:

    explicit PlayerMovementComponent(Entity* p);

    void update(const float& dt) override;
};


// ====================
// Enemy AI Component
// ====================

class EnemyAIComponent
    : public ActorMovementComponent {

public:

    explicit EnemyAIComponent(Entity* p);

    void update(const float& dt) override;

    void reset_ai();

protected:

    sf::Vector2f _direction;

    enum state {
        ROAMING,
        ROTATING,
        ROTATED
    };

    state _state;
};


// ====================
// Pickup Component
// ====================

class PickupComponent : public Component {
public:

    explicit PickupComponent(
        Entity* p,
        bool big,
        const EntityManager& actors,
        int& score
    );

    void update(const float& dt) override;

    void render() override {}

private:

    float _points;

    int _score_value;

    const EntityManager& _actors;

    int& _score;
};