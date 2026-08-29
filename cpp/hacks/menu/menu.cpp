#include "../../../inc.hpp"
#include "../../../.hpp/hacks/menu/menu.h"
#include "../../../.hpp/dependencies/trixie_image.hpp"
#include "../../../.hpp/dependencies/imgui/imgui.h"
#include "../../../.hpp/dependencies/imgui/imgui_settings.h"


const char* keys[] = {
    ("[-]") ,
    ("[M1]") ,
    ("[M2]") ,
    ("[CN]") ,
    ("[M3]") ,
    ("[M4]") ,
    ("[M5]") ,
    ("[-]") ,
    ("[BACK]") ,
    ("[TAB]") ,
    ("[-]") ,
    ("[-]") ,
    ("[BACK]") ,
    ("[ENT]") ,
    ("[-]") ,
    ("[-]") ,
    ("[SHIFT]") ,
    ("[CTRL]") ,
    ("[ALT]") ,
    ("[PAUSE]") ,
    ("[CAPS]") ,
    ("[KAN]") ,
    ("[-]") ,
    ("[JUN]") ,
    ("[FIN]") ,
    ("[KAN]") ,
    ("[-]") ,
    ("[ESC]") ,
    ("[CON]") ,
    ("[NCO]") ,
    ("[ACC]") ,
    ("[MAD]") ,
    ("[SPA]") ,
    ("[PGU]") ,
    ("[PGD]") ,
    ("[END]") ,
    ("[HOME]") ,
    ("[LEFT]") ,
    ("[UP]") ,
    ("[RIGH]") ,
    ("[DOWN]") ,
    ("[SEL]") ,
    ("[PRINT]") ,
    ("[EXE]") ,
    ("[PRINT]") ,
    ("[INS]") ,
    ("[DEL]") ,
    ("[HEL]") ,
    ("[0]") ,
    ("[1]") ,
    ("[2]") ,
    ("[3]") ,
    ("[4]") ,
    ("[5]") ,
    ("[6]") ,
    ("[7]") ,
    ("[8]") ,
    ("[9]") ,
    ("[-]") ,
    ("[-]") ,
    ("[-]") ,
    ("[-]") ,
    ("[-]") ,
    ("[-]") ,
    ("[-]") ,
    ("[A]") ,
    ("[B]") ,
    ("[C]") ,
    ("[D]") ,
    ("[E]") ,
    ("[F]") ,
    ("[G]") ,
    ("[H]") ,
    ("[I]") ,
    ("[J]") ,
    ("[K]") ,
    ("[L]") ,
    ("[M]") ,
    ("[N]") ,
    ("[O]") ,
    ("[P]") ,
    ("[Q]") ,
    ("[R]") ,
    ("[S]") ,
    ("[T]") ,
    ("[U]") ,
    ("[V]") ,
    ("[W]") ,
    ("[X]") ,
    ("[Y]") ,
    ("[Z]") ,
    ("[WIN]") ,
    ("[WIN]") ,
    ("[APP]") ,
    ("[-]") ,
    ("[SLE]") ,
    ("[NUM0]") ,
    ("[NUM1]") ,
    ("[NUM2]") ,
    ("[NUM3]") ,
    ("[NUM4]") ,
    ("[NUM5]") ,
    ("[NUM6]") ,
    ("[NUM7]") ,
    ("[NUM8]") ,
    ("[NUM9]") ,
    ("[*]") ,
    ("[+]") ,
    ("[|]") ,
    ("[-]") ,
    ("[.]") ,
    ("[/]") ,
    ("[F1]") ,
    ("[F2]") ,
    ("[F3]") ,
    ("[F4]") ,
    ("[F5]") ,
    ("[F6]") ,
    ("[F7]") ,
    ("[F8]") ,
    ("[F9]") ,
    ("[F10]") ,
    ("[F11]") ,
    ("[F12]") ,
    ("[F13]") ,
    ("[F14]") ,
    ("[F15]") ,
    ("[F16]") ,
    ("[F17]") ,
    ("[F18]") ,
    ("[F19]") ,
    ("[F20]") ,
    ("[F21]") ,
    ("[F22]") ,
    ("[F23]") ,
    ("[F24]") ,
    ("[-]") ,
    ("[-]") ,
    ("[-]") ,
    ("[-]") ,
    ("[-]") ,
    ("[-]") ,
    ("[-]") ,
    ("[-]") ,
    ("[NUMLOCK]") ,
    ("[SCR]") ,
    ("[=]") ,
    ("[MAS]") ,
    ("[TOY]") ,
    ("[OYA]") ,
    ("[OYA]") ,
    ("[-]") ,
    ("[-]") ,
    ("[-]") ,
    ("[-]") ,
    ("[-]") ,
    ("[-]") ,
    ("[-]") ,
    ("[-]") ,
    ("[-]") ,
    ("[SHIFT]") ,
    ("[SHIFT]") ,
    ("[CTRL]") ,
    ("[CTRL]") ,
    ("[ALT]") ,
    ("[ALT]")
};

namespace {
    inline LPDIRECT3DTEXTURE9 g_menu_photo_texture{};

    bool load_menu_photo_texture()
    {
        if (g_menu_photo_texture)
            return true;

        if (!valve::m_direct_device)
            return false;

        LPDIRECT3DTEXTURE9 texture{};
        auto result = valve::m_direct_device->CreateTexture(
            assets::k_trixie_texture_width,
            assets::k_trixie_texture_height,
            1,
            D3DUSAGE_DYNAMIC,
            D3DFMT_A8R8G8B8,
            D3DPOOL_DEFAULT,
            &texture,
            nullptr
        );

        if (FAILED(result) || !texture)
            return false;

        D3DLOCKED_RECT locked_rect{};
        result = texture->LockRect(0, &locked_rect, nullptr, D3DLOCK_DISCARD);
        if (FAILED(result)) {
            texture->Release();
            return false;
        }

        const auto dst_base = static_cast<std::uint8_t*>(locked_rect.pBits);
        const auto copy_bytes = assets::k_trixie_texture_width * 4u;

        for (UINT y{}; y < assets::k_trixie_texture_height; ++y) {
            const auto src = assets::k_trixie_bgra + y * copy_bytes;
            const auto dst = dst_base + y * locked_rect.Pitch;
            std::memcpy(dst, src, copy_bytes);
        }

        texture->UnlockRect(0);

        g_menu_photo_texture = texture;
        return true;
    }

    void draw_menu_photo(const ImVec2& menu_pos, const ImVec2& menu_size)
    {
        if (!hacks::g_visuals->cfg().m_effects.m_menu_photo || !load_menu_photo_texture())
            return;

        const auto image_width = static_cast<float>(assets::k_trixie_draw_width);
        const auto image_height = static_cast<float>(assets::k_trixie_draw_height);
        const auto uv_max = ImVec2(
            static_cast<float>(assets::k_trixie_draw_width) / static_cast<float>(assets::k_trixie_texture_width),
            static_cast<float>(assets::k_trixie_draw_height) / static_cast<float>(assets::k_trixie_texture_height)
        );
        const auto image_pos = ImVec2(
            menu_pos.x + (menu_size.x - image_width) * 0.5f,
            menu_pos.y - image_height + 10.f
        );

        ImGui::GetForegroundDrawList()->AddImage(
            reinterpret_cast<ImTextureID>(g_menu_photo_texture),
            image_pos,
            image_pos + ImVec2(image_width, image_height),
            ImVec2(0.f, 0.f),
            uv_max
        );
    }
}

void zoiak_is_gay::release_menu_photo()
{
    if (g_menu_photo_texture) {
        g_menu_photo_texture->Release();
        g_menu_photo_texture = nullptr;
    }
}


