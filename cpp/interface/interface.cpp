#include "interface.h"

#pragma warning (disable : 4244)

struct tab_anim
{
    float animation;
    bool should_loop;
};

ImU32 ToImGui(int colColor[4])
{
    return (((ImU32)(colColor[3]) << IM_COL32_A_SHIFT) | ((ImU32)(colColor[2]) << IM_COL32_B_SHIFT) | ((ImU32)(colColor[1]) << IM_COL32_G_SHIFT) | ((ImU32)(colColor[0]) << IM_COL32_R_SHIFT));
}

bool ci::tabex(const char* label, bool selected, const ImVec2& size_arg, ImGuiButtonFlags flags)
{
    static tab_anim selected_tab = {};

    ImGuiWindow* window = GetCurrentWindow();
    if (window->SkipItems)
        return false;

    ImGuiContext& g = *GImGui;
    const ImGuiStyle& style = g.Style;
    const ImGuiID id = window->GetID(label);
    const ImVec2 label_size = CalcTextSize(label, NULL, true);

    ImVec2 pos = window->DC.CursorPos;
    if ((flags & ImGuiButtonFlags_AlignTextBaseLine) && style.FramePadding.y < window->DC.CurrLineTextBaseOffset) // Try to vertically align buttons that are smaller/have no padding so that text baseline matches (bit hacky, since it shouldn't be a flag)
        pos.y += window->DC.CurrLineTextBaseOffset - style.FramePadding.y;
    ImVec2 size = CalcItemSize(size_arg, label_size.x + style.FramePadding.x * 2.0f, label_size.y + style.FramePadding.y * 2.0f);

    const ImRect bb(pos, ImVec2(pos.x + size.x, pos.y + size.y));
    ItemSize(size, style.FramePadding.y);
    if (!ItemAdd(bb, id))
        return false;

    if (g.LastItemData.InFlags & ImGuiItemFlags_ButtonRepeat)
        flags |= ImGuiButtonFlags_Repeat;

    bool hovered, held;
    bool pressed = ButtonBehavior(bb, id, &hovered, &held, flags);

    static std::map <ImGuiID, tab_anim> anim;
    auto it_anim = anim.find(id);
    if (it_anim == anim.end())
    {
        anim.insert({ id, {0} });
        it_anim = anim.find(id);
    }

    if (selected) {
        static bool bNeedsIncrement = false;
             if (selected_tab.animation >= 1.f)
              bNeedsIncrement = false;
             else if (selected_tab.animation <= 0.0002f)
               bNeedsIncrement = true;
           selected_tab.animation = ImClamp(selected_tab.animation + (ImGui::GetIO().DeltaTime * (bNeedsIncrement ? 1.f : -1.f)), 0.0001f, 1.f); //speed of anim
    }
 
    // Render
    RenderNavHighlight(bb, id);
    window->DrawList->AddRectFilled(bb.Min, ImVec2(bb.Min.x + 2, bb.Max.y), ImColor(224.f, 153.f, 54.f, it_anim->second.animation), 5.f, ImDrawFlags_RoundCornersTopRight | ImDrawFlags_RoundCornersBottomRight);

    if (g.LogEnabled)
        LogSetNextTextDecoration("[", "]");

    PushStyleColor(ImGuiCol_Text, ImVec4(186 / 255.f, 186 / 255.f, 186 / 255.f, selected ? selected_tab.animation : 1.f));
    RenderTextClipped(ImVec2(bb.Min.x + style.FramePadding.x, bb.Min.y + style.FramePadding.y), ImVec2(bb.Max.x - style.FramePadding.x, bb.Max.y - style.FramePadding.y), label, NULL, &label_size, style.ButtonTextAlign, &bb);
    PopStyleColor();

    IMGUI_TEST_ENGINE_ITEM_INFO(id, label, g.LastItemData.StatusFlags);
    return pressed;
}

bool ci::tab(const char* label, bool selected, const ImVec2& size_arg)
{
    return tabex(label, selected, size_arg, ImGuiButtonFlags_None);
}
