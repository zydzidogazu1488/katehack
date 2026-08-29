#include "../../inc.hpp"
#include "../interface/interface.h"
#include "../../.hpp/dependencies/cfg/cfg.hpp"
#include "../hacks/weather/weather.h"
#include "../../.hpp/hacks/menu/menu.h"

extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);
namespace hooks {


	
	// dogshit btw
	LRESULT WINAPI wnd_proc(HWND hwnd, UINT msg, WPARAM wparam, LPARAM lparam)
	{
		if (msg == WM_KEYDOWN && wparam == VK_INSERT)
			zoiak_is_gay::g_imgui_opened = !zoiak_is_gay::g_imgui_opened;

		bool bPressedMenuKeys = false;
		if (msg == WM_LBUTTONDOWN || msg == WM_RBUTTONDOWN || msg == WM_RBUTTONUP || msg == WM_LBUTTONUP || msg == WM_MOUSEMOVE || msg == WM_MOUSEWHEEL)
			bPressedMenuKeys = true;

		bool bIsMenuVisible = zoiak_is_gay::g_imgui_opened;
		if (zoiak_is_gay::init && bIsMenuVisible && ImGui_ImplWin32_WndProcHandler(hwnd, msg, wparam, lparam))
			return true;

		if (bIsMenuVisible && bPressedMenuKeys)
			return false;

		// return input controls to the game
		return CallWindowProcW(zoiak_is_gay::old_wnd_proc, hwnd, msg, wparam, lparam);
	}

	long D3DAPI	d3d9_reset(IDirect3DDevice9* device, D3DPRESENT_PARAMETERS* present_params) {

		if (!zoiak_is_gay::init)
			return orig_d3d9_reset(device, present_params);

		// invalidate vertex & index buffer, release fonts texture
		zoiak_is_gay::release_menu_photo();
		ImGui_ImplDX9_InvalidateDeviceObjects();

		const HRESULT hReset = orig_d3d9_reset(device, present_params);

		// get directx device and create fonts texture
		if (hReset == D3D_OK)
			ImGui_ImplDX9_CreateDeviceObjects();

		return hReset;
	}

	long D3DAPI d3d9_present(IDirect3DDevice9* device)
	{

		// init gui (fonts, sizes, styles, colors) once
		if (!zoiak_is_gay::init)
			zoiak_is_gay::Setup(device);

		ImGui_ImplDX9_NewFrame();
		ImGui_ImplWin32_NewFrame();
		ImGui::NewFrame();
		{
			zoiak_is_gay::DrawMenu();
			zoiak_is_gay::watermark();
			zoiak_is_gay::keybind_indicators();
		}
		ImGui::EndFrame();
		ImGui::Render();



		// render draw lists from draw data
		ImGui_ImplDX9_RenderDrawData(ImGui::GetDrawData());

		return orig_d3d9_present(device);
	}

	void* __fastcall alloc_key_values_memory( const std::uintptr_t ecx, const std::uintptr_t edx, const int size ) {
		const auto ret_addr = *reinterpret_cast< std::uintptr_t* >( _AddressOfReturnAddress( ) );
		if ( ret_addr == g_ctx->addresses( ).m_alloc_key_values_engine
			|| ret_addr == g_ctx->addresses( ).m_alloc_key_values_client )
			return nullptr;

		return orig_alloc_key_values_memory( ecx, edx, size );
	}

	void __fastcall paint( const std::uintptr_t ecx, const std::uintptr_t edx, const int mode ) {
		orig_paint( ecx, edx, mode );

		if ( mode & 1 || mode & 2 ) {
			valve::g_surface->start_drawing( );

			hacks::g_visuals->on_paint( );

			valve::g_surface->finish_drawing( );
		}
	}

	int __fastcall sv_cheats_get_int( valve::cvar_t* const ecx, const std::uintptr_t edx ) {
		if ( *reinterpret_cast< std::uintptr_t* >( _AddressOfReturnAddress( ) ) != g_ctx->addresses( ).m_cam_sv_cheats_ret )
			return orig_sv_cheats_get_int( ecx, edx );

		return 1;
	}

	void __fastcall draw_model(
		valve::studio_render_t* const ecx, const std::uintptr_t edx,
		const std::uintptr_t a0, const valve::draw_model_info_t& info,
		mat3x4_t* const bones, float* const a3, float* const a4, const vec3_t& origin, int flags
	) {
		if ( !hacks::g_visuals->on_draw_model( ecx, edx, a0, info, bones, a3, a4, origin, flags ) )
			return;

		orig_draw_model( ecx, edx, a0, info, bones, a3, a4, origin, flags );
	}

	void __fastcall lock_cursor( const std::uintptr_t ecx, const std::uintptr_t edx ) {
		using unlock_cursor_t = void( __thiscall* )( const std::uintptr_t );

		if ( zoiak_is_gay::g_imgui_opened )
			return ( *reinterpret_cast< unlock_cursor_t** >( ecx ) )[ 66u ]( ecx );

		orig_lock_cursor( ecx, edx );
	}

	void __fastcall on_screen_size_change( const std::uintptr_t ecx, const std::uintptr_t edx, int old_width, int old_height ) {
		orig_on_screen_size_change( ecx, edx, old_width, old_height );

		hacks::g_visuals->init( );
	}

	void __fastcall draw_set_clr(
		valve::c_surface* const ecx, const std::uintptr_t edx, const int r, const int g, const int b, const int a
	) {
		if ( !hacks::g_visuals->cfg( ).m_effects.m_remove_scope_overlay )
			return orig_draw_set_clr( ecx, edx, r, g, b, a );

		const auto ret_addr = *reinterpret_cast< std::uintptr_t* >( _AddressOfReturnAddress( ) );
		if ( ret_addr == g_ctx->addresses( ).m_ret_to_scope_arc
			|| ret_addr == g_ctx->addresses( ).m_ret_to_scope_lens )
			return orig_draw_set_clr( ecx, edx, r, g, b, 0 );

		if ( ret_addr != g_ctx->addresses( ).m_ret_to_scope_clear 
			&& ret_addr != g_ctx->addresses( ).m_ret_to_scope_blurry )
			return orig_draw_set_clr( ecx, edx, r, g, b, a );

		orig_draw_set_clr( ecx, edx, 0, 0, 0, 255 );

		const auto& screen_size = ImGui::GetIO( ).DisplaySize;
		const auto center = screen_size / 2.f;

		ecx->add_line( { center.x, 0.f }, { center.x, screen_size.y } );
		ecx->add_line( { 0.f, center.y }, { screen_size.x, center.y } );

		orig_draw_set_clr( ecx, edx, r, g, b, 0 );
	}

