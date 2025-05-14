#include <std_include.hpp>
#include "loader/component_loader.hpp"

#include "components/scheduler.hpp"

#include <utils/string.hpp>

// splice prevention
namespace game_identifier
{
	bool map_loaded = false;

	std::string unique_id = "";
	std::string map_load_time = "";

	bool draw_cheats = false;

	namespace
	{
		__int64 get_unix_timestamp()
		{
			auto now = std::chrono::system_clock::now();
			auto time = std::chrono::time_point_cast<std::chrono::seconds>(now).time_since_epoch();
			return time.count();
		}

		// xxxxxxxx-xxxxx-xxxxxxxx
		std::string generate_unique_id()
		{
			std::random_device rd;
			std::mt19937 gen(rd());
			std::uniform_int_distribution<uint32_t> dist32(0, 0xFFFFFFFF); // 32 bits for 8 hex digits
			std::uniform_int_distribution<uint32_t> dist20(0, 0xFFFFF); // 20 bits for 5 hex digits

			// generate the parts
			uint32_t part1 = dist32(gen); // 8
			uint32_t part2 = dist20(gen); // 5 hex digits
			uint32_t part3 = dist32(gen); // 8

			// write it to a stream and set it
			std::ostringstream oss;
			oss << std::hex << std::setfill('0')
				<< std::setw(8) << part1 << "-"
				<< std::setw(5) << part2 << "-"
				<< std::setw(8) << part3;

			return utils::string::to_upper(oss.str());
		}

		void refresh_identifier()
		{
			unique_id = generate_unique_id();
			map_load_time = std::to_string(get_unix_timestamp());
		}

		void update_identifier()
		{
			// current level time
			int ticks = *game::G_LevelTime;

			// check for level time changes
			if (ticks == 0)
			{
				if (map_loaded)
				{
					map_loaded = false;
				}

				// reset cheats identifier
				if (draw_cheats && game::Dvar_GetInt("sv_cheats") == 0)
				{
					draw_cheats = false;
				}
			}
			else if (!map_loaded)
			{
				map_loaded = true;
				refresh_identifier();
			}
			// set cheats identifier
			else if (game::Dvar_GetInt("sv_cheats") == 1)
			{
				draw_cheats = true;
			}
		}

		void draw_identifier()
		{
			// dont draw if the dvar is off
			if (game::Dvar_GetInt("cg_drawIdentifier") == 0)
			{
				return;
			}

			std::string identifier = map_load_time
				+ "-"
				+ unique_id
				+ "-"
				+ std::to_string(get_unix_timestamp());

			const float x = *game::WindowWidth - 100;
			const float y = 32.0f;
			float scale = 0.70f;
			float color[4] = { 1.0f, 1.0f, 1.0f, 0.3f };
			game::draw_centered_text(identifier.c_str(), "fonts/smallfont", x, y, scale, color, true);
		}

		void draw_cheats_identifier()
		{
			if (!draw_cheats)
			{
				return;
			}

			// only draw this in the pause menu
			/*if (*game::GamePaused != 4)
			{
				return;
			}*/

			const float x = 100.0f;
			const float y = 55.0f;
			float scale = 1.0f;
			float color[4] = { 1.0f, 1.0f, 0.0f, 1.0f };
			game::draw_text("*", "fonts/smallfont", x, y, scale, color, true);
		}
	}

	class component final : public client_component
	{
	public:
		void post_unpack() override
		{
			refresh_identifier(); // just to have information there

			scheduler::loop(update_identifier, scheduler::async);
			scheduler::loop(draw_identifier, scheduler::renderer);
			scheduler::loop(draw_cheats_identifier, scheduler::renderer);
		}
	};
}

REGISTER_COMPONENT(game_identifier::component)