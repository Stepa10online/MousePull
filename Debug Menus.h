#pragma once


void Show_Debug_Menu(sf::RenderWindow& window, const float& fps, int& frame_rate, float& amplit, float& k, const float& timer)
{
    if (DebugSettings::debug_menu_enabled)
    {
        ImGuiStyle& style = ImGui::GetStyle();
        style.WindowRounding = 0;
        style.FramePadding = ImVec2{ 4,2 };
        //style.Colors[ImGuiCol_FrameBg] = ImVec4{ 0.9,0.9,0.9,1 };
        //style.Colors[ImGuiCol_FrameBgActive] = ImVec4{ 0.9,0.9,0.9,1 };
        //style.Colors[ImGuiCol_FrameBgHovered] = ImVec4{ 0.9,0.9,0.9,1 };
        //style.Colors[ImGuiCol_SliderGrab] = ImVec4{ 0.5,0.5,0.5,0.5 };
        //style.Colors[ImGuiCol_SliderGrabActive] = ImVec4{ 0.5,0.5,0.5,0.5 };
        //style.Colors[ImGuiCol_Border] = ImVec4{ 0.7,0.7,0.7,0.7 };
        //style.Colors[ImGuiCol_WindowBg] = ImVec4{ 0.8,0.8,0.8,0.8 };
        //style.Colors[ImGuiCol_TitleBg] = ImVec4{ 0.5,0.5,0.5,0.5 };
        //style.Colors[ImGuiCol_TitleBgActive] = ImVec4{ 0.5,0.5,0.5,0.5 };
        ImGui::Begin("Debug Menu");
        {
            if (ImGui::SliderInt("frame rate:", &frame_rate, 30, 120))
            {
                window.setFramerateLimit(frame_rate);
            }
            ImGui::Text("FPS:%f", fps);
            ImGui::SliderFloat("max_inv_time:", &Additional_Game_Data::max_invinsible_time, 0, 10);
            ImGui::Text("inv_time:%.3f", &Additional_Game_Data::invinsible_time);
            float f[2] = { amplit, k };
            ImGui::SliderFloat2("bullets movement", f, 0.1, 5);
            amplit = f[0];
            k = f[1];
            ImGui::Text("time:%.3f", timer);
            ImGui::Checkbox("Game_Data::invinsible", &Game_Data::TRUE_invinsible);
            ImGui::Separator();
            ImGui::BeginChild("##1");
            ImGui::Checkbox("Show Circle lines", &DebugSettings::show_circle_lines);
            ImGui::Checkbox("Show corner dots", &DebugSettings::show_corner_dots);
            ImGui::Checkbox("Show in game timer", &DebugSettings::show_in_game_timer);
            ImGui::Checkbox("Show more timer info", &DebugSettings::show_more_timer_infomation);
            ImGui::EndChild();
        }
        ImGui::End();
    }
}