#pragma once

struct Parameters {

    // Window settings
    static constexpr int game_width = 800;
    static constexpr int game_height = 600;

    // Game timing
    static constexpr float time_step = 1.f / 60.f;

    // Font settings
    static constexpr const char* font_path =
        "assets/fonts/RobotoMono-Regular.ttf";

    static constexpr unsigned int menu_text_size = 40;

    // Entity settings
    static constexpr float entity_size = 12.f;

    // Ghost settings
    static constexpr int ghost_count = 4;

    static constexpr float ghost_spacing = 100.f;
};