	__declspec ( naked ) void __stdcall create_move_proxy( const int seq_number, const float input_sample_frame_time, const bool active ) {
		__asm {
			push ebp
			mov ebp, esp
			push ebx
			push esp
			push dword ptr[ ebp + 16 ]
			push dword ptr[ ebp + 12 ]
			push dword ptr[ ebp + 8 ]
			call create_move
			pop ebx
			pop ebp
			retn 12
		}
	}

	void __stdcall create_move( const int seq_number, const float input_sample_frame_time, const bool active, bool& send_packet ) {
		orig_create_move( valve::g_client, seq_number, input_sample_frame_time, active );

		send_packet = true;

		hacks::g_movement->should_fake_duck( ) = false;

		if ( !valve::g_local_player )
			return;

		auto& user_cmd = valve::g_input->m_cmds[ seq_number % 150 ];
		if ( !user_cmd.m_number )
			return;

		const auto net_channel_info = valve::g_engine->net_channel_info( );
		if ( !net_channel_info )
			return;

		{
			auto& net_info = g_ctx->net_info( );

			net_info.m_lerp = std::max(
				g_ctx->cvars( ).m_cl_interp->get_float( ),
				g_ctx->cvars( ).m_cl_interp_ratio->get_float( ) / g_ctx->cvars( ).m_cl_updaterate->get_float( )
			);
			net_info.m_latency = { net_channel_info->latency( 1 ), net_channel_info->latency( 0 ) };
		}

		if ( !valve::g_local_player->alive( ) )
			return;

		if ( ( g_ctx->weapon( ) = valve::g_local_player->weapon( ) ) )
			g_ctx->wpn_data( ) = g_ctx->weapon( )->wpn_data( );
		else
			g_ctx->wpn_data( ) = nullptr;

		{
			static float prev_spawn_time = valve::g_local_player->spawn_time( );
			if ( prev_spawn_time != valve::g_local_player->spawn_time( ) ) {
				hacks::g_eng_pred->reset_on_spawn( );

				hacks::g_exploits->ticks_allowed( ) = 0;

				prev_spawn_time = valve::g_local_player->spawn_time( );
			}
		}

		hacks::g_movement->should_fake_duck( )
			= hacks::g_movement->cfg( ).m_fake_duck_key
			&& HIWORD( GetKeyState( hacks::g_movement->cfg( ).m_fake_duck_key ) )
			&& valve::g_local_player->flags( ) & valve::e_ent_flags::on_ground
			&& !( user_cmd.m_buttons & valve::e_buttons::in_jump );

		hacks::g_eng_pred->old_user_cmd( ) = user_cmd;

		if ( !hacks::g_exploits->try_to_recharge( ) ) {
			hacks::g_eng_pred->prepare( );

			hacks::g_exploits->manage_wpn( user_cmd );

			if ( g_ctx->weapon( ) && g_ctx->wpn_data( )
				&& !( g_ctx->flags( ) & e_context_flags::can_shoot )
				&& ( ( static_cast< std::size_t >( g_ctx->wpn_data( )->m_unk_type - 2 ) <= 5
					|| g_ctx->weapon( )->item_index( ) == valve::e_item_index::taser )
					&& g_ctx->weapon( )->item_index( ) != valve::e_item_index::revolver ) )
				user_cmd.m_buttons &= ~valve::e_buttons::in_attack;

			hacks::g_movement->on_create_move( user_cmd );

			hacks::g_visuals->on_create_move( user_cmd );

			hacks::g_eng_pred->predict( &user_cmd );

			hacks::g_anti_aim->choke( &user_cmd );

			if ( g_ctx->flags( ) & e_context_flags::recharge ) {
				if ( !hacks::g_movement->should_fake_duck( )
					&& !hacks::g_exploits->shift( )
					&& !hacks::g_exploits->charged( ) )
					g_ctx->flags( ) &= ~e_context_flags::choke;

				user_cmd.m_buttons &= ~valve::e_buttons::in_attack;
			}
			else {
				hacks::g_aim_bot->on_create_move( user_cmd );

				if ( user_cmd.m_buttons & valve::e_buttons::in_attack
					&& !( g_ctx->flags( ) & e_context_flags::aim_fire )
					&& g_ctx->flags( ) & e_context_flags::can_shoot ) {
					user_cmd.m_view_angles -= valve::g_local_player->aim_punch( ) * g_ctx->cvars( ).m_weapon_recoil_scale->get_float( );

					user_cmd.m_view_angles.x = std::remainder( user_cmd.m_view_angles.x, 360.f );
					user_cmd.m_view_angles.y = std::remainder( user_cmd.m_view_angles.y, 360.f );
					user_cmd.m_view_angles.z = std::remainder( user_cmd.m_view_angles.z, 360.f );

					user_cmd.m_view_angles.x = std::clamp( user_cmd.m_view_angles.x, -89.f, 89.f );
					user_cmd.m_view_angles.y = std::clamp( user_cmd.m_view_angles.y, -180.f, 180.f );
					user_cmd.m_view_angles.z = std::clamp( user_cmd.m_view_angles.z, -90.f, 90.f );
				}
			}

			hacks::g_anti_aim->set_pitch( user_cmd );

			hacks::g_movement->normalize( user_cmd );

			hacks::g_movement->rotate(
				user_cmd, hacks::g_eng_pred->old_user_cmd( ).m_view_angles,
				valve::g_local_player->flags( ), valve::g_local_player->move_type( )
			);

			if ( g_ctx->flags( ) & e_context_flags::can_shoot
				&& g_ctx->will_shoot( g_ctx->weapon( ), user_cmd ) ) {
				auto& anim_data = hacks::g_anim_sync->local_data( );

				anim_data.m_shot_cmd_number = user_cmd.m_number;

				if ( g_ctx->wpn_data( ) ) {
					if ( static_cast< std::size_t >( g_ctx->wpn_data( )->m_unk_type - 2 ) > 5 )
						anim_data.m_shot_valid_wpn = g_ctx->weapon( )->item_index( ) == valve::e_item_index::taser;
					else
						anim_data.m_shot_valid_wpn = true;
				}
				else
					anim_data.m_shot_valid_wpn = false;

				if ( anim_data.m_shot_valid_wpn ) {
					if ( !hacks::g_movement->should_fake_duck( ) ) {
						hacks::g_exploits->cur_shift_amount( ) = hacks::g_exploits->next_shift_amount( );

						if ( hacks::g_exploits->force_choke( )
							&& g_ctx->flags( ) & e_context_flags::can_choke )
							g_ctx->flags( ) |= e_context_flags::choke;
						else
							g_ctx->flags( ) &= ~e_context_flags::choke;
					}

					if ( g_ctx->flags( ) & e_context_flags::aim_fire ) {
						const auto& aim_target = hacks::g_aim_bot->last_target( );

						hacks::g_shots->add(
							g_ctx->shoot_pos( ), aim_target.m_entry,
							aim_target.m_lag_record, aim_target.m_dmg,
							hacks::g_exploits->next_shift_amount( )
						);
					}
					else
						hacks::g_shots->add(
							g_ctx->shoot_pos( ), nullptr, nullptr,
							0, hacks::g_exploits->next_shift_amount( )
						);
				}
			}



			hacks::g_anim_sync->update_local_real( user_cmd );

			hacks::g_eng_pred->restore( );

			if ( g_ctx->weapon( ) ) {
				g_ctx->weapon( )->recoil_index( ) = hacks::g_eng_pred->recoil_index( );
				g_ctx->weapon( )->accuracy_penalty( ) = hacks::g_eng_pred->accuracy_penalty( );
			}

			send_packet = !( g_ctx->flags( ) & e_context_flags::choke );
		}
		else {
			send_packet = false;

			user_cmd.m_tick = std::numeric_limits< int >::max( );

			hacks::g_anim_sync->setup_local_bones( );

			auto& local_data = hacks::g_eng_pred->local_data( ).at( user_cmd.m_number % 150 );

			local_data.init( user_cmd );
			local_data.save( user_cmd.m_number );
		}

		hacks::g_eng_pred->local_data( ).at( user_cmd.m_number % 150 ).m_move = hacks::g_eng_pred->old_user_cmd( ).m_move;

		hacks::g_movement->prev_view_yaw( ) = hacks::g_eng_pred->old_user_cmd( ).m_view_angles.y;

		hacks::g_movement->normalize( user_cmd );

		bool break_lc{};

		if ( valve::g_client_state->m_last_cmd_out != hacks::g_exploits->recharge_cmd( )
			&& hacks::g_movement->is_peeking( )
			&& hacks::g_exploits->next_shift_amount( )
			&& !hacks::g_exploits->cur_shift_amount( )
			&& ( hacks::g_exploits->type( ) == 2 || hacks::g_exploits->type( ) == 3 ) ) {
			hacks::g_exploits->type( ) = 5;

			auto& local_data = hacks::g_eng_pred->local_data( ).at( user_cmd.m_number % 150 );

			local_data.m_override_tick_base = local_data.m_restore_tick_base = true;
			local_data.m_adjusted_tick_base = local_data.m_tick_base - hacks::g_exploits->next_shift_amount( );

			break_lc = true;
		}

		if ( !send_packet ) {
			auto& net_channel = valve::g_client_state->m_net_channel;

			const auto backup_choked_packets = net_channel->m_choked_packets;

			net_channel->m_choked_packets = 0;
			net_channel->send_datagram( 0 );
			--net_channel->m_out_seq_number;

			net_channel->m_choked_packets = backup_choked_packets;
		}
		else {
			g_ctx->broke_lc( ) = ( valve::g_local_player->origin( ) - g_ctx->last_sent_origin( ) ).length_2d_sqr( ) > 4096.f;

			g_ctx->last_sent_origin( ) = valve::g_local_player->origin( );

			if ( !hacks::g_exploits->cur_shift_amount( )
				|| ( hacks::g_exploits->type( ) != 3 && hacks::g_exploits->type( ) != 4 ) )
				g_ctx->add_packet( user_cmd.m_number );

			if ( valve::g_client_state->m_last_cmd_out == hacks::g_exploits->recharge_cmd( ) ) {
				auto& local_data = hacks::g_eng_pred->local_data( ).at( user_cmd.m_number % 150 );

				local_data.m_override_tick_base = true;
				local_data.m_adjusted_tick_base = hacks::g_exploits->adjust_tick_base(
					valve::g_client_state->m_choked_cmds + 1, 1, -valve::g_client_state->m_choked_cmds
				);
			}
			else if ( break_lc ) {
				hacks::g_exploits->type( ) = 5;
				hacks::g_exploits->cur_shift_amount( ) = hacks::g_exploits->next_shift_amount( );
			}
		}

		g_ctx->last_cmd_number( ) = user_cmd.m_number;

		hacks::g_exploits->charged( ) = false;

		if ( user_cmd.m_tick != std::numeric_limits< int >::max( )
			&& send_packet ) {
			if ( !hacks::g_exploits->cur_shift_amount( )
				|| hacks::g_exploits->type( ) == 3
				|| hacks::g_exploits->type( ) == 4 )
				if ( valve::g_client_state->m_last_cmd_out != hacks::g_exploits->recharge_cmd( ) )
					g_ctx->last_sent_cmd_number( ) = user_cmd.m_number;
		}

		static float prev_spawn_time = 0.0f;
		if (hacks::g_movement->cfg().m_bBuyBot && valve::g_local_player->spawn_time() != prev_spawn_time)
		{
			std::string buy;

			switch (hacks::g_movement->cfg().m_iBuyBotSnipers)
			{
			case 1:
				buy += xorstr_("buy g3sg1; ");
				break;
			case 2:
				buy += xorstr_("buy awp; ");
				break;
			case 3:
				buy += xorstr_("buy ssg08; ");
				break;
			}

			switch (hacks::g_movement->cfg().m_iBuyBotPistols)
			{
			case 1:
				buy += xorstr_("buy elite; ");
				break;
			case 2:
				buy += xorstr_("buy deagle; buy revolver; ");
				break;
			}



			if (hacks::g_movement->cfg().m_iBuyBotAdditional)
				buy += xorstr_("buy vesthelm; buy vest; buy taser; buy molotov; buy hegrenade; buy smokegrenade; buy defuser; ");
			valve::g_engine->exec_cmd(buy.data());
			prev_spawn_time = valve::g_local_player->spawn_time();
		}

		if ( g_ctx->flags( ) & e_context_flags::aim_fire
			|| user_cmd.m_buttons & valve::e_buttons::in_attack )
			hacks::g_anim_sync->local_data( ).m_last_shot_time = valve::g_global_vars->m_cur_time;

		hacks::g_eng_pred->last_user_cmd( ) = user_cmd;

		valve::g_local_player->velocity_modifier( ) = hacks::g_eng_pred->velocity_modifier( );

		valve::g_input->m_verified_cmds[ seq_number % 150 ] = { user_cmd, user_cmd.calc_checksum( ) };
	}
	 