void zoiak_is_gay::DrawMenu() 
{


	if (!g_imgui_opened)
		return;

	
	//Snowflake::CreateSnowFlakes(snow, snow_limit, 5.f, 20.f, 0, 0, GetSystemMetrics(SM_CXSCREEN), GetSystemMetrics(SM_CYSCREEN), Snowflake::vec3(0.f, 0.005f), IM_COL32(100, 100, 100, 50));


	ImGui::SetNextWindowPos(
		ImGui::GetIO().DisplaySize / 2.f
		- ImGui::GetStyle().WindowMinSize / 2.f,
		ImGuiCond_Once
	);


    ImGuiContext& g = *GImGui;
    const ImGuiStyle& style = g.Style;

    DWORD picker_flags = ImGuiColorEditFlags_NoSidePreview | ImGuiColorEditFlags_AlphaBar | ImGuiColorEditFlags_NoInputs | ImGuiColorEditFlags_AlphaPreview;
    static float color[4] = { 137 / 255.f, 207 / 255.f, 240 / 255.f, 255 / 255.f };

    c::accent_color = { color[0], color[1], color[2], 1.f };
    c::accent_color_low = { color[0], color[1], color[2], 0.1f };
    c::accent_color_transparency = { color[0], color[1], color[2], 0.0f };

    // for the snow shit
    //GetWindowRect(hwnd, &rc);
    //GetCursorPos(&mouse);

    ImGui::GetStyle().WindowPadding = ImVec2(0, 0);
    ImGui::GetStyle().WindowBorderSize = 0.f;
    ImGui::GetStyle().ScrollbarSize = 4.f;

    ImGui::GetStyle().ItemSpacing = ImVec2(5, 5);

    //ImGui::GetBackgroundDrawList()->AddImage(image::bg, ImVec2(0, 0), ImVec2(1920, 1080), ImVec2(0, 0), ImVec2(1, 1), ImColor(140, 140, 140, 255));
    ImGui::SetNextWindowSizeConstraints(ImVec2(c::bg::size), ImGui::GetIO().DisplaySize);

    //if (particle)
   //     Snowflake::Update(snow, Snowflake::vec3(mouse.x, mouse.y), Snowflake::vec3(rc.left, rc.top));

    //upd log
    // + uninject button [hold END]
    // + Watermark

    ImGui::Begin("menu start", nullptr, ImGuiWindowFlags_NoBackground | ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoBringToFrontOnFocus);
    {
        const ImVec2&
            pos = ImGui::GetWindowPos(),
            spacing = style.ItemSpacing,
            region = ImGui::GetContentRegionMax();

        ImGui::GetBackgroundDrawList()->AddRectFilled(pos, { pos + region }, ImGui::GetColorU32(c::bg::background), c::bg::rounding);
        ImGui::GetBackgroundDrawList()->AddRectFilled(pos, pos + ImVec2(region.x, 40), ImGui::GetColorU32(c::bg::background_border), c::bg::rounding, ImDrawCornerFlags_Top);
        ImGui::GetBackgroundDrawList()->AddLine(pos + ImVec2(0, 40), pos + ImVec2(region.x, 40), ImGui::GetColorU32(c::child::background_outline), 1.f);
        ImGui::GetBackgroundDrawList()->AddRectFilled(pos + ImVec2(0, region.y - 30), pos + ImVec2(region), ImGui::GetColorU32(c::bg::background_border), c::bg::rounding, ImDrawCornerFlags_Bot);
        ImGui::GetBackgroundDrawList()->AddLine(pos + ImVec2(0, region.y - 30), pos + ImVec2(region.x, region.y - 30), ImGui::GetColorU32(c::child::background_outline), 1.f);
        draw_menu_photo(pos, region);

        ImGui::GetWindowDrawList()->AddText(pos + ImVec2(15, (40 - ImGui::CalcTextSize(cheat_name).y) / 2), ImGui::GetColorU32(c::accent_color), cheat_name);

        ImGui::PushFont(F::poppins_semibold);
        ImGui::GetWindowDrawList()->AddText(pos + ImVec2(10, region.y - (30 + ImGui::CalcTextSize(game_status).y) / 2), ImGui::GetColorU32(c::accent_color), game_status);
        ImGui::GetWindowDrawList()->AddText(pos + ImVec2(region.x - ImGui::CalcTextSize(developer).x - 10, region.y - (30 + ImGui::CalcTextSize(developer).y) / 2), ImGui::GetColorU32(c::text::text), developer);
        ImGui::GetBackgroundDrawList()->AddRect(pos, { pos + region }, ImGui::GetColorU32(c::bg::background_outline), c::bg::rounding);
        ImGui::PopFont();

        const char* tab_array[5] = { "Aimbot", "Visuals", "Misc", "Skins" ,"Settings"};
        ImGui::SetCursorPos(ImVec2(region.x - 285, 0));

        static bool interactive = false;
        static float tab_right = 0, tab_left = 0;
        static float tab_alpha = 0.f; /* */ static float tab_add; /* */ static int active_tab = 0;
        static int page = 0;

        ImGui::BeginGroup();
        {
            for (int i = 0; i < sizeof(tab_array) / sizeof(tab_array[0]); i++) {
                if (ImGui::Tab(page == i, tab_array[i], ImVec2(ImGui::CalcTextSize(tab_array[i]).x, 40)) && !interactive) page = i;
                ImGui::SameLine(0, 15);
            }
        }
        ImGui::EndGroup();

        tab_alpha = ImClamp(tab_alpha + (20.f * ImGui::GetIO().DeltaTime * (page == active_tab ? 1.f : -1.f)), 0.f, 1.f);
        if (tab_alpha == 0.f && tab_add == 0.f) active_tab = page;

        tab_right = ImLerp(tab_right, page == active_tab ? 0.f : region.x, ImGui::GetIO().DeltaTime * 13.f);
        tab_left = ImLerp(tab_left, interactive ? region.x : 0.f, ImGui::GetIO().DeltaTime * 13.f);

        if (tab_alpha == 0.f) interactive = true;
        if (interactive && tab_left >= (region.x - 1.5f)) interactive = false;

        ImGui::SetCursorPos(!interactive ? ImVec2((spacing.x + tab_right), 40 + spacing.y) : ImVec2(-region.x + (spacing.x + tab_left), 40 + spacing.y));
        ImGui::PushStyleVar(ImGuiStyleVar_Alpha, tab_alpha * style.Alpha);


        if (active_tab == 0) {

            ImGui::BeginGroup();
            {
                ImGui::BeginChild( xorstr_("General"), ImVec2((region.x / 2) - spacing.x - (spacing.x / 2), (region.y - 70 - (spacing.y * 4)) / 3));
                {
                    auto& cfg = hacks::g_aim_bot->cfg();

                    ImGui::Checkbox(xorstr_("Enabled"), &cfg.m_enabled);
                    ImGui::Checkbox(xorstr_("Resolver"), &cfg.m_fatalsolver);
                    ImGui::Checkbox(xorstr_("Auto scope"), &cfg.m_auto_scope);
                    ImGui::Checkbox(xorstr_("Scale damage on HP"), &cfg.m_scale_dmg_on_hp);


                    const char* auto_stop_type_list[]{
                            ("none"),
                            ("speed"),
                            ("accuracy")
                    };
                    ImGui::Combo(xorstr_("Auto stop type"), &cfg.m_auto_stop_type, auto_stop_type_list, IM_ARRAYSIZE(auto_stop_type_list));

                    if (cfg.m_auto_stop_type)
                        ImGui::Checkbox(xorstr_("Predective Auto stop"), &cfg.m_predictive_auto_stop);
                }
                ImGui::EndChild();

                ImGui::BeginChild( xorstr_( "Settings" ), ImVec2((region.x / 2) - spacing.x - (spacing.x / 2), (region.y - 70 - (spacing.y * 4)) / 3));
                {
                    auto& cfg = hacks::g_aim_bot->cfg();
                    ImGui::SliderInt(xorstr_("Hitchance"), &cfg.m_hit_chance, 0, 100);
                    ImGui::SliderInt(xorstr_("Min Damage"), &cfg.m_min_dmg, 0, 100);
                    ImGui::SliderInt(xorstr_("Min Damage Override"), &cfg.m_min_dmg_override, 0, 100);
                    ImGui::Keybind(xorstr_("Override Key"), &cfg.m_min_dmg_override_key, nullptr, true);
                    ImGui::Keybind(xorstr_("Force Body"), &cfg.m_force_baim_key, nullptr, true);
                }
                ImGui::EndChild();

                ImGui::BeginChild( xorstr_( "Exploits" ), ImVec2((region.x * 0.5f ) - spacing.x - (spacing.x * 0.5f ), (region.y - 70 - (spacing.y * 4)) / 3));
                {
                    auto& cfg = hacks::g_exploits->cfg();
                    
                    ImGui::Checkbox(xorstr_("Enabled"), &cfg.m_enabled);
                    ImGui::Keybind(xorstr_("Dt key"), &cfg.m_dt_key, nullptr, true);
                    ImGui::Keybind(xorstr_("Hide shots key"), &cfg.m_hide_shots_key, nullptr, true );

                }
                ImGui::EndChild();
            }
            ImGui::EndGroup();

            ImGui::SameLine();

            ImGui::BeginGroup();
            {
                ImGui::BeginChild("Target", ImVec2((region.x / 2) - spacing.x - (spacing.x / 2), (region.y - 70 - (spacing.y * 3)) / 2));
                {
                    auto& cfg = hacks::g_aim_bot->cfg();

                    if (ImGui::BeginCombo(xorstr_("Hitboxes"), "Hitboxes", 6)) {
                        const char* hitgroups_list[]{
                            ("Head"),
                            ("Body"),
                            ("Stomach"),
                            ("Arms"),
                            ("Legs"),
                            ("Feet")
                        };

                        static bool hitgroups_vars[IM_ARRAYSIZE(hitgroups_list)]{};

                        for (std::size_t i{}; i < IM_ARRAYSIZE(hitgroups_list); ++i) {
                            hitgroups_vars[i] = cfg.m_hitgroups & (1 << i);

                            ImGui::Selectable(
                                hitgroups_list[i], &hitgroups_vars[i],
                                ImGuiSelectableFlags_::ImGuiSelectableFlags_DontClosePopups
                            );

                            if (hitgroups_vars[i])
                                cfg.m_hitgroups |= (1 << i);
                            else
                                cfg.m_hitgroups &= ~(1 << i);
                        }

                        ImGui::EndCombo();
                    }

                    if (ImGui::BeginCombo(xorstr_("Multipoints"), "Multipoints", 6)) {
                        const char* multi_points_list[]{
                            ("Head"),
                            ("Body"),
                            ("Stomach"),
                            ("Arms"),
                            ("Legs"),
                            ("Feet")
                        };

                        static bool multi_points_vars[IM_ARRAYSIZE(multi_points_list)]{};

                        for (std::size_t i{}; i < IM_ARRAYSIZE(multi_points_list); ++i) {
                            multi_points_vars[i] = cfg.m_multi_points & (1 << i);

                            ImGui::Selectable(
                                multi_points_list[i], &multi_points_vars[i],
                                ImGuiSelectableFlags_::ImGuiSelectableFlags_DontClosePopups
                            );

                            if (multi_points_vars[i])
                                cfg.m_multi_points |= (1 << i);
                            else
                                cfg.m_multi_points &= ~(1 << i);
                        }

                        ImGui::EndCombo();
                    }



                    ImGui::Checkbox(xorstr_("Static Scale "), &cfg.m_static_point_scale);

                    if (cfg.m_static_point_scale) {
                        ImGui::SliderInt(xorstr_("Head Scale"), &cfg.m_head_scale, 0, 100);
                        ImGui::SliderInt(xorstr_("Body Scale"), &cfg.m_body_scale, 0, 100);
                    }
                  
                }
                ImGui::EndChild();

                ImGui::BeginChild("Anti Aim", ImVec2((region.x / 2) - spacing.x - (spacing.x / 2), (region.y - 70 - (spacing.y * 3)) / 2));
                {
                    auto& cfg = hacks::g_anti_aim->cfg();
                    ImGui::Checkbox(xorstr_("Enabled"), &cfg.m_enabled);

                    const char* pitch_list[]{
                        ("none"),
                        ("down"),
                        ("up"),
                        ("zero"),
                        ("astro"),
                        ("random"),


                    };

                    ImGui::Combo(xorstr_("Pitch"), &cfg.m_pitch, pitch_list, IM_ARRAYSIZE(pitch_list));

                    const char* yaw_list[]{
                        ("none"),
                        ("backwards"),
                        ("back spin"),
                        ("slow spin"),
                        ("fast spin"),
                        ("random"),
                        ("astro"),
                        ("static")


                    };

                    ImGui::Combo(xorstr_("Yaw"), &cfg.m_yaw_type, yaw_list, IM_ARRAYSIZE(yaw_list));

                    ImGui::Checkbox(xorstr_("Jitter Side"), &cfg.m_jitter_side);
                    ImGui::Checkbox(xorstr_("At Target"), &cfg.m_at_target);

                    if (cfg.m_at_target) {
                        const char* at_target_list[]{
                            ("closest"),
                            ("average"),
                            ("fov")
                        };

                        ImGui::Combo(xorstr_("Type"), &cfg.m_at_target_type, at_target_list, IM_ARRAYSIZE(at_target_list));
                    }

                    ImGui::SliderFloat(xorstr_("Yaw Offset"), &cfg.m_yaw_offset, -180.f, 180.f);
                    ImGui::SliderFloat(xorstr_("Yaw Offset 2"), &cfg.m_yaw_offset_inverted, -180.f, 180.f);
                    ImGui::SliderFloat(xorstr_("Jitter Amount"), &cfg.m_jitter_amount, 0.f, 180.f);

                    ImGui::Keybind(xorstr_("Left"), &cfg.m_manual_left_key, nullptr, true);
                    ImGui::Keybind(xorstr_("Right"), &cfg.m_manual_right_key, nullptr, true);

                    ImGui::Checkbox(xorstr_("Desync"), &cfg.m_desync);

                    if (cfg.m_desync) {
                        ImGui::Keybind(xorstr_("Side Invert"), &cfg.m_side_invert_key, nullptr, true);

                        ImGui::SliderFloat(xorstr_("Desync Range"), &cfg.m_desync_limit, 0.f, 60.f);

                        const char* on_shot_side_list[]{
                            ("none"),
                            ("left"),
                            ("right"),
                            ("opposite"),
                            ("switch")
                        };

                        ImGui::Combo(xorstr_("on shot side##anti_aim"), &cfg.m_on_shot_side, on_shot_side_list, IM_ARRAYSIZE(on_shot_side_list));
                    }

                    const char* auto_dir_list[]{
                        ("none"),
                        ("traditional"),
                        ("peek desync"),
                        ("peek real")
                    };

                    ImGui::Combo(xorstr_("Auto Direction"), &cfg.m_auto_dir_type, auto_dir_list, IM_ARRAYSIZE(auto_dir_list));

                    ImGui::Checkbox(xorstr_("Fake lag"), &cfg.m_fake_lag.m_enabled);

                    if (cfg.m_fake_lag.m_enabled) {
                        ImGui::Checkbox(xorstr_("Adaptive AA"), &cfg.m_fake_lag.m_adaptive);
  
                        if (ImGui::BeginCombo(xorstr_("Conditions"), "Conditions", 3)) {
                            const char* fake_lag_cond_list[]{
                                ("always"),
                                ("on move"),
                                ("in air")
                            };

                            static bool fake_lag_cond_vars[IM_ARRAYSIZE(fake_lag_cond_list)]{};

                            for (std::size_t i{}; i < IM_ARRAYSIZE(fake_lag_cond_list); ++i) {
                                fake_lag_cond_vars[i] = cfg.m_fake_lag.m_conditions & (1 << i);

                                ImGui::Selectable(
                                    fake_lag_cond_list[i], &fake_lag_cond_vars[i],
                                    ImGuiSelectableFlags_::ImGuiSelectableFlags_DontClosePopups
                                );

                                if (fake_lag_cond_vars[i])
                                    cfg.m_fake_lag.m_conditions |= (1 << i);
                                else
                                    cfg.m_fake_lag.m_conditions &= ~(1 << i);
                            }

                            ImGui::EndCombo();
                        }

                        ImGui::SliderInt(xorstr_("Limit"), &cfg.m_fake_lag.m_limit, 0, 14);
                    }


                }
                ImGui::EndChild();

               
            }
            ImGui::EndGroup();

            ImGui::SameLine();

            ImGui::BeginGroup();
            {
                ImGui::BeginChild("Settings", ImVec2((region.x / 2) - spacing.x - (spacing.x / 2), (region.y - 70 - (spacing.y * 3)) / 2));
                {
                    auto& cfg = hacks::g_aim_bot->cfg();

                    ImGui::SliderInt(xorstr_("Hit Chance"), &cfg.m_hit_chance, 0, 100);
                    ImGui::SliderInt(xorstr_("Minimum Damage"), &cfg.m_min_dmg, 0, 100);
                    ImGui::SliderInt(xorstr_("Override"), &cfg.m_min_dmg_override, 0, 100);
                    ImGui::Keybind(xorstr_("Override key"), &cfg.m_min_dmg_override_key, nullptr, true );
                   
                }
                ImGui::EndChild();
            }
            ImGui::EndGroup();
        }
        else if (active_tab == 1) {

            ImGui::BeginGroup();
            {
                ImGui::BeginChild("Player", ImVec2((region.x / 2) - spacing.x - (spacing.x / 2), region.y - 70 - (spacing.y * 2)));
                {
                    auto& cfg = hacks::g_visuals->cfg().m_player;
                    std::string s;
                    static float color0[4] = { 150 / 255.f, 156 / 255.f, 255 / 255.f, 255 / 255.f };

                    ImGui::Checkbox(xorstr_("Box"), &cfg.m_bbox);
                    ImGui::ColorEdit4(xorstr_("Box Color"), cfg.m_bbox_clr, picker_flags);
                    ImGui::Checkbox(xorstr_("Name"), &cfg.m_name);
                    ImGui::ColorEdit4("Name Color", cfg.m_name_clr, picker_flags);
                    ImGui::Checkbox(xorstr_("Health Bar"), &cfg.m_health_bar);
                    ImGui::Checkbox(xorstr_("Skeleton"), &cfg.m_skeleton);
                    ImGui::ColorEdit4(xorstr_("Skeleton Color"), cfg.m_skeleton_clr, picker_flags);
                    ImGui::Checkbox(xorstr_("Flags"), &cfg.m_flags);
                    ImGui::Checkbox(xorstr_("Ammo"), &cfg.m_ammo);
                    ImGui::ColorEdit4(xorstr_("Ammo Color"), cfg.m_ammo_clr, picker_flags);
                    ImGui::Checkbox(xorstr_("Distance"), &cfg.m_dist);
                    ImGui::Checkbox(xorstr_("Dormant ESP"), &cfg.m_dormant);
                    ImGui::Checkbox(xorstr_("Weapon"), &cfg.m_wpn_text);
                    ImGui::ColorEdit4(xorstr_("Weapon Color"), cfg.m_wpn_clr, picker_flags);
                    ImGui::Checkbox(xorstr_("Money"), &cfg.m_money);
                }
                ImGui::EndChild();
            }
            ImGui::EndGroup();

            ImGui::SameLine( );

            ImGui::BeginGroup( );
            {
                ImGui::BeginChild( xorstr_( "Other" ), ImVec2((region.x / 2) - spacing.x - (spacing.x / 2), ( region.y - 70 - ( spacing.y * 3 ) ) / 2 ) );
                {
                    auto& cfg = hacks::g_visuals->cfg( ).m_player;
                    ImGui::Checkbox(xorstr_("Watermark"), &cfg.m_watermark);
                    ImGui::Checkbox( xorstr_( "Glow" ), &cfg.m_glow );
                    ImGui::Checkbox( xorstr_( "Hitmarker" ), &cfg.m_hit_marker );
                    ImGui::Checkbox( xorstr_( "Hitmarker Sound" ), &cfg.m_hit_marker_sound );
                    ImGui::Checkbox( xorstr_( "OOF Arrow" ), &cfg.m_oof_arrow );
                    ImGui::ColorEdit4(xorstr_("Glow Color"), cfg.m_glow_clr, picker_flags);
                    ImGui::ColorEdit4( xorstr_( "OOF Color" ), cfg.m_oof_arrow_clr, picker_flags );
                    if (cfg.m_oof_arrow) {
                        ImGui::SliderInt( xorstr_( "OOF Arrow Size" ), &cfg.m_oof_arrow_size, 1, 48 );
                        ImGui::SliderInt( xorstr_( "OOF Arrow Range" ), &cfg.m_oof_arrow_dist, 1, 100 );
                    }

                }
                ImGui::EndChild( );

                ImGui::BeginChild( "Models", ImVec2( ( region.x / 2 ) - spacing.x - ( spacing.x / 2 ), ( region.y - 70 - ( spacing.y * 3 ) ) / 2 ) );
                {
                    auto& cfg = hacks::g_visuals->cfg( ).m_clred_mdls;

                    const char* mdl_type_list[ ]{
                        "regular",
                        "solid",
                        "glow",
                        "metallic",
                        "toxic",
                        "animated"
                        //"galaxy"

                    };

                    ImGui::Checkbox( xorstr_( "Player" ), &cfg.m_player );
                    ImGui::ColorEdit4( xorstr_( "Player Color" ), cfg.m_player_clr, picker_flags );
                    ImGui::Checkbox( xorstr_( "Player Hidden" ), &cfg.m_player_behind_wall );
                    ImGui::ColorEdit4( xorstr_( "Hidden Color" ), cfg.m_player_behind_wall_clr, picker_flags );
                    if (cfg.m_player
                        || cfg.m_player_behind_wall)
                        ImGui::Combo(
                            xorstr_( "Player Model" ),
                            &cfg.m_player_mdl_type, mdl_type_list, IM_ARRAYSIZE( mdl_type_list )
                        );

                    ImGui::Checkbox( xorstr_( "Team Chams" ), &cfg.m_teammate );
                    ImGui::ColorEdit4( xorstr_( "Team Chams Color" ), cfg.m_teammate_clr, picker_flags );
                    ImGui::Checkbox( xorstr_( "Team Chams Hidden" ), &cfg.m_teammate_behind_wall );
                    ImGui::ColorEdit4( xorstr_( "Hidden Color" ), cfg.m_teammate_behind_wall_clr, picker_flags );
                    if (cfg.m_teammate
                        || cfg.m_teammate_behind_wall)
                        ImGui::Combo(
                            xorstr_( "Team Model" ),
                            &cfg.m_teammate_mdl_type, mdl_type_list, IM_ARRAYSIZE( mdl_type_list )
                        );

                    ImGui::Checkbox( xorstr_( "Local Player" ), &cfg.m_local_player );
                    ImGui::ColorEdit4( xorstr_( "Local Color" ), cfg.m_local_player_clr, picker_flags );
                    if (cfg.m_local_player)
                        ImGui::Combo(
                            xorstr_( "Local Model" ),
                            &cfg.m_local_player_mdl_type, mdl_type_list, IM_ARRAYSIZE( mdl_type_list )
                        );

                    ImGui::Checkbox( xorstr_( "Local Fake" ), &cfg.m_local_player_fake );
                    ImGui::ColorEdit4( xorstr_( "Local Fake Color" ), cfg.m_local_player_fake_clr, picker_flags );
                    if (cfg.m_local_player_fake)
                        ImGui::Combo(
                            xorstr_( "Local Fake" ),
                            &cfg.m_local_player_fake_mdl_type, mdl_type_list, IM_ARRAYSIZE( mdl_type_list )
                        );

                    ImGui::Checkbox( xorstr_( "OS" ), &cfg.m_on_shot );
                    ImGui::ColorEdit4( xorstr_( "OS Color" ), cfg.m_on_shot_clr, picker_flags );
                    if (cfg.m_on_shot) {
                        ImGui::Combo(
                            xorstr_( "OS Model" ),
                            &cfg.m_on_shot_mdl_type, mdl_type_list, IM_ARRAYSIZE( mdl_type_list )
                        );

                        ImGui::SliderFloat( xorstr_( "OS Model Time" ), &cfg.m_on_shot_mdl_time, 0.1f, 5.f );
                    }

                    ImGui::Checkbox( xorstr_( "Ragdolls" ), &cfg.m_ragdoll );

                    ImGui::Checkbox( xorstr_( "Hands" ), &cfg.m_hands );
                    ImGui::ColorEdit4( xorstr_( "Hands Color" ), cfg.m_hands_clr, picker_flags );
                    if (cfg.m_hands)
                        ImGui::Combo(
                            xorstr_( "Hands model" ),
                            &cfg.m_hands_mdl_type, mdl_type_list, IM_ARRAYSIZE( mdl_type_list )
                        );

                    ImGui::Checkbox( xorstr_( "Gun Viewmodel" ), &cfg.m_wpn_view_model );
                    ImGui::ColorEdit4( xorstr_( "Gun Viewmodel Color" ), cfg.m_wpn_view_model_clr, picker_flags );
                    if (cfg.m_wpn_view_model)
                        ImGui::Combo(
                            xorstr_( "Viewmodel" ),
                            &cfg.m_wpn_view_model_mdl_type, mdl_type_list, IM_ARRAYSIZE( mdl_type_list )
                        );

                    ImGui::Checkbox( xorstr_( "Weapons" ), &cfg.m_weapons );
                    ImGui::ColorEdit4( xorstr_( "Weapons Color" ), cfg.m_weapons_clr, picker_flags );
                    if (cfg.m_weapons)
                        ImGui::Combo(
                            xorstr_( "Weapons" ),
                            &cfg.m_weapons_mdl_type, mdl_type_list, IM_ARRAYSIZE( mdl_type_list )
                        );

                    ImGui::Checkbox( xorstr_( "Shadow" ), &cfg.m_shadow );
                    ImGui::ColorEdit4( xorstr_( "Shadow Color" ), cfg.m_shadow_clr, picker_flags );
                    if (cfg.m_shadow)
                        ImGui::Combo(
                            xorstr_( "Shadow" ),
                            &cfg.m_shadow_mdl_type, mdl_type_list, IM_ARRAYSIZE( mdl_type_list )
                        );

                    ImGui::Checkbox( xorstr_( "Props" ), &cfg.m_props );
                    ImGui::ColorEdit3( xorstr_( "Props Color" ), cfg.m_props_clr, picker_flags );
                }
                ImGui::EndChild( );
            }
            ImGui::EndGroup( );
        }
        else if (active_tab == 2) {

            ImGui::BeginGroup();
            {
                ImGui::BeginChild("Outdoor Settings", ImVec2((region.x / 2) - spacing.x - (spacing.x / 2), (region.y - 70 - spacing.y * 2)));
                {
                    auto& cfg = hacks::g_visuals->cfg().m_effects;

                    ImGui::Checkbox(xorstr_("Remove Flash"), &cfg.m_remove_flash);

                    ImGui::Checkbox(xorstr_("Remove Smoke"), &cfg.m_remove_smoke);

                    ImGui::Checkbox(xorstr_("Remove Fog"), &cfg.m_remove_fog);

                    ImGui::Checkbox(xorstr_("Remove Skybox"), &cfg.m_remove_skybox);

                    ImGui::Checkbox(xorstr_("Disable Post Processing"), &cfg.m_disable_post_processing);
                    ImGui::Checkbox(xorstr_("Indicators"), &cfg.m_indicators);
                    ImGui::Checkbox(xorstr_("Trixie"), &cfg.m_menu_photo);
                    ImGui::Checkbox(xorstr_("Scope overlay"), &cfg.m_remove_scope_overlay);

                    ImGui::Keybind(xorstr_("Thirdperson"), &cfg.m_force_thirdperson_key, nullptr, true);
                    ImGui::Checkbox(xorstr_("TP Alive"), &cfg.m_force_thirdperson_alive);
                    ImGui::Checkbox(xorstr_("TP Dead"), &cfg.m_force_thirdperson_dead);
                    ImGui::SliderInt(xorstr_("TP Distance"), &cfg.m_thirdperson_distance, 50, 150);

                    ImGui::Checkbox(xorstr_("No Teammates"), &cfg.m_disable_rendering_of_teammates);
                    ImGui::Checkbox(xorstr_("No Ragdolls"), &cfg.m_disable_rendering_of_ragdolls);

                    ImGui::SliderInt(xorstr_("Transparent Walls"), &cfg.m_transparent_walls, 0, 100);
                    ImGui::SliderInt(xorstr_("Transparent Props"), &cfg.m_transparent_props, 0, 100);

                    const char* recoil_adjustment_list[]{
                        "None",
                        "remove shake",
                        "remove all"
                    };

                    ImGui::Combo(
                        xorstr_("Recoil adjustments"),
                        &cfg.m_recoil_adjustment, recoil_adjustment_list, IM_ARRAYSIZE(recoil_adjustment_list)
                    );

                    const char* brigthtness_adj_list[]{
                        "none",
                        "fullbright",
                        "nightmode"
                    };

                    ImGui::Combo(
                        xorstr_("World Adjustments"),
                        &cfg.m_brightness_adjustment, brigthtness_adj_list, IM_ARRAYSIZE(brigthtness_adj_list)
                    );

                    if (cfg.m_brightness_adjustment == 2)
                        ImGui::ColorEdit4(xorstr_("World Color"), cfg.m_brightess_mod, picker_flags);

                    ImGui::Checkbox(xorstr_("Bullet Tracers"), &cfg.m_bullet_tracers);
                    ImGui::ColorEdit4(xorstr_("Color"), cfg.m_bullet_tracers_clr, picker_flags);

                    ImGui::Checkbox(xorstr_("Impacts"), &cfg.m_bullet_impacts);

                    ImGui::Checkbox(xorstr_("Fov Changer"), &cfg.m_fov_changer);

                    if (cfg.m_fov_changer)
                        ImGui::SliderInt(xorstr_("Fov"), &cfg.m_fov, -20, 40);

                    ImGui::Checkbox(xorstr_("Viewmodel Fov Changer"), &cfg.m_viewmodel_fov_changer);

                    if (cfg.m_viewmodel_fov_changer)
                        ImGui::SliderInt(xorstr_("Viewmodel Fov"), &cfg.m_viewmodel_fov, -20, 40);

                    ImGui::Checkbox(xorstr_("Aspect Ratio"), &cfg.m_aspect_ratio_changer);

                    if (cfg.m_aspect_ratio_changer)
                        ImGui::SliderInt(xorstr_("Ratio"), &cfg.m_aspect_ratio, 100, 200);




                }
                ImGui::EndChild();
            }
            ImGui::EndGroup();

            ImGui::SameLine();

            ImGui::BeginGroup();
            {
                ImGui::BeginChild("Misc", ImVec2((region.x / 2) - spacing.x - (spacing.x / 2), (region.y - 70 - (spacing.y * 3)) / 2));

                {
                    auto& cfg = hacks::g_movement->cfg();

                    ImGui::Checkbox(xorstr_("Untrusted"), &cfg.m_anti_untrusted);
                    ImGui::Checkbox(xorstr_("Slide"), &cfg.m_slide_walk);
                    ImGui::Checkbox(xorstr_("Slow Walk"), &cfg.m_slow_walk);
                    ImGui::Keybind(xorstr_("Slow Walk key"), &cfg.m_slow_walk_key, nullptr, true );
                    ImGui::SliderFloat(xorstr_("Slow Walk Speed"), &cfg.m_slow_walk_speed, 0.f, 260.f);
                    ImGui::Keybind(xorstr_("FD Key"), &cfg.m_fake_duck_key, nullptr, true );
                    ImGui::Keybind(xorstr_("Peek Key"), &cfg.m_auto_peek_key, nullptr, true );
                    ImGui::Checkbox(xorstr_("Clantag"), &cfg.m_bClanTag);
                    ImGui::Checkbox(xorstr_("Crouch Cooldown"), &cfg.m_remove_crouch_cooldown);
                    ImGui::Checkbox(xorstr_("Bunnyhop"), &cfg.m_auto_bhop);
                    ImGui::Checkbox(xorstr_("Quickstop"), &cfg.m_fast_stop);
                    const char* auto_strafe_list[]{
                        ("None"),
                        ("View Angles"),
                        ("Directional")
                    };
                    ImGui::Combo(xorstr_("Auto strafe"), &cfg.m_auto_strafe_type, auto_strafe_list, IM_ARRAYSIZE(auto_strafe_list));
                    const char* main_gun_list[]{
                        ("none"),
                        ("auto"),
                        ("awp"),
                        ("scout")
                    };
                    ImGui::Checkbox(xorstr_("Buybot"), &cfg.m_bBuyBot);
                    ImGui::Combo(xorstr_("Primary"), &cfg.m_iBuyBotSnipers, main_gun_list, IM_ARRAYSIZE(main_gun_list));
                    const char* secondary_gun_list[]{
                        ("none"),
                        ("dual berettas"),
                        ("deagle/R8")
                    };
                    ImGui::Combo(xorstr_("Secondary"), &cfg.m_iBuyBotPistols, secondary_gun_list, IM_ARRAYSIZE(secondary_gun_list));
                    ImGui::Checkbox(xorstr_("Utilities"), &cfg.m_iBuyBotAdditional);
                }
                ImGui::EndChild();

                ImGui::BeginChild("Misc 2", ImVec2((region.x / 2) - spacing.x - (spacing.x / 2), (region.y - 70 - (spacing.y * 3)) / 2));

                {
                    auto& cfg = hacks::g_visuals->cfg().m_other;

                    if (ImGui::BeginCombo(xorstr_("Indicators"), "Indicators", 8)) {
                        const char* indicators_list[]{
                            ("LC"),
                            ("Rage"),
                            ("Cheat Name"),
                            ("FD"),
                            ("Minimum Damage"),
                            ("Safe"),
                            ("Cheat Name"),
                        };

                        static bool indicators_vars[IM_ARRAYSIZE(indicators_list)]{};

                        for (std::size_t i{}; i < IM_ARRAYSIZE(indicators_list); ++i) {
                            indicators_vars[i] = cfg.m_indicators & (1 << i);

                            ImGui::Selectable(
                                indicators_list[i], &indicators_vars[i],
                                ImGuiSelectableFlags_::ImGuiSelectableFlags_DontClosePopups
                            );

                            if (indicators_vars[i])
                                cfg.m_indicators |= (1 << i);
                            else
                                cfg.m_indicators &= ~(1 << i);
                        }
                    }
                    //ImGui::Checkbox(xorstr_("none##none"), &cfg.m_radar);
                    ImGui::Checkbox(xorstr_("Radar"), &cfg.m_radar);
                    ImGui::Checkbox(xorstr_("Spectators"), &cfg.m_spectators);
                    ImGui::Checkbox(xorstr_("Penetration crosshair"), &cfg.m_penetration_reticle);
                    ImGui::Checkbox(xorstr_("Crosshair"), &cfg.m_crosshair);
                    ImGui::Checkbox(xorstr_("Bomb"), &cfg.m_bomb);
                    ImGui::ColorEdit4(xorstr_("Bomb Color"), cfg.m_bomb_clr, picker_flags);
                    ImGui::Checkbox(xorstr_("Dropped guns"), &cfg.m_dropped_wpns);
                    ImGui::ColorEdit4(xorstr_("Dropped Color"), cfg.m_dropped_wpns_clr, picker_flags);
                    ImGui::Checkbox(xorstr_("Nade trajectory"), &cfg.m_grenade_trajectory);
                    ImGui::ColorEdit4(xorstr_("Trace Color"), cfg.m_grenade_trajectory_clr, picker_flags);
                    ImGui::Checkbox(xorstr_("Accuracy Overlay"), &cfg.m_inaccuracy);
                    ImGui::ColorEdit4(xorstr_("Overlay Color"), cfg.m_inaccuracy_clr, picker_flags);
                    ImGui::Checkbox(xorstr_("Nade Warning"), &cfg.m_grenade_warning);
                    ImGui::Checkbox(xorstr_("Rain (!)"), &cfg.m_rain);

                }
                ImGui::EndChild();
            }
            ImGui::EndGroup();

            ImGui::SameLine();

           

        }
        else if (active_tab == 3) {
            ImGui::BeginGroup();
            {
                ImGui::BeginChild("Skinchanger", ImVec2((region.x / 2) - spacing.x - (spacing.x / 2), (region.y - 70 - spacing.y * 2)));
                {
                    static std::size_t cur_wpn{}, cur_paint_kit[hacks::c_skins::k_max_wpns]{};

                    auto& cfg = hacks::g_skins->cfg();

                    if (ImGui::BeginCombo(xorstr_("knife##skins"), hacks::g_skins->knives().at(cfg.m_knife_index).m_name.data(), 20)) {
                        for (std::size_t i{}; i < hacks::c_skins::k_max_knives; ++i) {
                            const auto& knife = hacks::g_skins->knives().at(i);

                            if (ImGui::Selectable(knife.m_name.data(), cfg.m_knife_index == i))
                                cfg.m_knife_index = i;
                        }

                        ImGui::EndCombo();
                    }
                }
                ImGui::EndChild();

            }
            ImGui::EndGroup();

            ImGui::SameLine();

        }
        else if (active_tab == 4) {

            ImGui::BeginGroup();
            {
                ImGui::BeginChild("Config List", ImVec2((region.x / 2) - spacing.x - (spacing.x / 2), region.y - 70 - (spacing.y * 2)));
                {
                    static char name[64u]{};

                    ImGui::InputText(xorstr_("Name"), name, 64u);

                    if (ImGui::Button(xorstr_("Load"), ImVec2(ImGui::GetContentRegionMax().x - style.WindowPadding.x, 25)))
                        sdk::g_cfg->load(name);

                    if (ImGui::Button(xorstr_("Save"), ImVec2(ImGui::GetContentRegionMax().x - style.WindowPadding.x, 25)))
                        sdk::g_cfg->save(name);

                    ImGui::ColorEdit4( xorstr_("Accent Color"), color, picker_flags | ImGuiColorEditFlags_NoAlpha | !ImGuiColorEditFlags_AlphaPreview);
                }
                ImGui::EndChild();
            }
            ImGui::EndGroup();

            ImGui::SameLine();

            ImGui::BeginGroup();
            {
                ImGui::BeginChild( xorstr_("Update Log"), ImVec2((region.x / 2) - spacing.x - (spacing.x / 2), region.y - 70 - (spacing.y * 2)));
                {
                   // if (ImGui::Button("Button", ImVec2(ImGui::GetContentRegionMax().x - style.WindowPadding.x, 25))) ImGui::InsertNotification({ ImGuiToastType_Success, 1500, " [3/8/23]" });

                }
                ImGui::EndChild();
            }
            ImGui::EndGroup();
        }
        ImGui::PopStyleVar();

    }
    ImGui::End();

}
void zoiak_is_gay::watermark()
{
    auto& cfg = hacks::g_visuals->cfg().m_player;

    if (!cfg.m_watermark)
        return;

    const auto draw_list = ImGui::GetForegroundDrawList();
    const auto text_font = F::poppins_micro ? F::poppins_micro : ImGui::GetFont();
    const auto logo_font = F::poppins_semibold ? F::poppins_semibold : text_font;
    constexpr auto text_size = 16.f;
    constexpr auto logo_size = 18.f;
    constexpr auto padding_x = 6.f;
    constexpr auto gap = 4.f;
    constexpr auto layer_gap = 2.f;
    constexpr auto height = 20.f;
    const auto base_pos = ImVec2(10.f, 10.f);
    const auto accent = ImGui::GetColorU32(c::accent_color);
    const auto bg = IM_COL32(20, 20, 24, 190);
    const auto outline = IM_COL32(45, 45, 52, 210);
    const auto text_clr = ImGui::GetColorU32(c::text::text_active);

    auto username = std::string("User");
    if (valve::g_engine && valve::g_engine->in_game()) {
        if (const auto info = valve::g_engine->player_info(valve::g_engine->local_player_index()); info.has_value())
            username = info.value().m_name;
    }

    auto build = std::string("[stable]");
#ifdef BETA
    build = "[beta]";
#endif

    const auto fps_value = std::to_string(static_cast<int>(ImGui::GetIO().Framerate + 0.5f));
    auto ping_value = std::string("0");
    if (valve::g_engine) {
        if (const auto net_channel = valve::g_engine->net_channel_info())
            ping_value = std::to_string(static_cast<int>((net_channel->latency(0) + net_channel->latency(1)) * 1000.f + 0.5f));
    }

    auto server_text = std::string("localhost");
    if (valve::g_engine && valve::g_engine->in_game() && valve::g_client_state && valve::g_client_state->m_level_name_short[0])
        server_text = valve::g_client_state->m_level_name_short;

    const auto tick_value = valve::g_global_vars && valve::g_global_vars->m_interval_per_tick > 0.f
        ? std::to_string(static_cast<int>((1.f / valve::g_global_vars->m_interval_per_tick) + 0.5f))
        : std::string("0");

    const auto text_width = [&](ImFont* font, const float size, const std::string& text) {
        return font->CalcTextSizeA(size, FLT_MAX, 0.f, text.c_str()).x;
    };
    const auto ctext_width = [&](ImFont* font, const float size, const char* text) {
        return font->CalcTextSizeA(size, FLT_MAX, 0.f, text).x;
    };

    const auto brand = std::string("katehack");
    const auto logo = std::string("k");
    const auto first_width = padding_x * 2.f
        + text_width(logo_font, logo_size, logo) + gap
        + text_width(text_font, text_size, brand) + gap
        + text_width(text_font, text_size, build) + gap
        + text_width(text_font, text_size, username);

    const auto fps_suffix = std::string("fps");
    const auto ping_suffix = std::string("ms");
    const auto tick_suffix = std::string("tps");
    const auto second_width = padding_x * 2.f
        + text_width(text_font, text_size, fps_value) + text_width(text_font, text_size, fps_suffix) + gap
        + text_width(text_font, text_size, ping_value) + text_width(text_font, text_size, ping_suffix) + gap
        + text_width(text_font, text_size, server_text) + gap
        + text_width(text_font, text_size, tick_value) + text_width(text_font, text_size, tick_suffix);

    const auto draw_layer = [&](const ImVec2& pos, const float width) {
        draw_list->AddRectFilled(pos, ImVec2(pos.x + width, pos.y + height), bg, 4.f);
        draw_list->AddRect(pos, ImVec2(pos.x + width, pos.y + height), outline, 4.f);
        draw_list->AddRectFilled(ImVec2(pos.x + 1.f, pos.y + 1.f), ImVec2(pos.x + width - 1.f, pos.y + 2.f), accent);
    };
    const auto draw_text = [&](ImFont* font, const float size, const char* text, ImVec2& pos, const ImU32 clr) {
        draw_list->AddText(font, size, ImVec2(pos.x + 1.f, pos.y + 1.f), IM_COL32(0, 0, 0, 160), text);
        draw_list->AddText(font, size, pos, clr, text);
        pos.x += ctext_width(font, size, text);
    };

    const auto second_pos = ImVec2(base_pos.x, base_pos.y + height + layer_gap);
    draw_layer(base_pos, first_width);
    draw_layer(second_pos, second_width);

    auto draw_pos = ImVec2(base_pos.x + padding_x, base_pos.y + 3.f);
    draw_text(logo_font, logo_size, logo.c_str(), draw_pos, accent);
    draw_pos.x += gap;
    draw_text(text_font, text_size, brand.c_str(), draw_pos, text_clr);
    draw_pos.x += gap;
    draw_text(text_font, text_size, build.c_str(), draw_pos, accent);
    draw_pos.x += gap;
    draw_text(text_font, text_size, username.c_str(), draw_pos, text_clr);

    draw_pos = ImVec2(second_pos.x + padding_x, second_pos.y + 3.f);
    draw_text(text_font, text_size, fps_value.c_str(), draw_pos, text_clr);
    draw_text(text_font, text_size, fps_suffix.c_str(), draw_pos, accent);
    draw_pos.x += gap;
    draw_text(text_font, text_size, ping_value.c_str(), draw_pos, text_clr);
    draw_text(text_font, text_size, ping_suffix.c_str(), draw_pos, accent);
    draw_pos.x += gap;
    draw_text(text_font, text_size, server_text.c_str(), draw_pos, text_clr);
    draw_pos.x += gap;
    draw_text(text_font, text_size, tick_value.c_str(), draw_pos, text_clr);
    draw_text(text_font, text_size, tick_suffix.c_str(), draw_pos, accent);
}

