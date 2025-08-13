#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <iostream>
#include <vector>
#include <random>
#include <fstream>

#include "imgui/imgui.h"
#include "imgui/imgui-SFML.h"

#include "Collision.h"
#include "Point.h"
#include "Bullet.h"
#include "Sound Loader.h"

#include "Debug Menus.h"

#include "Game Data.h"

using namespace sf;
using namespace std;
#define DEBUG true


Font font;

Sound pop1;
Sound pop2;
Sound start1;
Sound shield_start1;
Sound shield_start2;
Sound shield_up1;
Sound shield_up2;
Sound shield_down;
Sound death1;
Sound death2;

void dead()
{
    if (Additional_Game_Data::sound_effects && Section_settings::death_sound)
    {
        Additional_Game_Data::seed = Additional_Game_Data::seed * 1103515245 + 12345;
        if (rand() % 2 == 0)
            death1.play();
        else
            death2.play();

    }
    Game_Data::GameOverFlag = true;
}

void save_time(float time) // save(time, color[3]={main_rect,enemies,bg}, (bool)sfx,(int)sfx_vol, (float)hard_mode_mulitpliers[2], )
{
    ofstream file("save.txt");
    if (!file.is_open()) cout << "Can't open file: [save.txt] " << endl;
    string s_time = to_string(time);
    file << s_time;
    cout << "Saved time = " << time << endl;
}

void load_time()
{
    ifstream sfile("save.txt");
    sfile >> Additional_Game_Data::last_time;
}

int menu()
{

    ImGuiStyle& style = ImGui::GetStyle();

    style.Colors[ImGuiCol_Button] = ImVec4(0.90f, 0.90f, 0.90f, 1.00f);
    style.Colors[ImGuiCol_ButtonHovered] = ImVec4(0.50f, 0.50f, 0.50f, 1.00f);
    style.Colors[ImGuiCol_ButtonActive] = ImVec4(0.80f, 0.80f, 0.80f, 1.00f);
    style.Colors[ImGuiCol_Text] = ImVec4(0.0f, 0.0f, 0.0f, 1.00f);
    style.Colors[ImGuiCol_PopupBg] = ImVec4(0.75, 0.75, 0.75, 1.0);

    style.FramePadding = ImVec2{90,15};
    
    style.WindowRounding = 10;

    ImGui::SetNextWindowBgAlpha(0);
    ImGui::SetNextWindowSize(ImVec2{ 250,200 });
    ImGui::SetNextWindowPos(ImVec2{ 120, 170 });
    ImGui::Begin("Main menu screen", NULL,7);
    {

        if (ImGui::Button(" Start  ")) return 1;        
        if (ImGui::Button("Settings")) return 2;
        if (ImGui::Button(" About  ")) return 3;
        if (ImGui::Button("  Exit  ")) return 4;

    }
    ImGui::End();
    return 0; // nothing happend
}

bool settings = false;
bool about_menu = false;