	void __stdcall frame_stage_notify( const valve::e_frame_stage stage ) {
		if ( !valve::g_local_player )
			return orig_frame_stage_notify( stage );

		hacks::g_skins->on_frame_stage( stage );

		const auto in_game = valve::g_engine->in_game( );

		if ( stage == valve::e_frame_stage::render_start ) {
			hacks::g_visuals->on_render_start( );

			using set_clan_tag_t = void(__fastcall*)(const char*, const char*);

			static int prev_tag = -1;
			static bool reset_tag = false;

			if (hacks::g_movement->cfg().m_bClanTag) {
				const auto i = 0;

				if (i != prev_tag) {
					reset_tag = true;

					auto tag = "";

					switch (i)
					{
					case 0:
						tag = ("katehack");
						break;
			//		case 1:
			//			tag = ("k@");
			//			break;
			//		case 2:
				//		tag = ("kat");
				//		break;
				//	case 3:
				//		tag = ("kate");
				//		break;
				//	case 4:
				//		tag = ("katehack");
				//		break;
				//	case 5:
				//		tag = ("a$tro");
				//		break;
				//	case 6:
				//		tag = ("a$tr");
				//		break;
				//	case 7:
				//		tag = ("a$t");
				//		break;
				//	case 8:
				//		tag = ("a$");
					//	break;
					//case 9:
						//tag = ("a");
					//	break;
					}

					if (g_ctx->addresses().m_set_clan_tag)
						reinterpret_cast<set_clan_tag_t>(g_ctx->addresses().m_set_clan_tag)(tag, tag);


					prev_tag = i;
				}
			}
			else if (reset_tag) {
				reset_tag = false;
				prev_tag = -1;

				if (g_ctx->addresses().m_set_clan_tag)
					reinterpret_cast<set_clan_tag_t>(g_ctx->addresses().m_set_clan_tag)("", "");
			}

			if ( in_game ) {
				if ( hacks::g_exploits->type( ) == 5 ) {
					auto& var_mapping = valve::g_local_player->var_mapping( );

					for ( int i{}; i < var_mapping.m_interpolated_entries; ++i )
						var_mapping.m_entries.at( i ).m_needs_to_interpolate = false;
				}

				static bool res_rain = false;

				if (res_rain && !hacks::g_visuals->cfg().m_other.m_rain) {
					hacks::g_weather->reset_weather();
					res_rain = false;
				}

				if (!res_rain && hacks::g_visuals->cfg().m_other.m_rain) {
					hacks::g_weather->m_weather_created = false;
					res_rain = true;
				}

				if (res_rain)
					hacks::g_weather->update_weather();

				const auto correction_ticks = hacks::g_exploits->calc_correction_ticks( );
				for ( auto i = 1; i <= valve::g_global_vars->m_max_clients; ++i ) {
					const auto player = static_cast< valve::c_player* >(
						valve::g_entity_list->find_entity( i )
					);
					if ( !player
						|| player->dormant( )
						|| !player->alive( )
						|| player == valve::g_local_player )
						continue;

					auto& entry = hacks::g_lag_comp->entry( i - 1 );

					if ( player->sim_time( ) == player->old_sim_time( )
						|| ( entry.m_unk = false, correction_ticks == -1 )
						|| std::abs( valve::to_ticks( player->sim_time( ) ) - valve::g_client_state->m_server_tick ) <= ( correction_ticks + 1 ) ) {
						if ( !entry.m_unk )
							continue;
					}
					else
						entry.m_unk = true;

					auto& var_mapping = player->var_mapping( );

					for ( int j{}; j < var_mapping.m_interpolated_entries; ++j )
						var_mapping.m_entries.at( j ).m_needs_to_interpolate = false;
				}
			}
		}

		orig_frame_stage_notify( stage );

		if ( stage == valve::e_frame_stage::net_update_end ) {
			if ( in_game ) {
				const auto& vis_cfg = hacks::g_visuals->cfg( );
				if ( vis_cfg.m_clred_mdls.m_ragdoll
					|| vis_cfg.m_effects.m_disable_rendering_of_ragdolls ) {
					for ( auto i = 1; i <= valve::g_entity_list->highest_index( ); ++i ) {
						const auto entity = valve::g_entity_list->find_entity( i );
						if ( !entity )
							continue;

						const auto client_class = entity->client_class( );
						if ( !client_class
							|| client_class->m_class_id != valve::e_class_id::ragdoll )
							continue;

						entity->use_fast_path( ) = false;
					}
				}

				const auto correction_ticks = hacks::g_exploits->calc_correction_ticks( );
				if ( correction_ticks == -1 )
					hacks::g_exploits->correction_amount( ) = 0;
				else {
					if ( valve::g_local_player->sim_time( ) > valve::g_local_player->old_sim_time( ) ) {
						const auto delta = valve::to_ticks( valve::g_local_player->sim_time( ) ) - valve::g_client_state->m_server_tick;
						if ( std::abs( delta ) <= correction_ticks )
							hacks::g_exploits->correction_amount( ) = delta;
					}
				}

				valve::g_engine->fire_events( );
			}

			hacks::g_shots->on_net_update( );

			hacks::g_lag_comp->on_net_update( );
		}
		else if ( stage == valve::e_frame_stage::render_end )
			hacks::g_visuals->on_render_end( );

		if ( in_game ) {
			if ( const auto view_model = valve::g_local_player->view_model( ) ) {
				static float cycle{}, anim_time{};

				if ( stage == valve::e_frame_stage::net_update_post_data_update_start ) {
					view_model->cycle( ) = cycle;
					view_model->anim_time( ) = anim_time;
				}

				cycle = view_model->cycle( );
				anim_time = view_model->anim_time( );
			}
		}
	}
	
