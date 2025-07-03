#include <std_include.hpp>

#include "loader/component_loader.hpp"
#include "components/scheduler.hpp"
#include "ff_checksum.hpp"
#include <utils/string.hpp>

// splice prevention
namespace game_identifier
{
	std::string unique_id = "";
	std::string map_load_time = "";
	bool map_loaded = false;
	bool draw_cheats = false;

	namespace
	{
		__int64 get_unix_timestamp()
		{
			const auto now = std::chrono::system_clock::now();
			const auto time = std::chrono::time_point_cast<std::chrono::seconds>(now).time_since_epoch();
			return time.count();
		}

		// xxxxxxxx-xxxxx-xxxxxxxx
		std::string generate_unique_id()
		{
			std::random_device rd;
			std::mt19937 gen(rd());
			std::uniform_int_distribution<uint32_t> dist32(0, 0xFFFFFFFF); // 32 bits for 8 hex digits
			// std::uniform_int_distribution<uint32_t> dist20(0, 0xFFFFF); // 20 bits for 5 hex digits

			// generate the parts
			uint32_t part1 = dist32(gen); // 8
			// uint32_t part2 = dist20(gen); // 5 hex digits
			uint32_t part3 = dist32(gen); // 8

			// write it to a stream and set it
			std::ostringstream oss;
			oss << std::hex << std::setfill('0')
				<< std::setw(8) << part1 << "-"
				// << std::setw(5) << part2 << "-"
				<< std::setw(8) << part3;

			return utils::string::to_upper(oss.str());
		}

		void refresh_identifier()
		{
			unique_id = generate_unique_id();
			map_load_time = std::to_string(get_unix_timestamp());
		}

		void check_for_cheats()
		{
			// set cheats identifier
			if (game::GetDvarInt("sv_cheats") == 1)
			{
				draw_cheats = true;
			}
		}

		void draw_identifier()
		{
			// dont draw if the dvar is off
			if (game::GetDvarInt("cg_drawIdentifier") == 0)
			{
				return;
			}

			game::Font_s* font = game::fonts::smallFont;
			if (!font)
			{
				return;
			}

			const std::string identifier = ff_checksum::list_checksum
				+ "-"
				+ map_load_time
				+ "-"
				+ unique_id
				+ "-"
				+ std::to_string(get_unix_timestamp());

			const char* text = identifier.c_str();
			constexpr float scale = 0.75f;
			const int text_width = game::R_TextWidth(text, std::numeric_limits<int>::max(), font);
			const float x = *game::WindowWidth - text_width * scale - 5;
			const float y = game::R_TextHeight(font) - 5;
			constexpr float color[4] = { 1.0f, 1.0f, 1.0f, 0.3f };

			game::draw_text(text, font, x, y, scale, color, true);
		}

		void draw_cheats_indicator()
		{
			if (!draw_cheats)
			{
				return;
			}

			game::Font_s* font = game::fonts::smallFont;
			if (!font)
			{
				return;
			}

			const float x = game::R_TextWidth(T5M_WATERMARK_SHORT, 7, font) - 5;
			const float y = game::R_TextHeight(font) + 2;
			constexpr float scale = 0.90f;
			constexpr float color[4] = { 1.0f, 1.0f, 0.0f, 0.3f };
			game::draw_text("*", font, x, y, scale, color, true);
		}
	}

	class component final : public client_component
	{
	public:
		void pre_load() override
		{
			refresh_identifier(); // pre-generate identifier

			scheduler::loop(check_for_cheats, scheduler::async);
			scheduler::loop(draw_identifier, scheduler::renderer);
			scheduler::loop(draw_cheats_indicator, scheduler::renderer);
		}

		void level_restart() override
		{
			refresh_identifier();
		}
	};
}

REGISTER_COMPONENT(game_identifier::component)