void zoiak_is_gay::keybind_indicators()
{
    if (!hacks::g_visuals->cfg().m_effects.m_indicators)
        return;

    const auto is_down = [](const int key) {
        return key && HIWORD(GetKeyState(key));
    };
    const auto is_active = [](const int key) {
        return key && LOWORD(GetKeyState(key));
    };

    std::vector<const char*> active_binds{};

    const auto& aim_cfg = hacks::g_aim_bot->cfg();
    const auto& exploits_cfg = hacks::g_exploits->cfg();
    const auto& movement_cfg = hacks::g_movement->cfg();
    const auto& effects_cfg = hacks::g_visuals->cfg().m_effects;
    const auto& anti_aim_cfg = hacks::g_anti_aim->cfg();

    if (exploits_cfg.m_enabled && is_active(exploits_cfg.m_dt_key))
        active_binds.push_back("dt");
    if (exploits_cfg.m_enabled && is_active(exploits_cfg.m_hide_shots_key))
        active_binds.push_back("hs");
    if (is_down(aim_cfg.m_min_dmg_override_key))
        active_binds.push_back("md");
    if (is_down(aim_cfg.m_force_baim_key))
        active_binds.push_back("baim");
    if (is_down(aim_cfg.m_force_safe_point_key))
        active_binds.push_back("safe");
    if (is_down(movement_cfg.m_fake_duck_key))
        active_binds.push_back("fd");
    if (movement_cfg.m_slow_walk && is_down(movement_cfg.m_slow_walk_key))
        active_binds.push_back("slow");
    if (is_down(movement_cfg.m_auto_peek_key))
        active_binds.push_back("peek");
    if (effects_cfg.m_force_thirdperson_alive && is_active(effects_cfg.m_force_thirdperson_key))
        active_binds.push_back("tp");
    if (is_active(anti_aim_cfg.m_manual_left_key))
        active_binds.push_back("left");
    if (is_active(anti_aim_cfg.m_manual_right_key))
        active_binds.push_back("right");
    if (anti_aim_cfg.m_desync && is_active(anti_aim_cfg.m_side_invert_key))
        active_binds.push_back("invert");

    if (active_binds.empty() && !g_imgui_opened)
        return;

    const auto text_font = F::poppins_micro ? F::poppins_micro : ImGui::GetFont();
    constexpr auto text_size = 16.f;
    constexpr auto padding_x = 6.f;
    constexpr auto row_height = 18.f;
    const auto accent = ImGui::GetColorU32(c::accent_color);
    const auto bg = IM_COL32(20, 20, 24, 190);
    const auto outline = IM_COL32(45, 45, 52, 210);
    const auto text_clr = ImGui::GetColorU32(c::text::text_active);

    const auto text_width = [](ImFont* font, const float size, const char* text) {
        return font->CalcTextSizeA(size, FLT_MAX, 0.f, text).x;
    };

    auto content_width = 72.f;
    for (const auto label : active_binds)
        content_width = std::max(content_width, text_width(text_font, text_size, label) + padding_x * 2.f);

    const auto rows_count = std::max<std::size_t>(active_binds.size(), 1u);
    const auto list_height = padding_x * 2.f + row_height * rows_count;
    const auto window_size = ImVec2(content_width, list_height);
    const auto display_size = ImGui::GetIO().DisplaySize;
    static auto indicator_pos = ImVec2{};
    static auto initialized = false;

    if (!initialized) {
        indicator_pos = ImVec2(display_size.x * 0.5f - window_size.x * 0.5f, display_size.y * 0.5f + 24.f);
        initialized = true;
    }

    auto flags = ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoBackground
        | ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse
        | ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoCollapse;

    if (!g_imgui_opened)
        flags |= ImGuiWindowFlags_NoInputs | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoNav;

    ImGui::SetNextWindowPos(indicator_pos, ImGuiCond_Always);
    ImGui::SetNextWindowSize(window_size, ImGuiCond_Always);
    ImGui::Begin("##keybind_indicators", nullptr, flags);
    {
        const auto draw_list = ImGui::GetWindowDrawList();
        auto pos = ImGui::GetWindowPos();

        if (g_imgui_opened) {
            ImGui::SetCursorScreenPos(pos);
            ImGui::InvisibleButton("##keybind_indicators_drag", window_size);

            if (ImGui::IsItemActive() && ImGui::IsMouseDragging(ImGuiMouseButton_Left)) {
                const auto mouse_delta = ImGui::GetIO().MouseDelta;
                indicator_pos.x = std::clamp(indicator_pos.x + mouse_delta.x, 0.f, std::max(0.f, display_size.x - window_size.x));
                indicator_pos.y = std::clamp(indicator_pos.y + mouse_delta.y, 0.f, std::max(0.f, display_size.y - window_size.y));
                ImGui::SetWindowPos(indicator_pos);
                pos = indicator_pos;
            }
            else {
                indicator_pos = pos;
            }
        }
        else {
            indicator_pos = pos;
        }

        const auto draw_layer = [&](const ImVec2& layer_pos, const float height) {
            draw_list->AddRectFilled(layer_pos, ImVec2(layer_pos.x + window_size.x, layer_pos.y + height), bg, 4.f);
            draw_list->AddRect(layer_pos, ImVec2(layer_pos.x + window_size.x, layer_pos.y + height), outline, 4.f);
            draw_list->AddRectFilled(ImVec2(layer_pos.x + 1.f, layer_pos.y + 1.f), ImVec2(layer_pos.x + window_size.x - 1.f, layer_pos.y + 2.f), accent);
        };
        const auto draw_text = [&](ImFont* font, const float size, const char* text, const ImVec2& text_pos, const ImU32 clr) {
            draw_list->AddText(font, size, text_pos + ImVec2(1.f, 1.f), IM_COL32(0, 0, 0, 160), text);
            draw_list->AddText(font, size, text_pos, clr, text);
        };

        draw_layer(pos, list_height);

        auto row_pos = ImVec2(pos.x + padding_x, pos.y + padding_x - 1.f);
        for (const auto label : active_binds) {
            draw_text(
                text_font, text_size, label,
                row_pos,
                text_clr
            );
            row_pos.y += row_height;
        }
    }
    ImGui::End();
}


