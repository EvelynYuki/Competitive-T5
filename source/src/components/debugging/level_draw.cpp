#include <std_include.hpp>

#include "components/callbacks.hpp"

#include <utils/hook.hpp>

#ifdef DEBUG
namespace components::debugging::level_draw
{
	static std::unordered_map<std::string, std::string> variable_values{};

	namespace
	{
		float draw_line(const std::string& text, float x, float y)
		{
			const auto scale = 0.75f;
			const auto line_spacing = 13.0f * scale;
			const float color[4] = { 1.0f, 1.0f, 1.0f, 0.9f };
			auto* scr_place_full = reinterpret_cast<game::structs::ScreenPlacement*>(0xC78E18);
			game::funcs::CG_DrawDevString(scr_place_full, x, y, scale, scale, text.c_str(), color, 6, game::drawing::smallDevFont);
			return line_spacing;
		}

		void draw_level_values()
		{
			constexpr auto bounds = 50;
			auto y = bounds;

			for (const auto& value_pair : variable_values)
			{
				const auto text = std::format("{}: {}", value_pair.first, value_pair.second);
				y += draw_line(text.c_str(), bounds, y);
			}
		}

		void update_level_values()
		{
			// must be a string readable value
			// array values should be separated by a comma
			// floats and doubles should be formatted as x.xx

			for (const auto& value_pair : variable_values)
			{
				const auto& name = value_pair.first;
				const auto& value = value_pair.second;
			}
		}

		void level_draw_f()
		{
			const auto args = game::command::args();
			if (args.size() != 2)
			{
				LOG_ERROR("USAGE: level_draw <add/remove> <variable name>");
				return;
			}

			const auto& mode = args.at(0);
			if (mode != "add" && mode != "remove")
			{
				LOG_ERROR("{} is not a valid mode.", mode);
				return;
			}

			const auto& name = args.at(1);
			if (mode == "add")
			{
				variable_values.insert(std::move(name), {});
			}
			else if (mode == "remove")
			{
				variable_values.erase(name);
			}
		}
	}

	class component final : public component_interface
	{
	public:
		void on_startup() override
		{
			game::command::add("level_draw", level_draw_f);
			callbacks::on_frame(update_level_values);
			callbacks::on_draw(draw_level_values);
		}
	};
}

REGISTER_COMPONENT(components::debugging::level_draw::component)
#endif
