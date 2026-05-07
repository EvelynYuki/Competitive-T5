#include <std_include.hpp>

#include "overlay.hpp"

namespace config
{
	utils::hook::detour in_mouse_event_hook;

	namespace
	{
#ifdef DEBUG
		void register_debug_settings()
		{
			static auto* debug_category = new settings::Category("Debug");
			settings::register_category(debug_category);

			// toggle
			{
				game::Dvar_RegisterBool("pl_toggleTest", true, game::DVAR_NOFLAG, "");
				static auto* toggle = new settings::Toggle("Toggle", "", "pl_toggleTest");
				settings::register_setting(toggle, debug_category);
			}

			// choice
			{
				game::Dvar_RegisterString("pl_choiceTest", "Option 1", game::DVAR_NOFLAG, "");
				static auto* choice = new settings::Choice(
					"Choice",
					"",
					{ "Option 1", "Option 2", "Option 3" },
					"pl_choiceTest"
				);
				settings::register_setting(choice, debug_category);
			}

			// slider
			{
				game::Dvar_RegisterInt(
					"pl_sliderTest",
					1,
					0,
					100,
					game::DVAR_NOFLAG,
					""
				);
				static auto* slider = new settings::PreciseSlider("Slider", "", "pl_sliderTest");
				settings::register_setting(slider, debug_category);
			}

			// precise slider
			{
				game::Dvar_RegisterFloat(
					"pl_preciseSliderTest",
					0.5f,
					0.0f,
					1.0f,
					game::DVAR_NOFLAG,
					""
				);
				static auto* precise_slider = new settings::PreciseSlider("Precise Slider", "", "pl_preciseSliderTest");
				settings::register_setting(precise_slider, debug_category);
			}

			// color
			{
				game::Dvar_RegisterColor(
					"pl_colorTest",
					1.0f,
					1.0f,
					1.0f,
					1.0f,
					game::DVAR_NOFLAG,
					""
				);
				static auto* color = new settings::Color("Color", "", "pl_colorTest");
				settings::register_setting(color, debug_category);
			}

			// separator
			{
				static auto* separator = new settings::Separator("Separator");
				settings::register_setting(separator, debug_category);
			}

			// button
			{
				static int count = 0;
				static auto* button = new settings::Button("Button", "", []
				{
					LOG_INFO("count: {}", ++count);
				});
				settings::register_setting(button, debug_category);
			}
		}
#endif

		void in_mouse_event_stub(int mstate)
		{
			if (overlay::open)
			{
				return;
			}

			in_mouse_event_hook.invoke(mstate);
		}
	}

	class component final : public component_interface
	{
	public:
		void on_startup() override
		{
			in_mouse_event_hook.create(game::IN_MouseEvent, in_mouse_event_stub);

			// debugging options always come last
#ifdef DEBUG
			register_debug_settings();
#endif
		}

		void on_post_startup() override
		{
			overlay::init();
		}
	};
}

REGISTER_COMPONENT(config::component)
