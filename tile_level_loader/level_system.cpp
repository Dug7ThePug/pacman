#include "level_system.hpp"

#include <fstream>
#include <iostream>
#include <algorithm>
#include <stdexcept>
#include <utility>

// ========================
// Define static variables
// ========================

std::unique_ptr<LevelSystem::Tile[]> LevelSystem::_tiles;

int LevelSystem::_width = 0;
int LevelSystem::_height = 0;

sf::Vector2f LevelSystem::_offset(0.f, 0.f);

float LevelSystem::_tile_size = 100.f;

sf::Vector2f LevelSystem::_start_position(0.f, 0.f);

std::vector<std::unique_ptr<sf::RectangleShape>>
LevelSystem::_sprites;

// Default tile colours
std::map<LevelSystem::Tile, sf::Color>
LevelSystem::_colors{
    { WALL, sf::Color::White },
    { END, sf::Color::Red }
};


// ====================
// Level information
// ====================

int LevelSystem::get_height() {

    return _height;
}

int LevelSystem::get_width() {

    return _width;
}

sf::Vector2f LevelSystem::get_start_position() {

    return _start_position;
}


// ====================
// Tile colours
// ====================

sf::Color LevelSystem::get_color(Tile t) {

    auto it = _colors.find(t);

    // Return transparent if no colour is assigned
    if (it == _colors.end()) {

        return sf::Color::Transparent;
    }

    return it->second;
}

void LevelSystem::set_color(Tile t, sf::Color c) {

    // Add or replace the colour
    _colors[t] = c;

    // Update drawable tiles if a level is loaded
    if (_tiles) {

        build_sprites();
    }
}


// ====================
// Load level
// ====================

void LevelSystem::load_level(
    const std::string& path,
    float tile_size
) {

    // Validate tile size
    if (!(tile_size > 0.f)) {

        throw std::runtime_error(
            "Invalid tile size"
        );
    }

    // Open maze file
    std::ifstream file(path);

    if (!file.is_open()) {

        throw std::runtime_error(
            "Couldn't open level file: " + path
        );
    }

    int w = 0;
    int h = 0;

    bool found_start = false;

    sf::Vector2i start_tile;

    std::string line;

    std::vector<Tile> temp_tiles;

    // Read file one line at a time
    while (std::getline(file, line)) {

        // Handle Windows line endings
        if (!line.empty() && line.back() == '\r') {

            line.pop_back();
        }

        // Set width using first row
        if (h == 0) {

            w = static_cast<int>(line.size());
        }

        // Ensure every row has the same width
        if (w == 0 ||
            static_cast<int>(line.size()) != w) {

            throw std::runtime_error(
                "Invalid maze row width: " + path
            );
        }

        // Read each character in the row
        for (int x = 0; x < w; ++x) {

            const char c = line[x];

            switch (c) {

            case 'w':
                temp_tiles.push_back(WALL);
                break;

            case 's':

                if (found_start) {

                    throw std::runtime_error(
                        "Multiple starting tiles: " + path
                    );
                }

                temp_tiles.push_back(START);

                start_tile = sf::Vector2i(x, h);

                found_start = true;

                break;

            case 'e':
                temp_tiles.push_back(END);
                break;

            case ' ':
                temp_tiles.push_back(EMPTY);
                break;

            case '+':
                temp_tiles.push_back(WAYPOINT);
                break;

            case 'n':
                temp_tiles.push_back(ENEMY);
                break;

            default:

                throw std::runtime_error(
                    "Unknown tile character in: " + path
                );
            }
        }

        // Move to next row
        ++h;
    }

    // Validate level
    if (w == 0 || h == 0 || !found_start) {

        throw std::runtime_error(
            "Invalid level file: " + path
        );
    }

    // Store level dimensions
    _width = w;
    _height = h;
    _tile_size = tile_size;

    // Allocate final tile array
    _tiles = std::make_unique<Tile[]>(w * h);

    // Copy temporary tiles into final array
    std::copy(
        temp_tiles.begin(),
        temp_tiles.end(),
        _tiles.get()
    );

    // Calculate centre of starting tile
    _start_position = get_tile_position(start_tile);

    _start_position += sf::Vector2f(
        _tile_size / 2.f,
        _tile_size / 2.f
    );

    std::cout << "Level " << path
        << " Loaded. "
        << w << "x" << h
        << std::endl;

    // Generate drawable tiles
    build_sprites();
}


// ====================
// Build drawable tiles
// ====================

void LevelSystem::build_sprites() {

    // Remove previously created rectangles
    _sprites.clear();

    // Loop through all rows
    for (int y = 0; y < get_height(); ++y) {

        // Loop through all columns
        for (int x = 0; x < get_width(); ++x) {

            auto s =
                std::make_unique<sf::RectangleShape>();

            // Set tile position
            s->setPosition(
                get_tile_position(sf::Vector2i(x, y))
            );

            // Set tile dimensions
            s->setSize(
                sf::Vector2f(_tile_size, _tile_size)
            );

            // Assign the tile colour
            s->setFillColor(
                get_color(get_tile(sf::Vector2i(x, y)))
            );

            // Transfer ownership into vector
            _sprites.push_back(std::move(s));
        }
    }
}


// ====================
// Coordinate functions
// ====================

sf::Vector2f LevelSystem::get_tile_position(
    sf::Vector2i p
) {

    return _offset + sf::Vector2f(
        static_cast<float>(p.x) * _tile_size,
        static_cast<float>(p.y) * _tile_size
    );
}

LevelSystem::Tile LevelSystem::get_tile(
    sf::Vector2i p
) {

    // Check grid boundaries
    if (p.x < 0 || p.y < 0 ||
        p.x >= _width || p.y >= _height) {

        throw std::out_of_range(
            "Tile out of range: " +
            std::to_string(p.x) + "," +
            std::to_string(p.y)
        );
    }

    // Convert 2D coordinates into array index
    return _tiles[(p.y * _width) + p.x];
}

LevelSystem::Tile LevelSystem::get_tile_at(
    sf::Vector2f v
) {

    // Remove level offset
    sf::Vector2f a = v - _offset;

    // Check screen coordinates
    if (!(a.x >= 0.f &&
        a.y >= 0.f &&
        a.x < _width * _tile_size &&
        a.y < _height * _tile_size)) {

        throw std::out_of_range(
            "Screen position outside level"
        );
    }

    // Convert screen position to grid position
    sf::Vector2i grid_position(
        static_cast<int>(a.x / _tile_size),
        static_cast<int>(a.y / _tile_size)
    );

    return get_tile(grid_position);
}


// ====================
// Render level
// ====================

void LevelSystem::render(sf::RenderWindow& window) {

    for (const auto& sprite : _sprites) {

        window.draw(*sprite);
    }
}

std::vector<sf::Vector2i> LevelSystem::find_tiles(Tile t) {

    std::vector<sf::Vector2i> positions;

    for (int y = 0; y < get_height(); ++y) {

        for (int x = 0; x < get_width(); ++x) {

            if (get_tile(sf::Vector2i(x, y)) == t) {

                positions.push_back(
                    sf::Vector2i(x, y)
                );
            }
        }
    }

    return positions;
}