	void __fastcall update_client_side_anim( valve::c_player* const ecx, const std::uintptr_t edx ) {
		if ( !ecx->alive( )
			|| ecx->index( ) < 1
			|| ecx->index( ) > 64 )
			return orig_update_client_side_anim( ecx, edx );

		if ( !g_ctx->allow_anim_update( ) ) {
			const auto mdl_bone_counter = **reinterpret_cast< unsigned long** >(
				g_ctx->addresses( ).m_invalidate_bone_cache + 0xau
			);

			static auto prev_mdl_bone_counter = ecx->mdl_bone_counter( );

			if ( mdl_bone_counter != prev_mdl_bone_counter )
				hacks::g_anim_sync->setup_local_bones( );

			prev_mdl_bone_counter = mdl_bone_counter;

			return;
		}

		for ( auto& layer : ecx->anim_layers( ) )
			layer.m_owner = ecx;

		orig_update_client_side_anim( ecx, edx );
	}

	bool __fastcall setup_bones(
		const std::uintptr_t ecx, const std::uintptr_t edx, mat3x4_t* const bones, int max_bones, int mask, float time
	) {
		const auto player = reinterpret_cast< valve::c_player* >( ecx - sizeof( std::uintptr_t ) );
		if ( !player->alive( )
			|| player->index( ) < 1
			|| player->index( ) > 64 )
			return orig_setup_bones( ecx, edx, bones, max_bones, mask, time );

		if ( !g_ctx->allow_setup_bones( ) ) {
			if ( !bones 
				|| max_bones == -1 )
				return true;

			if ( player == valve::g_local_player ) {
				std::memcpy(
					bones, hacks::g_anim_sync->local_data( ).m_real.m_bones.data( ),
					max_bones * sizeof( mat3x4_t )
				);
			}
			else {
				const auto& entry = hacks::g_lag_comp->entry( player->index( ) - 1 );

				std::memcpy(
					bones, entry.m_bones.data( ),
					max_bones * sizeof( mat3x4_t )
				);
			}

			return true;
		}

		if ( const auto backup_last_setup_bones_frame = player->last_setup_bones_frame( ) ) {
			const auto backup_frame_count = valve::g_global_vars->m_frame_count;

			const auto index = player->index( );

			auto adjusted = false;

			if ( valve::g_global_vars->m_frame_time < 0.0033333334 ) {
				const auto frame_count = index % 3 + 2 * ( index % 3 ) + 1;

				valve::g_global_vars->m_frame_count = frame_count;
				player->last_setup_bones_frame( ) = frame_count;

				adjusted = true;
			}
			else if ( valve::g_global_vars->m_frame_time < 0.0050000004 ) {
				const auto frame_count = 2 * ( index % 2 ) + 1;

				valve::g_global_vars->m_frame_count = frame_count;
				player->last_setup_bones_frame( ) = frame_count;

				adjusted = true;
			}
			else if ( valve::g_global_vars->m_frame_time < 0.0066666668 ) {
				const auto frame_count = 3 * ( index % 3 );

				valve::g_global_vars->m_frame_count = frame_count;
				player->last_setup_bones_frame( ) = frame_count;

				adjusted = true;
			}

			if ( adjusted ) {
				const auto ret = orig_setup_bones( ecx, edx, bones, max_bones, mask, time );

				valve::g_global_vars->m_frame_count = backup_frame_count;
				player->last_setup_bones_frame( ) = backup_last_setup_bones_frame;

				return ret;
			}
		}

		return orig_setup_bones( ecx, edx, bones, max_bones, mask, time );
	}

