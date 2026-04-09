#include <std_include.hpp>

#ifndef CT5_LITE
#include "dvar_sync.hpp"
#endif

#include "renderer.hpp"

#include <utils/string.hpp>
#include <utils/hook.hpp>
#include <utils/timer.hpp>

namespace dvars
{
	utils::hook::detour dvar_set_variant_hook;

	namespace
	{
		utils::timer::Timer warning_timer;
		constexpr auto warning_time = 5s;
		bool show_warning = false;

		void show_warning_text()
		{
			if (show_warning)
			{
				return;
			}

			show_warning = true;
			warning_timer.start();
		}

		void draw_warning()
		{
			const auto timer_up = warning_timer.elapsed() > warning_time;
			if (timer_up)
			{
				warning_timer.stop();
				warning_timer.reset();
				show_warning = false;
			}

			if (!show_warning)
			{
				return;
			}

			auto* font = game::rendering::bigFont;
			if (!font)
			{
				return;
			}

			constexpr auto* text = "Wait a few seconds before enabling cheats.";
			constexpr auto scale = 1.0f;
			constexpr float color[4] = { 1.0f, 1.0f, 1.0f, 1.0f };
			game::rendering::text(text, font, 0.0f, -35.0f, scale, color, true, true);
		}

		void dvar_set_variant_stub(game::dvar_s* dvar, game::DvarValue value, game::DvarSetSource source)
		{
			const auto is_cheats = std::strcmp(dvar->name, "sv_cheats") == 0;

#ifndef CT5_LITE
			const auto is_fov = dvar == game::cg_fov || dvar == game::cg_fovScale;
			const auto invalid_source = source != game::DVAR_SOURCE_EXTERNAL && source != game::DVAR_SOURCE_CT5;

			// prevent ziplines and other stuff setting the fov
			if (is_fov && invalid_source)
			{
				return;
			}
#endif

			// prevent false positives for sv_cheats
			const auto save_time = 5000;
			const auto level_ms = (static_cast<int64_t>(*game::G_LevelTime) * 500000LL) / 10000;
			const auto not_time_yet = level_ms < save_time;
			if (is_cheats && not_time_yet && value.enabled)
			{
				show_warning_text();
				return;
			}

			dvar_set_variant_hook.invoke(dvar, value, source);
		}
	}

	class component final : public component_interface
	{
	public:
		void on_startup() override
		{
			dvar_set_variant_hook.create(game::Dvar_SetVariant, dvar_set_variant_stub);

			renderer::add(draw_warning);

#ifndef CT5_LITE
			dvar_sync::init();
#endif
		}

		component_priority priority() const override
		{
			return component_priority::high;
		}
	};
}

REGISTER_COMPONENT(dvars::component)
