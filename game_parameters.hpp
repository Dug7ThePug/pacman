#pragma once

struct Parameters {

    // Window settings
    static constexpr int game_width = 700;
    static constexpr int game_height = 775;

    // Game timing
    static constexpr float time_step = 1.f / 60.f;

    // Maze settings
    static constexpr const char* maze_path =
        "assets/levels/pacman.txt";

    static constexpr float tile_size = 25.f;

    // Font settings
    static constexpr const char* font_path =
        "assets/fonts/RobotoMono-Regular.ttf";

    static constexpr unsigned int menu_text_size = 40;
    static constexpr unsigned int score_text_size = 22;

    // Entity settings
    static constexpr float entity_size = 12.f;
    static constexpr int ghost_count = 4;

    // Movement speeds
    static constexpr float player_speed = 100.f;
    static constexpr float ghost_speed = 75.f;
    static constexpr float max_speed = 220.f;

    // Nibble sizes
    static constexpr float small_nibble_size = 2.f;
    static constexpr float big_nibble_size = 5.f;

    // Speed increases
    static constexpr float small_speed_boost = 2.f;
    static constexpr float big_speed_boost = 5.f;

    // Scoring
    static constexpr int small_nibble_score = 10;
    static constexpr int big_nibble_score = 50;
};