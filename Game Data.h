#pragma once
#include "iostream"
#include "vector"

#include "Level.h"
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>

namespace DebugSettings
{
    extern bool debug_menu_enabled;
    extern bool show_circle_lines;
    extern bool show_corner_dots;
    extern bool show_in_game_timer;
    extern bool show_more_timer_infomation;
}

namespace General_Settings
{
    extern float music_volume;
    extern float sound_volume;

    extern bool shadow_enable;
}

namespace LevelSettings
{
    extern string level_name;
    extern float end_level_time; // seconds

    extern sf::Color main_rect_col;
    extern sf::Color enemies_col;
    extern sf::Color bg_col;
}

namespace Section_settings
{
    extern bool pop_sound;
    extern bool shield_sound;
    extern bool shield_activation_sound;
    extern bool shield_deactivation_sound;
    extern bool restart_sound;
    extern bool death_sound;
}

namespace Level_Selector
{
    extern std::vector<Level> levels;
    // [standart][standart][standart][boss] {bonus}
    // [standart][standart][standart][boss] {bonus}
    // [standart][standart][standart][boss] {bonus}
    // [standart][standart][standart][boss] {bonus}
    extern int levels_unlocked; // 4*4 
    extern int bonus_levels_unlocked; // 1*4 
}

namespace Game_Data
{
    extern bool shield;
    extern bool invinsible;
    extern bool TRUE_invinsible;
    extern bool GameOverFlag;
    extern bool clicked;
}

namespace Additional_Game_Data
{
    extern int seed;

    extern float last_time;
    extern float hard_multiplier;

    extern bool hard_mode;
    extern bool sound_effects;
    
    extern float max_invinsible_time;
    extern float max_shield_reload_time;
    extern float invinsible_time;
    extern float shield_reload_time;

    extern std::vector<sf::Sound> sounds;
}