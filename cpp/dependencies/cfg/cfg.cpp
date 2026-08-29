#include "../../../inc.hpp"

namespace sdk {
	void c_cfg::save( const std::string_view name ) const {
		const auto path = std::filesystem::path{ ENCSTR( SDK_CFG_ID_OBJECT ) } /= name;

		/* create directory if its not exists */
		std::filesystem::create_directory( ENCSTR( SDK_CFG_ID_OBJECT ) );

		nlohmann::json json{};

		/* use a new object to verify our cfg on the load */
		auto& object = json[ ENCSTR( SDK_CFG_ID_OBJECT ) ];

		for ( const auto& var : m_vars )
			var->save( object );

		auto str = json.dump( );

		/* encrypt our cfg so the user wouldn't know tf stored in it */
		for ( auto& chr : str )
			/* there is no need of more complex algorithms, basic xor would be enough */
			chr ^= k_byte_xor;

		if ( std::ofstream file{ path, std::ios::out | std::ios::trunc } )
			file << str;
	}

	

	void c_cfg::load( const std::string_view name ) {
		const auto path = std::filesystem::path{ ENCSTR( SDK_CFG_ID_OBJECT ) } /= name;

		/* create directory if its not exists */
		std::filesystem::create_directory( ENCSTR( SDK_CFG_ID_OBJECT ) );

		std::string str{};
		if ( std::ifstream file{ path, std::ios::in } )
			file >> str;
		else
			return;

		if ( str.empty( ) )
			return;

		/* decrypt cfg */
		for ( auto& chr : str )
			chr ^= k_byte_xor;

		const auto json = nlohmann::json::parse( str );
		if ( !json.is_object( ) )
			return;

		/* verify cfg file via trying to find our identity object */
		const auto object = json.find( ENCSTR( SDK_CFG_ID_OBJECT ) );
		if ( object == json.end( ) )
			return;

		const auto& value = object.value( );

		for ( auto& var : m_vars )
			var->load( value );
	}

	void c_cfg::config_list(const std::string_view name) const
	{
		/*std::filesystem::create_directory(ENCSTR(SDK_CFG_ID_OBJECT));
		if (is_open())
		{
			while (getline(in, cfg::line))
			{
				if (cfg::line.find(cfg::search_cfg) != std::string::npos && ImGui::config_selector(cfg::line.c_str(), ImVec2(ImGui::GetContentRegionMax().x - ImGui::GetStyle().WindowPadding.x, 35))) {

					cleaning();
					memset(&cfg::name_cfg[0], 0, sizeof(cfg::name_cfg));

					char* myChar = new char(cfg::line.length());
					for (int i = 0; i < cfg::line.length(); ++i) {
						cfg::add_cfg[i] = cfg::line[i];
						cfg::name_cfg[i] = cfg::line[i];
					}
				};
			}
		}*/
	}


}