	void __fastcall do_extra_bones_processing(
		valve::c_player* const ecx, const std::uintptr_t edx, int a0, int a1, int a2, int a3, int a4, int a5
	) {}

	void __fastcall accumulate_layers(
		valve::c_player* const ecx, const std::uintptr_t edx, int a0, int a1, float a2, int a3
	) {
		if ( ecx->index( ) < 1
			|| ecx->index( ) > 64 )
			return orig_accumulate_layers( ecx, edx, a0, a1, a2, a3 );

		if ( const auto anim_state = ecx->anim_state( ) ) {
			const auto backup_first_update = anim_state->m_first_update;

			anim_state->m_first_update = true;

			orig_accumulate_layers( ecx, edx, a0, a1, a2, a3 );

			anim_state->m_first_update = backup_first_update;

			return;
		}

		orig_accumulate_layers( ecx, edx, a0, a1, a2, a3 );
	}

	void __fastcall standard_blending_rules(
		valve::c_player* const ecx, const std::uintptr_t edx, valve::model_data_t* const mdl_data, int a1, int a2, float a3, int mask
	) {
		if ( ecx->index( ) < 1
			|| ecx->index( ) > 64 )
			return orig_standard_blending_rules( ecx, edx, mdl_data, a1, a2, a3, mask );

		if ( g_ctx->force_bone_mask( ) )
			mask = 0x100;

		const auto bone_index = ecx->lookup_bone( "lean_root" );
		if ( bone_index == -1 )
			return orig_standard_blending_rules( ecx, edx, mdl_data, a1, a2, a3, mask );

		auto& bone_flags = mdl_data->m_bone_flags.at( bone_index );

		const auto backup_bone_flags = bone_flags;
		
		bone_flags = 0u;

		orig_standard_blending_rules( ecx, edx, mdl_data, a1, a2, a3, mask );

		bone_flags = backup_bone_flags;
	}

	void __fastcall packet_start(
		const std::uintptr_t ecx, const std::uintptr_t edx, const int in_seq, const int out_acked
	) {
		if ( !valve::g_local_player 
			|| !valve::g_local_player->alive( ) )
			return orig_packet_start( ecx, edx, in_seq, out_acked );

		auto& sented_cmds = g_ctx->sented_cmds( );
		if ( sented_cmds.empty( )
			|| std::find( sented_cmds.rbegin( ), sented_cmds.rend( ), out_acked ) == sented_cmds.rend( ) )
			return;

		sented_cmds.erase(
			std::remove_if(
				sented_cmds.begin( ), sented_cmds.end( ),
				[ & ] ( const int cmd_number ) {
					return cmd_number < out_acked;
				}
			),
			sented_cmds.end( )
		);

		return orig_packet_start( ecx, edx, in_seq, out_acked );
	}

