#pragma once

namespace hacks {
	class c_weather {
	public:
		void update_weather();
		__forceinline void reset_weather() const;

		bool m_weather_created{};

	};
	inline const std::unique_ptr < c_weather > g_weather = std::make_unique < c_weather >();
}