void update_sound();
bool extra_settings = false;
bool extra_sfx_settings = false;
bool extra_shield_sfx_settings = false;
bool color_ = false;
float m_col[3] = { LevelSettings::main_rect_col.r/255,LevelSettings::main_rect_col.g/255,LevelSettings::main_rect_col.b/255 };
float e_col[3] = { LevelSettings::enemies_col.r/255,LevelSettings::enemies_col.g/255,LevelSettings::enemies_col.b/255 };
float b_col[3] = { LevelSettings::bg_col.r/255,LevelSettings::bg_col.g/255,LevelSettings::bg_col.b/255 };
int main_menu(RenderWindow&window)
{
    ImGui::SFML::Init(window);
    Clock imgui_clock;
    int res = 0;
    while (window.isOpen())
    {
        Event event;
        while (window.pollEvent(event))
        {
            ImGui::SFML::ProcessEvent(event);
            if (event.type == Event::Closed)
                window.close();
        }
        ImGui::SFML::Update(window, imgui_clock.restart());
        res = menu();
        Text mm_title;
        mm_title.setFont(font);
        mm_title.setString("GAME");
        mm_title.setCharacterSize(50);
        mm_title.setFillColor(Color::Black);
        mm_title.setPosition({ 120,80 });
        Text mm_best_time_title;
        mm_best_time_title.setFont(font);
        string best_time = to_string(Additional_Game_Data::last_time);
        mm_best_time_title.setString("Best time: " + best_time);
        mm_best_time_title.setCharacterSize(20);
        mm_best_time_title.setFillColor(Color::Black);
        mm_best_time_title.setPosition({ 130,135 });


        if (res == 1) return 1; // start
        if (res == 2) settings = true;
        if (res == 3) about_menu = true;
        if (res == 4) return 4;

        if (settings)
        {
            ImGuiStyle& style = ImGui::GetStyle();
            
            style.FramePadding = ImVec2{ 4,2 };
            style.WindowRounding = 0;
            style.Colors[ImGuiCol_Border] = ImVec4{ 1,1,1,1 };
            style.Colors[ImGuiCol_WindowBg] = ImVec4{ 1,1,1,1 };
            style.Colors[ImGuiCol_TitleBg] = ImVec4{ 1,1,1,1 };
            style.Colors[ImGuiCol_TitleBgActive] = ImVec4{ 1,1,1,1 };
            style.Colors[ImGuiCol_FrameBg] = ImVec4{ 0.9,0.9,0.9,1 };
            style.Colors[ImGuiCol_FrameBgActive] = ImVec4{ 0.9,0.9,0.9,1 };
            style.Colors[ImGuiCol_FrameBgHovered] = ImVec4{ 0.9,0.9,0.9,1 };
            style.Colors[ImGuiCol_SliderGrab] = ImVec4{ 0.5,0.5,0.5,0.5 };
            style.Colors[ImGuiCol_SliderGrabActive] = ImVec4{ 0.5,0.5,0.5,0.5 };
            ImGui::SetNextWindowPos(ImVec2{ 0,0 });
            ImGui::SetNextWindowSize(ImVec2{ 512,512 });
            ImGui::Begin("Settings", NULL, 7);
            {
                float current_max_invinsible_time = Additional_Game_Data::max_invinsible_time;
                float current_max_shield_reload_time = Additional_Game_Data::max_shield_reload_time;

                ImGui::Text("Settings");
                style.Colors[ImGuiCol_CheckMark] = ImVec4(0.55, 0, 0, 1);
                ImGui::Checkbox("Hard mode", &Additional_Game_Data::hard_mode);
                if (ImGui::IsItemHovered())
                    ImGui::SetTooltip("> 1.5x time multiplier\n> Shorter Game_Data::shield\n> Increasing difficulty\n[Right click for extra settings & restart sliders]");
                if (ImGui::IsItemHovered() && Mouse::isButtonPressed(Mouse::Right))
                {
                    Additional_Game_Data::hard_mode = true;
                    extra_settings = true;
                    Additional_Game_Data::hard_multiplier = 1.5;
                    current_max_invinsible_time = 0.5;
                    current_max_shield_reload_time = 2.5;
                }
                
                if (extra_settings && Additional_Game_Data::hard_mode)
                {
                    ImGui::BeginDisabled(current_max_invinsible_time > 0 ? false : true);
                    ImGui::SliderFloat("Shiled reload time", &current_max_shield_reload_time, 0.1, 6); // Game_Data::shield slider
                    if (ImGui::IsItemHovered())
                        ImGui::SetTooltip("Longer Game_Data::shield reload time -> more multiplier");
                    ImGui::EndDisabled();


                    ImGui::SliderFloat("Game_Data::invinsible time", &current_max_invinsible_time, 0.35, 4); // inv slider
                    if (ImGui::IsItemHovered())
                        if (current_max_invinsible_time == 0)
                            ImGui::SetTooltip("If Game_Data::invinsible time = 0 -> max multimplier");
                        else
                            ImGui::SetTooltip("Shorter Game_Data::invinsible time -> more multiplier");

                    Additional_Game_Data::hard_multiplier = Additional_Game_Data::hard_multiplier / (Additional_Game_Data::max_shield_reload_time / current_max_shield_reload_time) * (Additional_Game_Data::max_invinsible_time / current_max_invinsible_time);
                    if (Additional_Game_Data::max_shield_reload_time == 2.5 && Additional_Game_Data::max_invinsible_time == 0.5) Additional_Game_Data::hard_multiplier = 1.5;
                    if (Additional_Game_Data::max_shield_reload_time == 2 && Additional_Game_Data::max_invinsible_time == 3) Additional_Game_Data::hard_multiplier = 1;
                    if (Additional_Game_Data::hard_multiplier > 5) Additional_Game_Data::hard_multiplier = 5;

                    ImGui::Text("hard multiplier: %.2f", Additional_Game_Data::hard_multiplier);
                }
                if (extra_settings)
                {
                    Additional_Game_Data::max_invinsible_time = current_max_invinsible_time;
                    Additional_Game_Data::max_shield_reload_time = current_max_shield_reload_time;
                }
                else
                {
                    if (Additional_Game_Data::hard_mode)
                    {
                        Additional_Game_Data::hard_multiplier = 1.5;
                        current_max_invinsible_time = 0.5;
                        current_max_shield_reload_time = 2.5;
                        Additional_Game_Data::max_invinsible_time = current_max_invinsible_time;
                        Additional_Game_Data::max_shield_reload_time = current_max_shield_reload_time;
                        Additional_Game_Data::shield_reload_time = 2.5;
                    }
                    else
                    {
                        Additional_Game_Data::hard_multiplier = 1.0;
                        //Additional_Game_Data::max_invinsible_time = 3;
                        //Additional_Game_Data::max_shield_reload_time = 2;
                        Additional_Game_Data::shield_reload_time = 2;
                        Additional_Game_Data::max_invinsible_time = current_max_invinsible_time;
                        Additional_Game_Data::max_shield_reload_time = current_max_shield_reload_time;
                    }
                }

                if (Additional_Game_Data::hard_mode == false) extra_settings = false;
                
                
                
                

                style.Colors[ImGuiCol_CheckMark] = ImVec4(0, 0, 0, 1);
                ImGui::Checkbox("SFX (Sound Effects)", &Additional_Game_Data::sound_effects);
                if (ImGui::IsItemHovered() && ImGui::IsMouseClicked(ImGuiMouseButton_Right))
                {
                    if (extra_sfx_settings)
                        extra_sfx_settings = false;
                    else
                        extra_sfx_settings = true;
                }

                if (Additional_Game_Data::sound_effects)
                {
                    ImGui::SetNextItemWidth(200);
                    if (ImGui::SliderFloat("Sound Volume", &General_Settings::sound_volume, 0, 100, "%.0f"))
                    {
                        pop1.play();
                        update_sound();
                    }
                }
                if (extra_sfx_settings)
                {
                    ImGui::Spacing();
                    ImGui::SameLine();
                    ImGui::BeginGroup();
                    ImGui::Checkbox("Pop sound",&Section_settings::pop_sound);
                    ImGui::Checkbox("Game_Data::shield sound",&Section_settings::shield_sound);

                    if (ImGui::IsItemHovered() && Mouse::isButtonPressed(Mouse::Right))
                        extra_shield_sfx_settings = true;
                    if(extra_shield_sfx_settings)
                    {
                        ImGui::Spacing();
                        ImGui::SameLine();
                        ImGui::BeginGroup();
                        ImGui::Checkbox("Game_Data::shield activation sound", &Section_settings::shield_activation_sound);
                        ImGui::Checkbox("Game_Data::shield deactivation sound", &Section_settings::shield_deactivation_sound);
                        ImGui::EndGroup();
                    }

                    ImGui::Checkbox("Death sound", &Section_settings::death_sound);
                    ImGui::Checkbox("Restart sound", &Section_settings::restart_sound);
                    ImGui::EndGroup();
                }


                if (ImGui::Button("Color"))
                    color_ = !color_;
                if(color_)
                {
                    
                    ImGui::SetNextItemWidth(100);
                    ImGui::ColorEdit3("Main rectangle", m_col);
                    ImGui::SetNextItemWidth(100);
                    ImGui::ColorEdit3("Enemies", e_col);
                    ImGui::SetNextItemWidth(100);
                    ImGui::ColorEdit3("Back Ground", b_col);
                    

                    LevelSettings::main_rect_col = { Uint8(m_col[0]*255),Uint8(m_col[1]*255),Uint8(m_col[2]*255) };
                    LevelSettings::enemies_col =   { Uint8(e_col[0]*255),Uint8(e_col[1]*255),Uint8(e_col[2]*255) };
                    LevelSettings::bg_col =        { Uint8(b_col[0]*255),Uint8(b_col[1]*255),Uint8(b_col[2]*255) };
                }

                ImGui::Checkbox("Enable Debug menu", &DebugSettings::debug_menu_enabled);

                ImGui::Spacing();
                ImGui::Spacing();
                ImGui::Spacing();
                settings = !ImGui::Button("Exit");
            }
            ImGui::End();
            if (Keyboard::isKeyPressed(Keyboard::Escape))
            {

                settings = false;
            }

            res = 2;
        }


        window.clear(Color::White);
        window.draw(mm_title);
        window.draw(mm_best_time_title);
        ImGui::SFML::Render(window);
        window.display();
    }
    return res;
}