	void __fastcall packet_end( const std::uintptr_t ecx, const std::uintptr_t edx ) {
		if ( !valve::g_local_player
			|| valve::g_client_state->m_server_tick != valve::g_client_state->m_delta_tick )
			return orig_packet_end( ecx, edx );

		const auto& local_data = hacks::g_eng_pred->local_data( ).at( valve::g_client_state->m_cmd_ack % 150 );
		if ( local_data.m_spawn_time == valve::g_local_player->spawn_time( )
			&& local_data.m_shift_amount > 0
			&& local_data.m_tick_base > valve::g_local_player->tick_base( )
			&& ( local_data.m_tick_base - valve::g_local_player->tick_base( ) ) <= 17 )
			valve::g_local_player->tick_base( ) = local_data.m_tick_base + 1;

		orig_packet_end( ecx, edx );
	}

	void __fastcall physics_simulate( valve::c_player* const ecx, const std::uintptr_t edx ) {
		if ( ecx != valve::g_local_player
			|| !ecx->alive( )
			|| ecx->sim_tick( ) == valve::g_global_vars->m_tick_count )
			return orig_physics_simulate( ecx, edx );

		const auto& user_cmd = ecx->cmd_context( ).m_user_cmd;
		if ( user_cmd.m_tick >= std::numeric_limits< int >::max( ) ) {
			ecx->sim_tick( ) = valve::g_global_vars->m_tick_count;

			return hacks::g_eng_pred->net_vars( ).at( user_cmd.m_number % 150 ).store( user_cmd.m_number );
		}

		if ( user_cmd.m_number == ( valve::g_client_state->m_cmd_ack + 1 ) )
			ecx->velocity_modifier( ) = hacks::g_eng_pred->net_velocity_modifier( );

		hacks::g_eng_pred->net_vars( ).at( ( user_cmd.m_number - 1 ) % 150 ).restore( user_cmd.m_number - 1 );

		const auto backup_tick_base = ecx->tick_base( );

		const auto& local_data = hacks::g_eng_pred->local_data( ).at( user_cmd.m_number % 150 );
		if ( local_data.m_spawn_time == ecx->spawn_time( ) && local_data.m_override_tick_base )
			ecx->tick_base( ) = local_data.m_adjusted_tick_base;

		const auto weapon = ecx->weapon( );
		if ( weapon
			&& weapon->item_index( ) == valve::e_item_index::revolver
			&& weapon->postpone_fire_ready_time( ) == std::numeric_limits< float >::max( ) )
			weapon->postpone_fire_ready_time( ) = hacks::g_eng_pred->postpone_fire_ready_time( );

		orig_physics_simulate( ecx, edx );

		if ( weapon
			&& weapon->item_index( ) == valve::e_item_index::revolver
			&& weapon->postpone_fire_ready_time( ) == std::numeric_limits< float >::max( ) )
			weapon->postpone_fire_ready_time( ) = hacks::g_eng_pred->postpone_fire_ready_time( );

		if ( local_data.m_spawn_time == ecx->spawn_time( )
			&& local_data.m_override_tick_base && local_data.m_restore_tick_base )
			ecx->tick_base( ) = backup_tick_base + ecx->tick_base( ) - local_data.m_adjusted_tick_base;

		ecx->physics_collision_state( ) = 0;

		hacks::g_eng_pred->net_vars( ).at( user_cmd.m_number % 150 ).store( user_cmd.m_number );
	}

	void __fastcall on_latch_interpolated_vars(
		valve::c_player* const ecx, const std::uintptr_t edx, const int flags
	) {
		if ( !valve::g_engine->in_game( )
			|| ecx != valve::g_local_player )
			return orig_on_latch_interpolated_vars( ecx, edx, flags );

		const auto backup_sim_time = ecx->sim_time( );

		const auto& local_data = hacks::g_eng_pred->local_data( ).at( valve::g_client_state->m_cmd_ack % 150 );
		if ( local_data.m_spawn_time == valve::g_local_player->spawn_time( )
			&& local_data.m_shift_amount > 0 )
			ecx->sim_time( ) += valve::to_time( local_data.m_shift_amount );

		orig_on_latch_interpolated_vars( ecx, edx, flags );

		ecx->sim_time( ) = backup_sim_time;
	}

	bool __fastcall should_interpolate( valve::c_player* const ecx, const std::uintptr_t edx ) {
		if ( ecx != valve::g_local_player
			|| valve::g_client_state->m_last_cmd_out != hacks::g_exploits->recharge_cmd( ) )
			return orig_should_interpolate( ecx, edx );

		auto& var_mapping = ecx->var_mapping( );

		for ( int i{}; i < var_mapping.m_interpolated_entries; ++i )
			var_mapping.m_entries.at( i ).m_needs_to_interpolate = false;

		return false;
	}

