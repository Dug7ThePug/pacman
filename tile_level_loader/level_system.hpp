#pragma once

#include <SFML/Graphics.hpp>
#include <memory>
#include <string>
#include <vector>
#include <map>

class LevelSystem {
public:

    // Different types of tiles
    enum Tile {
        EMPTY,
        START,
        END,
        WALL,
        ENEMY,
        WAYPOINT
    };

    // Load and render level
    static void load_level(
        const std::string& path,
        float tile_size = 100.f
    );

    static void render(sf::RenderWindow& window);

    // Tile colour functions
    static sf::Color get_color(Tile t);
    static void set_color(Tile t, sf::Color c);

    // Get tile at grid coordinates
    static Tile get_tile(sf::Vector2i p);

    // Convert grid coordinates to screen coordinates
    static sf::Vector2f get_tile_position(sf::Vector2i p);

    // Get tile at screen coordinates
    static Tile get_tile_at(sf::Vector2f v);

    // Level information
    static int get_height();
    static int get_width();
    static sf::Vector2f get_start_position();
    static std::vector<sf::Vector2i> find_tiles(Tile t);

protected:

    // Internal array of tiles
    static std::unique_ptr<Tile[]> _tiles;

    // Level dimensions
    static int _width;
    static int _height;

    // Level positioning
    static sf::Vector2f _offset;
    static float _tile_size;

    // Colours associated with tile types
    static std::map<Tile, sf::Color> _colors;

    // Player starting position
    static sf::Vector2f _start_position;

    // Collection of drawable tiles
    static std::vector<
        std::unique_ptr<sf::RectangleShape>
    > _sprites;

    // Generate drawable tiles
    static void build_sprites();

private:

    // Prevent LevelSystem objects being created
    LevelSystem() = delete;
    ~LevelSystem() = delete;
};