#pragma once

#include <cstdint>
#include <algorithm>
#include <iostream>
#include <iomanip>
#include <map>

#include "../../.hpp/dependencies/imgui/imgui_internal.h"
#include "../../.hpp/dependencies/imgui/imgui.h"


using namespace ImGui;

namespace ci {
    bool tabex(const char* label, bool selected, const ImVec2& size_arg, ImGuiButtonFlags flags);
    bool tab(const char* label, bool selected, const ImVec2& size_arg);
};
    