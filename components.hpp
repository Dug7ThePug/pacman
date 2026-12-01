#pragma once

#include "ecm.hpp"

class ShapeComponent : public Component {
public:

    ShapeComponent() = delete;

    explicit ShapeComponent(Entity* const p);

    void update(const float& dt) override;

    void render() override;

    sf::Shape& get_shape() const;

    // Create a shape of the specified type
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