bool main_screen = true;


void update_sound()
{
    General_Settings::sound_volume /= 4;
    pop1.setVolume(2 + (General_Settings::sound_volume - 2)); // 2
    pop2.setVolume(pop1.getVolume());
    death1.setVolume(7 + (General_Settings::sound_volume - 7)); // 7
    death2.setVolume(death1.getVolume());
    start1.setVolume(50 + (General_Settings::sound_volume - 50)); // 50
    shield_start1.setVolume(2 + (General_Settings::sound_volume - 2)); // 2
    shield_start2.setVolume(15 + (General_Settings::sound_volume - 15)); // 15
    shield_up2.setVolume(8 + (General_Settings::sound_volume - 8)); // 8
    General_Settings::sound_volume *= 4;
}

int game(RenderWindow& window);
int pause_menu(RenderWindow& window);
bool pause = false;

int main()
{
    RenderWindow window(VideoMode(512, 512), "SFML works!",0);
    window.setFramerateLimit(60);
    font.loadFromFile("MonaspaceXenon-ExtraLight.otf");
    load_time();
    if (main_menu(window) == 4) return 0;
    while (true)
    {
        if (game(window) == 2) main_screen = true;
        load_time();
        if (Keyboard::isKeyPressed(Keyboard::P))
            pause = true;
        if (pause) pause_menu(window);
        if (main_menu(window) == 4)
        {
            return 0;
        }
    }
}

