#include "imgui.h"

namespace c {
	
	inline ImVec4 accent_color = ImColor(150, 156, 255, 255);
	inline ImVec4 accent_color_low = ImColor(150, 156, 255, 30);
	inline ImVec4 accent_color_transparency = ImColor(150, 156, 255, 0);
	
	namespace bg
	{
		inline ImVec4 background = ImColor(7, 5, 7, 255);
		inline ImVec4 background_outline = ImColor(11, 10, 12, 255);
		inline ImVec4 background_border = ImColor(10, 9, 10, 255);

		inline ImVec2 size = ImVec2(620, 480);
		inline float rounding = 4.f;
	}

	namespace child
	{
		inline ImVec4 background_outline = ImColor(16, 15, 16, 255);
		inline float rounding = 2.f;
	}

	namespace text
	{
		inline ImVec4 text_active = ImColor(255, 255, 255, 255);
		inline ImVec4 text_hov = ImColor(122, 122, 123, 255);
		inline ImVec4 text = ImColor(92, 92, 93, 255);

		inline ImVec4 text_hide = ImColor(92, 92, 93, 0);
	}

	namespace checkbox
	{
		inline ImVec4 background_outline = ImColor(16, 15, 16, 255);
		inline ImVec4 checkmark_active = ImColor(0, 0, 0, 255);
		inline ImVec4 checkmark_inactive = ImColor(0, 0, 0, 0);

		inline float rounding = 4.f;
	}

	namespace slider
	{
		inline ImVec4 background_outline = ImColor(16, 15, 16, 255);
		inline ImVec4 circle_inactive = ImColor(25, 25, 25, 255);

		inline float rounding = 30.f;
	}

	namespace combo
	{
		inline ImVec4 background_outline = ImColor(16, 15, 16, 255);
		inline ImVec4 checkmark_active = ImColor(0, 0, 0, 255);
		inline ImVec4 checkmark_inactive = ImColor(0, 0, 0, 0);

		inline float rounding = 4.f;
	}

	namespace picker
	{
		inline ImVec4 background_outline = ImColor(16, 15, 16, 255);
		inline float rounding = 2.f;
	}

	namespace keybind
	{
		inline ImVec4 background_outline = ImColor(16, 15, 16, 255);
		inline float rounding = 2.f;
	}

	namespace button
	{
		inline ImVec4 background_outline = ImColor(16, 15, 16, 255);
		inline float rounding = 2.f;
	}

	namespace input
	{
		inline ImVec4 background_outline = ImColor(16, 15, 16, 255);
		inline float rounding = 2.f;
	}

	namespace tab
	{
		inline ImVec4 background_inactive = ImColor(16, 15, 16, 0);
	}

	namespace config_selector
	{
		inline ImVec4 background_outline = ImColor(16, 15, 16, 255);
		inline float rounding = 2.f;
	}
}