	bool __fastcall write_user_cmd_delta_to_buffer(
		const std::uintptr_t ecx, const std::uintptr_t edx,
		const int slot, valve::bf_write_t* const buffer,
		int from, int to, const bool is_new_cmd
	) {
		if ( !valve::g_local_player )
			return orig_write_user_cmd_delta_to_buffer( ecx, edx, slot, buffer, from, to, is_new_cmd );

		const auto move_msg = reinterpret_cast< valve::move_msg_t* >( 
			*reinterpret_cast< std::uintptr_t* >(
				reinterpret_cast< std::uintptr_t >( _AddressOfReturnAddress( ) ) - sizeof( std::uintptr_t )
			) - 0x58u
		);

		if ( hacks::g_exploits->cur_shift_amount( )
			|| valve::g_client_state->m_last_cmd_out == hacks::g_exploits->recharge_cmd( ) ) {
			if ( from == -1 ) {
				if ( valve::g_client_state->m_last_cmd_out == hacks::g_exploits->recharge_cmd( ) ) {
					move_msg->m_new_cmds = 1;
					move_msg->m_backup_cmds = 0;

					const auto next_cmd_number = valve::g_client_state->m_choked_cmds + valve::g_client_state->m_last_cmd_out + 1;

					for ( to = next_cmd_number - move_msg->m_new_cmds + 1; to <= next_cmd_number; ++to ) {
						if ( !orig_write_user_cmd_delta_to_buffer( ecx, edx, slot, buffer, from, to, true ) )
							break;

						from = to;
					}
				}
				else if ( hacks::g_exploits->type( ) == 5 ) {
					hacks::g_exploits->handle_break_lc( ecx, edx, slot, buffer, from, to, move_msg );
					return true;
				}
				else
					hacks::g_exploits->handle_other_shift( ecx, edx, slot, buffer, from, to, move_msg );
			}

			return true;
		}
		
		if ( from == -1 ) {
			const auto v86 = std::min( move_msg->m_new_cmds + hacks::g_exploits->ticks_allowed( ), 16 );

			int v69{};

			const auto v70 = v86 - move_msg->m_new_cmds;
			if ( v70 >= 0 )
				v69 = v70;

			hacks::g_exploits->ticks_allowed( ) = v69;
		}

		return orig_write_user_cmd_delta_to_buffer( ecx, edx, slot, buffer, from, to, is_new_cmd );
	}

	void __cdecl velocity_modifier( valve::recv_proxy_data_t* const data, valve::c_entity* const entity, void* const out ) {
		orig_velocity_modifier( data, entity, out );

		if ( !valve::g_local_player
			|| entity->index( ) != valve::g_local_player->index( )
			|| data->m_value.m_float == hacks::g_eng_pred->net_velocity_modifier( ) )
			return;

		hacks::g_eng_pred->net_velocity_modifier( ) = data->m_value.m_float;

		valve::g_prediction->m_prev_ack_had_errors = true;
	}

	void __cdecl sequence( valve::recv_proxy_data_t* const data, valve::c_entity* const entity, void* const out ) {
		if ( valve::g_local_player
			&& valve::g_local_player->alive( ) )
			if ( const auto owner = valve::g_entity_list->find_entity( entity->view_model_owner( ) ) )
				if ( owner->index( ) == valve::g_local_player->index( ) )
					if ( const auto weapon = static_cast< valve::c_weapon* >( valve::g_entity_list->find_entity( entity->view_model_weapon_handle( ) ) ) )
						if ( const auto client_class = weapon->client_class( ); client_class && client_class->m_class_id == valve::e_class_id::knife )
							data->m_value.m_int = hacks::g_skins->correct_sequence( weapon->item_index( ), data->m_value.m_int );

		orig_sequence( data, entity, out );
	}

	void __fastcall modify_eye_pos( valve::anim_state_t* const ecx, const std::uintptr_t edx, vec3_t& eye_pos ) {
		const auto backup_smooth_height_valid = ecx->m_smooth_height_valid;
		const auto backup_camera_smooth_height = ecx->m_camera_shooth_height;

		ecx->m_smooth_height_valid = false;

		orig_modify_eye_pos( ecx, edx, eye_pos );

		ecx->m_smooth_height_valid = backup_smooth_height_valid;
		ecx->m_camera_shooth_height = backup_camera_smooth_height;

		eye_pos.z -= ecx->m_player->view_offset( ).z - std::floor( ecx->m_player->view_offset( ).z );
	}

	bool __fastcall process_temp_entities( const std::uintptr_t ecx, const std::uintptr_t edx, const std::uintptr_t msg ) {
		const auto backup_max_clients = valve::g_client_state->m_max_clients;

		valve::g_client_state->m_max_clients = 1;

		const auto ret = orig_process_temp_entities( ecx, edx, msg );

		valve::g_client_state->m_max_clients = backup_max_clients;

		valve::g_engine->fire_events( );

		return ret;
	}

	void __fastcall level_shutdown( const std::uintptr_t ecx, const std::uintptr_t edx ) {
		hacks::g_eng_pred->reset_on_spawn( );

		hacks::g_shots->elements( ).clear( );

		hacks::g_exploits->recharge_cmd( ) = 
			hacks::g_exploits->ticks_allowed( ) =
				hacks::g_exploits->cur_shift_amount( ) = 
					hacks::g_exploits->next_shift_amount( ) = 0;

		g_ctx->freeze_time( ) = false;

		orig_level_shutdown( ecx, edx );
	}

	float __fastcall hooks::get_screen_aspect_ratio( const std::uintptr_t ecx, const std::uintptr_t edx, const int w, const int h ) {
		const auto& cfg = hacks::g_visuals->cfg( );

		if ( !cfg.m_effects.m_aspect_ratio_changer )
			return orig_get_screen_aspect_ratio( ecx, edx, w, h );

		return cfg.m_effects.m_aspect_ratio / 100.f;
	}

	bool __cdecl glow_effect_spectator(
		valve::c_player* const player, valve::c_player* const local,
		int& style, vec3_t& clr, float& alpha_from, float& alpha_to,
		float& time_from, float& time_to, bool& animate
	) {
		const auto& cfg = hacks::g_visuals->cfg( );
		if ( !cfg.m_player.m_glow
			|| player->friendly( ) )
			return orig_glow_effect_spectator(
				player, local, style, clr, alpha_from, alpha_to,
				time_from, time_to, animate
			);

		style = 0;

		clr.x = cfg.m_player.m_glow_clr[ 0u ];
		clr.y = cfg.m_player.m_glow_clr[ 1u ];
		clr.z = cfg.m_player.m_glow_clr[ 2u ];

		alpha_to = cfg.m_player.m_glow_clr[ 3u ];

		return true;
	}