void zoiak_is_gay::Setup(IDirect3DDevice9* pDevice, unsigned int uFontFlags)
{
    ImGui::CreateContext();

    // setup platform and renderer bindings
    ImGui_ImplWin32_Init(window);
    ImGui_ImplDX9_Init(pDevice);

    // setup colors
    ImGui::StyleColorsDark();

    // create io
    ImGuiIO& io = ImGui::GetIO();

    // Setup Fonts //
    {
        io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
        io.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;

        ImFontConfig cfg;   
        //cfg.FontBuilderFlags = ImGuiFreeTypeBuilderFlags_ForceAutoHint | ImGuiFreeTypeBuilderFlags_LightHinting | ImGuiFreeTypeBuilderFlags_LoadColor;

        F::poppins_medium = io.Fonts->AddFontFromMemoryCompressedTTF(poppinsmed_compressed_data, poppinsmed_compressed_size, 18.f, &cfg, io.Fonts->GetGlyphRangesCyrillic());
        F::poppins_micro = io.Fonts->AddFontFromMemoryCompressedTTF(poppinsmed_compressed_data, poppinsmed_compressed_size, 16.f, &cfg, io.Fonts->GetGlyphRangesCyrillic());
        F::poppins_semibold = io.Fonts->AddFontFromMemoryCompressedTTF(poppinssemibold_compressed_data, poppinssemibold_compressed_size, 18.f, &cfg, io.Fonts->GetGlyphRangesCyrillic());
        // F::icon = io.Fonts->AddFontFromMemoryTTF(icon_font, sizeof(icon_font), 16.f, &cfg, io.Fonts->GetGlyphRangesCyrillic());
    }

    //finish init
    init = true;
}

void zoiak_is_gay::Destroy()
{
    release_menu_photo();

    // shutdown imgui directx9 renderer binding
    ImGui_ImplDX9_Shutdown();

    // shutdown imgui win32 platform binding
    ImGui_ImplWin32_Shutdown();

    // destroy imgui context
    ImGui::DestroyContext();
}