int pause_menu(RenderWindow& window)
{
    ImGui::SFML::Init(window);
    Clock imgui_clock;
    while (window.isOpen())
    {

        Event event;
        while (window.pollEvent(event))
        {
            ImGui::SFML::ProcessEvent(event);
            if (event.type == Event::Closed)
                window.close();
        }
        ImGui::SFML::Update(window, imgui_clock.restart());

        window.clear(Color::Magenta);
        ImGui::SFML::Render(window);
        window.display();
    }

    ImGui::SFML::Shutdown();
    return 0;
}

int frame_rate = 60;
int game(RenderWindow& window)
{
    ImGui::SFML::Init(window);
    RectangleShape player(Vector2f{ 22.5, 22.5 });
    player.setFillColor(Color::Blue);
    Point points[4];

    player.setPosition(300, 300);

    RectangleShape Invinsible_progress_bar(Vector2f(50, 50));
    Invinsible_progress_bar.setFillColor(Color::Cyan);
    RectangleShape Shield_progress_bar(Vector2f(1, 50));
    Shield_progress_bar.setFillColor(Color::Green);

    update_sound();
    // TEXTS


    Text text_GameOver;
    text_GameOver.setFont(font);
    text_GameOver.setString("GAME OVER");
    text_GameOver.setCharacterSize(50);
    text_GameOver.setFillColor(Color::Black);
    text_GameOver.setPosition({ 120,180 });

    Text PRS_R_TO_CNT;
    PRS_R_TO_CNT.setFont(font);
    PRS_R_TO_CNT.setString("press \"R\" to continue");
    PRS_R_TO_CNT.setCharacterSize(20);
    PRS_R_TO_CNT.setFillColor(Color::Black);
    PRS_R_TO_CNT.setPosition({ 130,230 });

    Text PRS_LKM_TO_CNT;
    PRS_LKM_TO_CNT.setFont(font);
    PRS_LKM_TO_CNT.setString("press \"LKM\" to continue");
    PRS_LKM_TO_CNT.setCharacterSize(20);
    PRS_LKM_TO_CNT.setFillColor(Color::Black);
    PRS_LKM_TO_CNT.setPosition({ 110,230 });

    Text PRS_S_TO_SNDFF;
    PRS_S_TO_SNDFF.setFont(font);
    PRS_S_TO_SNDFF.setCharacterSize(20);
    PRS_S_TO_SNDFF.setFillColor(Color::Black);
    PRS_S_TO_SNDFF.setPosition({ 20,80 });

    Text Yang;
    Yang.setFont(font);
    Yang.setString("<- Game_Data::shield: Press \"SPACE\" to activate");
    Yang.setCharacterSize(15);
    Yang.setFillColor(Color::Black);
    Yang.setPosition({ 60,15 });

    Text IN_GAME_TIMER;
    IN_GAME_TIMER.setFont(font);
    IN_GAME_TIMER.setString("NULL");
    IN_GAME_TIMER.setCharacterSize(15);
    IN_GAME_TIMER.setFillColor(Color::Black);
    IN_GAME_TIMER.setPosition({ 0,50 });
    IN_GAME_TIMER.setOutlineColor(Color::White);
    IN_GAME_TIMER.setOutlineThickness(1);


    // AUDIOS
    SoundBuffer pop1_sound_buff;
    pop1_sound_buff.loadFromFile("sounds/pop1.mp3");
    SoundBuffer pop2_sound_buff;
    pop2_sound_buff.loadFromFile("sounds/pop2.mp3");
    SoundBuffer death1_sound_buff;
    death1_sound_buff.loadFromFile("sounds/death1.mp3");
    SoundBuffer death2_sound_buff;
    death2_sound_buff.loadFromFile("sounds/death2.mp3");
    SoundBuffer start1_sound_buff;
    start1_sound_buff.loadFromFile("sounds/start1.mp3");
    SoundBuffer shield_start1_sound_buff;
    shield_start1_sound_buff.loadFromFile("sounds/shield start1.mp3");
    SoundBuffer shield_start2_sound_buff;
    shield_start2_sound_buff.loadFromFile("sounds/shield start2.mp3");
    SoundBuffer shield_up1_sound_buff;
    shield_up1_sound_buff.loadFromFile("sounds/shield up1.mp3");
    SoundBuffer shield_up2_sound_buff;
    shield_up2_sound_buff.loadFromFile("sounds/shield up2.mp3");

    pop1.setBuffer(pop1_sound_buff);
    pop2.setBuffer(pop2_sound_buff);
    start1.setBuffer(start1_sound_buff);
    shield_start1.setBuffer(shield_start1_sound_buff);
    shield_start2.setBuffer(shield_start2_sound_buff);
    shield_up1.setBuffer(shield_up1_sound_buff);
    shield_up2.setBuffer(shield_up2_sound_buff);
    death1.setBuffer(death1_sound_buff);
    death2.setBuffer(death2_sound_buff);
    pop1.setVolume(2 + (General_Settings::sound_volume - 2)); // 2
    pop2.setVolume(pop1.getVolume());
    death1.setVolume(7 + (General_Settings::sound_volume - 7)); // 7
    death2.setVolume(death1.getVolume());
    start1.setVolume(50 + (General_Settings::sound_volume - 50)); // 50
    shield_start1.setVolume(2 + (General_Settings::sound_volume - 2)); // 2
    shield_start2.setVolume(15 + (General_Settings::sound_volume - 15)); // 15
    shield_up2.setVolume(8 + (General_Settings::sound_volume - 8)); // 8

    //cout << "General_Settings::sound_volume: " << General_Settings::sound_volume << endl;

    Collision c;
    Vector2f m_pos;
    Vector2f offset;
    RectangleShape game_over(Vector2f(512, 512));

    vector<Bullet> enemies;
    vector<CircleShape> circles;

    Clock imgui_clock;
    Clock timer_clock;
    Clock spawn_clock;
    Clock key_restart_clock;
    Clock cirlce_app_clock;
    Clock shield_reload_clock;
    Clock invinsible_clock;
    Clock fps_time;
    float fps = 0;
    float timer = 10;

    SoundLoader sound_loader;
    sound_loader.Add_Sound("death", "sounds/death1.mp3");

    SoundBuffer sound_buff;
    sound_buff.loadFromFile("sounds/death1.mp3");

    float amplit = 1;
    float k = 1;
    while (window.isOpen())
    {
        player.setFillColor(LevelSettings::main_rect_col);
        if (Game_Data::clicked)
        {
            timer = timer_clock.getElapsedTime().asSeconds();
        }
        else
            timer_clock.restart();
        if (Game_Data::GameOverFlag)
        {
            if (timer * Additional_Game_Data::hard_multiplier > Additional_Game_Data::last_time)
            {
                Additional_Game_Data::last_time = timer * Additional_Game_Data::hard_multiplier;
                save_time(Additional_Game_Data::last_time);
            }
            timer_clock.restart();
        }
        Event event;
        while (window.pollEvent(event))
        {
            ImGui::SFML::ProcessEvent(event);
            if (event.type == Event::Closed)
                window.close();
        }
        ImGui::SFML::Update(window, imgui_clock.restart());

        if (Keyboard::isKeyPressed(Keyboard::S))
        {
            cout << "Play sound";
            cout << sound_loader.Play_Sound("death") << endl;

        }

        if (Keyboard::isKeyPressed(Keyboard::Escape))
        {
            return 2;
        }
        
        Show_Debug_Menu(window, fps, frame_rate, amplit, k, timer);

        //if (main_screen == true)
        //{
        //    cout << "Main screen" << endl;
        //    int res = main_menu(window);
        //    if (res == 1)
        //        main_screen = false;
        //    continue;
        //}

        if (!Additional_Game_Data::sound_effects)
            PRS_S_TO_SNDFF.setString("press \"E\" to turn ON sound eff");
        if (Additional_Game_Data::sound_effects)
            PRS_S_TO_SNDFF.setString("press \"E\" to turn OFF sound eff");

        float spawn_time = spawn_clock.getElapsedTime().asSeconds();
        float cirlce_app_time = cirlce_app_clock.getElapsedTime().asSeconds();
        float time_since_last_key_pressed = key_restart_clock.getElapsedTime().asSeconds();
        if (Additional_Game_Data::sound_effects)
        {
            shield_up2.setVolume(20);
        }
        else
            shield_up2.setVolume(0);

        if (Keyboard::isKeyPressed(Keyboard::Space) && Game_Data::shield && !Game_Data::GameOverFlag && Game_Data::clicked)
        {

            if (Additional_Game_Data::sound_effects && Section_settings::shield_sound && Section_settings::shield_activation_sound)
                shield_start2.play();
            Game_Data::invinsible = true;
            Game_Data::shield = false;
            invinsible_clock.restart();
            shield_reload_clock.restart();
        }

        if (Game_Data::invinsible || Game_Data::TRUE_invinsible)
        {
            player.setFillColor(Color::Cyan);
            Additional_Game_Data::invinsible_time = Additional_Game_Data::max_invinsible_time - invinsible_clock.getElapsedTime().asSeconds();
        }
        else
        {
            shield_up2.stop();
            player.setFillColor(LevelSettings::main_rect_col);
        }

        if (Additional_Game_Data::invinsible_time < 0 && Game_Data::invinsible)
        {
            Game_Data::invinsible = false;
            shield_reload_clock.restart();
        }
        if (Game_Data::shield == false && Game_Data::invinsible == false)
        {
            Additional_Game_Data::shield_reload_time = shield_reload_clock.getElapsedTime().asSeconds();
            if (Additional_Game_Data::shield_reload_time > Additional_Game_Data::max_shield_reload_time)
                Game_Data::shield = true;
        }

        Invinsible_progress_bar.setSize(Vector2f(50 * (Additional_Game_Data::invinsible_time / Additional_Game_Data::max_invinsible_time), 50));
        Shield_progress_bar.setSize(Vector2f(50 * (Additional_Game_Data::shield_reload_time / Additional_Game_Data::max_shield_reload_time), 50));

        if (Game_Data::shield)
            Shield_progress_bar.setFillColor(Color::Yellow);
        else
        {
            if (Section_settings::shield_sound && Section_settings::shield_deactivation_sound)
                shield_start2.play();
            Shield_progress_bar.setFillColor(Color::Green);
        }

        srand(Additional_Game_Data::seed);

        if (cirlce_app_time >= 1 && !Game_Data::GameOverFlag && Game_Data::clicked)
        {
            CircleShape circle;
            if (Additional_Game_Data::hard_mode)
            {
                circle.setRadius(100 * (0.5 * (rand() % 3 + 1)) + timer * 2);
                circle.setPosition(512 * (rand() % 2), -130 - timer * 2);
            }
            else
            {
                circle.setRadius(100 * (0.5 * (rand() % 3 + 1)));
                circle.setPosition(512 * (rand() % 2), -130);
            }
            circle.setFillColor(LevelSettings::enemies_col);

            circle.setOrigin(circle.getRadius(), circle.getRadius());

            if (Additional_Game_Data::sound_effects && Section_settings::pop_sound)
            {
                Additional_Game_Data::seed = Additional_Game_Data::seed * 1103515245 + 12345;
                if (rand() % 2 == 0)
                    pop2.play();
            }

            circles.push_back(circle);
            cirlce_app_clock.restart();
        }
        float et = 0;
        if (Additional_Game_Data::hard_mode) et = (0.05 + (timer / 1000));
        else et = 0.05;
        if (spawn_time >= et && !Game_Data::GameOverFlag && Game_Data::clicked)
        {
            Additional_Game_Data::seed = Additional_Game_Data::seed * 1103515245 + 12345;
            int r = rand() % (462 + 1);
            Bullet enemy;
            enemy.getRectagleShape().setSize(Vector2f(20, 20));
            enemy.getRectagleShape().setPosition({ float(r),0 });
            srand(Additional_Game_Data::seed);
            r = rand() % (462 + 1);
            enemy.getRectagleShape().setPosition(r, -60);
            enemy.getRectagleShape().setFillColor(LevelSettings::enemies_col);
            if (Additional_Game_Data::sound_effects && Section_settings::pop_sound)
            {
                if (rand() % 4 == 0)
                    pop1.play();
                else if (rand() % 4 == 1)
                    pop2.play();
            }

            enemies.push_back(enemy);
            spawn_clock.restart();
            //cout << enemies.size() << endl;

            //cout << enemies.size() << endl;
        }

        m_pos = { float(Mouse::getPosition(window).x - player.getSize().x / 2),float(Mouse::getPosition(window).y - player.getSize().y / 2) };
        //offset.x = a.getPosition().x + 50 - m_pos.x;
        //offset.y = a.getPosition().y + 50 - m_pos.y;


        offset.x = (m_pos.x - player.getPosition().x) / 10;
        offset.y = (m_pos.y - player.getPosition().y) / 10;
        if (Game_Data::clicked)
        {
            player.move(offset.x, offset.y);

            // point logic
            points[0].setPosition(player.getPosition().x, player.getPosition().y); // ---------------------------------> top left
            points[1].setPosition(player.getPosition().x, player.getPosition().y + player.getSize().y); // -----------------> top right
            points[2].setPosition(player.getPosition().x + player.getSize().x, player.getPosition().y + player.getSize().y); // -> bot right
            points[3].setPosition(player.getPosition().x + player.getSize().x, player.getPosition().y); // -----------------> bot left
        }
        for (int i = 0; i < enemies.size(); i++)
        {
            if (enemies[i].getRectagleShape().getPosition().y > 600)
                enemies.erase(enemies.begin() + i);

            if ((c.box_collision(player, enemies[i])) && Game_Data::invinsible == false && Game_Data::TRUE_invinsible == false)
            {
                dead();
            }
            //if(timer > 10) 
            //    enemies[i].move({ 0,float(5.5 - (timer - 10)) });
            //else
            float x = 0;
            float y = 5.5;
            if (Additional_Game_Data::hard_mode & timer < 5)
                enemies[i].getRectagleShape().move({ x,float(y + (timer / 10)) });
            else if (Additional_Game_Data::hard_mode && timer > 5)
            {
                x = cos((timer) / k) * amplit;
                enemies[i].getRectagleShape().move({ x,float(y + (timer / 10)) });
            }
            else
                enemies[i].getRectagleShape().move({ x,y });


        }
        for (int i = 0; i < circles.size(); i++)
        {
            if (circles[i].getPosition().y > (512 + circles[i].getRadius()))
                circles.erase(circles.begin() + i);

            if (c.point_cirlce_collision(points, circles[i].getRadius(), circles[i].getPosition()) && Game_Data::invinsible == false && Game_Data::TRUE_invinsible == false)
            {
                dead();
            }
            //if (timer > 10)
            //    enemies[i].move({ 0,float(5 - (timer - 10)) });
            //else
            if (Additional_Game_Data::hard_mode)
                circles[i].move({ 0,5 + (timer / 10) });
            else
                circles[i].move({ 0,5 });
        }

        if (player.getPosition().x + player.getSize().x > 550 || player.getPosition().x < -50 || player.getPosition().y < -50 || player.getPosition().y + player.getSize().y > 550)
        {
            dead();
        }

        if (player.getPosition().x + player.getSize().x > 512)
            player.setPosition({ 512 - player.getSize().x, player.getPosition().y });

        if (player.getPosition().x < 0)
            player.setPosition({ 0, player.getPosition().y });

        if (player.getPosition().y + player.getSize().y > 512)
            player.setPosition({ player.getPosition().x, 512 - player.getSize().y });

        if (player.getPosition().y < 0)
            player.setPosition({ player.getPosition().x, 0 });

        if (Keyboard::isKeyPressed(Keyboard::E) && time_since_last_key_pressed > 0.2)
        {
            Additional_Game_Data::sound_effects = !Additional_Game_Data::sound_effects;
            key_restart_clock.restart();
        }

        if (Keyboard::isKeyPressed(Keyboard::R) && time_since_last_key_pressed > 0.1 && Game_Data::GameOverFlag)
        {
            if (Additional_Game_Data::sound_effects && Section_settings::restart_sound)
                start1.play();
            Game_Data::GameOverFlag = false;
        }

        if (Game_Data::GameOverFlag == false && Mouse::isButtonPressed(Mouse::Left))
        {
            Game_Data::clicked = true;
        }


        Vertex line[] =
        {
            Vertex(Vector2f(player.getPosition().x + player.getSize().x / 2, player.getPosition().y + player.getSize().y / 2),LevelSettings::main_rect_col),
            Vertex(Vector2f(m_pos.x + player.getSize().x / 2, m_pos.y + player.getSize().y / 2),LevelSettings::bg_col)
        };

        Vertex shield_border_line[] =
        {
            Vertex(Vector2f(50,0),Color::Black),
            Vertex(Vector2f(50,50),Color::Black)
        };

        window.clear(LevelSettings::bg_col);
        window.draw(player);
        if (General_Settings::shadow_enable)
        {
            player.setPosition(player.getPosition() + Vector2f{ 0,5 });
            player.setFillColor({ player.getFillColor().r,player.getFillColor().g,player.getFillColor().b,150 });
            window.draw(player);
            player.setPosition(player.getPosition() - Vector2f{ 0,5 });
        }
        window.draw(line, 2, Lines);
        window.draw(shield_border_line, 2, Lines);

        if (!Game_Data::GameOverFlag)
        {
            for (auto r : enemies)
            {
                window.draw(r.getRectagleShape());
            }
            for (auto c : circles)
            {
                window.draw(c);
            }
        }

        window.draw(Invinsible_progress_bar);
        if (!Game_Data::invinsible)
            window.draw(Shield_progress_bar);

        if (!Game_Data::clicked)
        {
            window.draw(Yang);
            window.draw(PRS_S_TO_SNDFF);
            window.draw(PRS_LKM_TO_CNT);
        }

        if (Game_Data::GameOverFlag)
        {


            player.setPosition(300, 300);
            Game_Data::clicked = false;
            enemies.clear();
            circles.clear();
            window.draw(game_over);
            window.draw(text_GameOver);
            window.draw(PRS_R_TO_CNT);
        }

        if (DebugSettings::show_in_game_timer)
        {
            if (DebugSettings::show_more_timer_infomation)
            {
                string timer_str = to_string(timer);
                timer_str.append("\n" + to_string(LevelSettings::end_level_time));
                timer_str.append("\n" + to_string(LevelSettings::end_level_time - timer));
                IN_GAME_TIMER.setString(timer_str);
            }
            else
                IN_GAME_TIMER.setString(to_string(timer));
            window.draw(IN_GAME_TIMER);
        }
        if (DebugSettings::show_corner_dots)
            for (auto p : points)
                p.Draw(window);
        if (DebugSettings::show_circle_lines)
            for (int i = 0; i < circles.size(); i++)
            {
                Vertex line21[2] = { Vertex(Vector2f(points[0].getPosition().x, points[0].getPosition().y), Color::Magenta),
                Vertex(Vector2f(circles[i].getPosition()), Color::Magenta) };
                Vertex line22[2] = { Vertex(Vector2f(points[1].getPosition().x, points[1].getPosition().y), Color::Magenta),
                Vertex(Vector2f(circles[i].getPosition()), Color::Magenta) };
                Vertex line23[2] = { Vertex(Vector2f(points[2].getPosition().x, points[2].getPosition().y), Color::Magenta),
                Vertex(Vector2f(circles[i].getPosition()), Color::Magenta) };
                Vertex line24[2] = { Vertex(Vector2f(points[3].getPosition().x, points[3].getPosition().y), Color::Magenta),
                Vertex(Vector2f(circles[i].getPosition()), Color::Magenta) };
                window.draw(line21, 2, Lines);
                window.draw(line22, 2, Lines);
                window.draw(line23, 2, Lines);
                window.draw(line24, 2, Lines);
            }
        ImGui::SFML::Render(window);
        window.display();
        fps = 1 / fps_time.restart().asSeconds();
    }
    ImGui::SFML::Shutdown();
    return 0;
}