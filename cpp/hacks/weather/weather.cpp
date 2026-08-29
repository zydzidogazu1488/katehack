#include "../../../inc.hpp"
#include "weather.h"

void hacks::c_weather::update_weather() {
	if (m_weather_created)
		return;

	if (!hacks::g_visuals->cfg().m_other.m_rain)
		return;

	static valve::client_class_t* precipiation = nullptr;

	if (!precipiation) {
		for (auto cl_class = valve::g_client->all_classes(); cl_class && !precipiation; cl_class = cl_class->m_next) {
			if (cl_class->m_class_id == valve::e_class_id::precipitation)
				precipiation = cl_class;
		}
	}

	if (precipiation
		&& precipiation->m_create_fn) {
		valve::i_client_networkable* rain_networkable = ((valve::i_client_networkable * (*) (int, int))precipiation->m_create_fn) (max_edicts - 1, 0);

		if (!rain_networkable)
			return;

		auto rain_unk = ((valve::i_client_renderable*)rain_networkable)->get_client_unknown();

		if (!rain_unk)
			return;

		auto rain_ent = rain_unk->get_base_entity();

		if (!rain_ent)
			return;

		if (!rain_ent->networkable())
			return;

		static auto raincheck = valve::g_cvar->find_var(xorstr_("r_RainCheck"));

		raincheck->m_callbacks.m_size = 0;

		raincheck->set_int(1);

		rain_networkable->pre_data_update(0);
		rain_networkable->on_pre_data_changed(0);

		rain_ent->precip_type() = 0;
		rain_ent->obb_min() = vec3_t(-32768.f, -32768.f, -32768.f);
		rain_ent->obb_max() = vec3_t(32768.f, 32768.f, 32768.f);

		using fn_t = void(__thiscall*)(const std::uintptr_t, const int);

		const auto networkable = rain_ent->networkable();
		if (networkable) {
			(*reinterpret_cast<fn_t**>(networkable))[5u](networkable, 0);
			(*reinterpret_cast<fn_t**>(networkable))[7u](networkable, 0);
		}

		m_weather_created = true;
	}
}