	void __fastcall get_clr_modulation(
		valve::material_t* const ecx, const std::uintptr_t edx,
		float* const r, float* const g, float* const b
	) {
		orig_get_clr_modulation( ecx, edx, r, g, b );

		const auto texture_group_name = ecx->texture_group( );
		const auto prop_mat = *reinterpret_cast< const std::uint32_t* >( texture_group_name + 8u ) == 't po';

		const auto& cfg = hacks::g_visuals->cfg( );

		/* idc */
		if ( cfg.m_effects.m_remove_skybox
			&& *reinterpret_cast< const std::uint32_t* >( texture_group_name ) == 'BykS' ) {
			*r = *g = *b = 0.f;

			return;
		}

		if ( prop_mat
			&& cfg.m_clred_mdls.m_props ) {
			*r *= cfg.m_clred_mdls.m_props_clr[ 0u ];
			*g *= cfg.m_clred_mdls.m_props_clr[ 1u ];
			*b *= cfg.m_clred_mdls.m_props_clr[ 2u ];

			return;
		}

		if ( cfg.m_effects.m_brightness_adjustment != 2 )
			return;

		if ( !prop_mat
			&& *reinterpret_cast< const std::uint32_t* >( texture_group_name + 3u ) != 't dl' )
			return;

		*r *= cfg.m_effects.m_brightess_mod[ 0u ];
		*g *= cfg.m_effects.m_brightess_mod[ 1u ];
		*b *= cfg.m_effects.m_brightess_mod[ 2u ];
	}

	bool __stdcall is_using_static_prop_debug_modes( ) {
		const auto& cfg = hacks::g_visuals->cfg( );

		return cfg.m_clred_mdls.m_props
			|| cfg.m_effects.m_transparent_walls != 100
			|| cfg.m_effects.m_transparent_props != 100
			|| cfg.m_effects.m_brightness_adjustment == 2;
	}

	int __fastcall list_leaves_in_box(
		const std::uintptr_t ecx, const std::uintptr_t edx,
		const vec3_t& mins, const vec3_t& maxs, const uint16_t* const list, const int max
	) {
		if ( *reinterpret_cast< std::uintptr_t* >( _AddressOfReturnAddress( ) ) != g_ctx->addresses( ).m_ret_insert_into_tree )
			return orig_list_leaves_in_box( ecx, edx, mins, maxs, list, max );

		struct renderable_info_t {
			valve::c_renderable*	m_renderable{};
			std::uintptr_t			m_alpha_property{};
			int						m_enum_count{};
			int						m_render_frame{};
			std::uint16_t			m_first_shadow{};
			std::uint16_t			m_leaf_list{};
			short					m_area{};
			std::uint16_t			m_flags0{};
			std::uint16_t			m_flags1{};
			vec3_t					m_bloated_abs_min{};
			vec3_t					m_bloated_abs_max{};
			vec3_t					m_abs_min{};
			vec3_t					m_abs_max{};
			char					pad0[ 4u ]{};
		};

		const auto info = *reinterpret_cast< renderable_info_t** >(
			reinterpret_cast< std::uintptr_t >( _AddressOfReturnAddress( ) ) + 0x14u
		);
		if ( !info
			|| !info->m_renderable )
			return orig_list_leaves_in_box( ecx, edx, mins, maxs, list, max );

		const auto entity = info->m_renderable->get_client_unknown( )->get_entity( );
		if ( !entity
			|| !entity->is_player( ) )
			return orig_list_leaves_in_box( ecx, edx, mins, maxs, list, max );

		info->m_flags0 &= ~0x100;
		info->m_flags1 |= 0xC0;

		return orig_list_leaves_in_box(
			ecx, edx,
			{ -16384.f, -16384.f, -16384.f },
			{ 16384.f, 16384.f, 16384.f },
			list, max
		);
	}

	bool __fastcall override_cfg(
		valve::c_mat_system* const ecx, const std::uintptr_t edx,
		valve::mat_sys_cfg_t* const cfg, const bool update
	) {
		if ( hacks::g_visuals->cfg( ).m_effects.m_brightness_adjustment == 1 )
			cfg->m_fullbright = true;

		return orig_override_cfg( ecx, edx, cfg, update );
	}

	bool __fastcall fog_enabled( const std::uintptr_t ecx, const std::uintptr_t edx ) {
		if ( hacks::g_visuals->cfg( ).m_effects.m_remove_fog )
			return false;

		return orig_fog_enabled( ecx, edx );
	}

	void __fastcall override_view(
		const std::uintptr_t ecx, const std::uintptr_t edx, valve::view_setup_t* const setup
	) {
		hacks::g_visuals->on_override_view( setup );

		orig_override_view( ecx, edx, setup );
	}

	int __fastcall do_post_screen_space_effects(
		const std::uintptr_t ecx, const std::uintptr_t edx, valve::view_setup_t* const setup
	) {
		hacks::g_visuals->on_post_screen_effects( );

		return orig_do_post_screen_space_effects( ecx, edx, setup );
	}

	int __fastcall weapon_debug_spread_show_get_int( valve::cvar_t* const ecx, const std::uintptr_t edx ) {
		if ( hacks::g_visuals->cfg( ).m_other.m_crosshair 
			&& *reinterpret_cast< std::uintptr_t* >( _AddressOfReturnAddress( ) ) == g_ctx->addresses( ).m_crosshair_ret
			&& valve::g_local_player && !valve::g_local_player->scoped( ) )
			return 3;

		return orig_weapon_debug_spread_show_get_int( ecx, edx );
	}

	void __fastcall calc_view(
		valve::c_player* const ecx, const std::uintptr_t edx,
		vec3_t& origin, qangle_t& angles, float& z_near, float& z_far, float& fov
	) {
		if ( ecx != valve::g_local_player )
			return orig_calc_view( ecx, edx, origin, angles, z_near, z_far, fov );

		hacks::g_visuals->on_calc_view( ecx, edx, origin, angles, z_near, z_far, fov );
	}

	qangle_t* __fastcall get_eye_angles( valve::c_player* const ecx, const std::uintptr_t edx ) {
		if ( ecx != valve::g_local_player
			|| *reinterpret_cast< std::uintptr_t* >( _AddressOfReturnAddress( ) ) != g_ctx->addresses( ).m_ret_to_eye_pos_and_vectors )
			return orig_get_eye_angles( ecx, edx );

		return &hacks::g_eng_pred->local_data( ).at( g_ctx->last_sent_cmd_number( ) % 150 ).m_user_cmd.m_view_angles;
	}

	bool __fastcall is_paused( const std::uintptr_t ecx, const std::uintptr_t edx ) {
		if ( *reinterpret_cast< std::uintptr_t* >( _AddressOfReturnAddress( ) ) == g_ctx->addresses( ).m_ret_to_extrapolation )
			return true;

		return orig_is_paused( ecx, edx );
	}

	void event_listener_t::fire_game_event( valve::game_event_t* const event ) {
		hacks::g_shots->on_new_event( event );
	}
}
