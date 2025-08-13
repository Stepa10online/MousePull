#include "Game Data.h"

// DebugSettings

bool DebugSettings::debug_menu_enabled = false;
bool DebugSettings::show_circle_lines = false;
bool DebugSettings::show_corner_dots = false;
bool DebugSettings::show_in_game_timer = false;
bool DebugSettings::show_more_timer_infomation = false;


// General_Settings

float General_Settings::music_volume = 24; 
float General_Settings::sound_volume = 24; 
bool General_Settings::shadow_enable = true;

// LevelSettings

string LevelSettings::level_name = "No name";
float LevelSettings::end_level_time = 99;
sf::Color LevelSettings::bg_col = { 255,255,255,255 };
sf::Color LevelSettings::enemies_col = { 0,0,0,255 };
sf::Color LevelSettings::main_rect_col = { 0,0,255,255 };


// Section_settings

bool Section_settings::pop_sound = true;
bool Section_settings::shield_sound = true;
bool Section_settings::shield_activation_sound = true;
bool Section_settings::shield_deactivation_sound = true;
bool Section_settings::restart_sound = true;
bool Section_settings::death_sound = true;


// Level_Selector

std::vector<Level> Level_Selector::levels = {};
int Level_Selector::levels_unlocked;
int Level_Selector::bonus_levels_unlocked;


// Game_Data

bool Game_Data::shield = true;
bool Game_Data::invinsible = false;
bool Game_Data::TRUE_invinsible = false;
bool Game_Data::GameOverFlag = false;
bool Game_Data::clicked = false;


// Additional_Game_Data

int Additional_Game_Data::seed = 1;
float Additional_Game_Data::last_time = 0;
float Additional_Game_Data::hard_multiplier = 1.0;
bool Additional_Game_Data::hard_mode = false;
bool Additional_Game_Data::sound_effects = false;
float Additional_Game_Data::max_invinsible_time = 3;
float Additional_Game_Data::max_shield_reload_time = 2;
float Additional_Game_Data::invinsible_time = 0;
float Additional_Game_Data::shield_reload_time = 2;
std::vector<sf::Sound> Additional_Game_Data::sounds = {};


//