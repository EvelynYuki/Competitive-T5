#include <std_include.hpp>

#include "config.hpp"
#include "dvars.hpp"
#include "characters.hpp"

#include "game_timer.hpp"
#include "round_timer.hpp"

#include "settings/overlay/overlay.hpp"

namespace config
{
	namespace
	{
		void register_gameplay()
		{
			static auto* gameplay = new settings::Category("Gameplay");
			settings::register_category(gameplay);

			// dead ops arcade movement toggle
			{
				static auto* fixed_backspeed = new settings::Toggle(
					"Fixed Backspeed",
					"On the console versions of the game, your left right and backwards movement speed is the same."
					"\nHowever on PC, this is not the case unless you load up Dead Ops Arcade first."
					"\n\nThis option allows you to automatically set the backspeed values to match console.",
					dvars::pl_fixedBackspeed
				);
				settings::register_setting(fixed_backspeed, gameplay);
			}

			// knife lunge toggle
			{
				static auto* knife_lunge = new settings::Toggle(
					"Enable Knife Lunge",
					"On PC, when plugging in a controller, lunging into enemies when knifing is disabled."
					"\n\nThis option allows anyone to do it, as not everyone has a controller.",
					dvars::pl_enableKnifeLunge
				);
				settings::register_setting(knife_lunge, gameplay);
			}

			// mule kick toggle
			{
#ifdef STEAM
				static auto* mule_kick = new settings::Toggle(
					"Enable Mule Kick",
					"When you are play Black Ops in offline mode, it will not have Mule Kick on any map except Moon."
					"\nThis option allows you to do that without having to run in offline mode."
					"\n\nNOTE: This requires a map restart to take effect.",
					dvars::pl_enableMuleKick
				);
#else
				static auto* mule_kick = new settings::Toggle(
					"Enable Mule Kick",
					"When you are play Black Ops in offline mode, it will not have mule kick on any map except Moon."
					"\nSince Plutonium does not have an \"offline mode\" natively, this option restores that behavior."
					"\n\nNOTE: This requires a map restart to take effect.",
					dvars::pl_enableMuleKick
				);
#endif

				settings::register_setting(mule_kick, gameplay);
			}
		}

		void register_general()
		{
			// general
			static auto* general = new settings::Category("General");
			settings::register_category(general);

			// watermark toggle
			// really no description for this
			{
				static auto* draw_watermark = new settings::Toggle(
					"Draw Watermark", "",
					dvars::pl_drawWatermark
				);
				settings::register_setting(draw_watermark, general);
			}

			// pause blur toggle
			{
				static auto* pause_blur = new settings::Toggle(
					"Enable Pause Blur",
					"When you pause the game, there will be a blur in the background."
					"\n\nThis option allows you to turn that off to save performance.",
					dvars::pl_enablePauseBlur
				);
				settings::register_setting(pause_blur, general);
			}

			// character override
			{
				static auto* character_override = new settings::Choice(
					"Character Override",
					"Allows you to pick your character."
					"\n\nNOTE: Requires a map restart to take full effect.",
					{
						"None",
						"Dempsey - JFK - Sarah Gellar",
						"Nikolai - McNamara - Robert Englund",
						"Takeo - Nixon - Danny Trejo",
						"Richtofen - Castro - Michael Rooker"
					},
					characters::pl_characterOverride,
					300.0f // this needs to be wide
				);
				settings::register_setting(character_override, general);
			}
		}

		void register_settings()
		{
			register_general();
			register_gameplay();
		}

#ifdef CT5_DEBUG
		void register_debug_settings()
		{
			static auto* debug_category = new settings::Category("Debug");
			settings::register_category(debug_category);

			// toggle
			{
				static auto* pl_toggleTest = game::Dvar_RegisterBool("pl_toggleTest", true, game::DVAR_NOFLAG, "");
				static auto* toggle = new settings::Toggle("Toggle", "", pl_toggleTest);
				settings::register_setting(toggle, debug_category);
			}

			// choice
			{
				static auto* pl_choiceTest = game::Dvar_RegisterString("pl_choiceTest", "Option 1", game::DVAR_NOFLAG, "");
				static auto* choice = new settings::Choice(
					"Choice",
					"",
					{ "Option 1", "Option 2", "Option 3" },
					pl_choiceTest
				);
				settings::register_setting(choice, debug_category);
			}

			// slider
			{
				static auto* pl_sliderTest = game::Dvar_RegisterFloat(
					"pl_sliderTest",
					0.5f,
					0.0f,
					1.0f,
					game::DVAR_NOFLAG,
					""
				);
				static auto* slider = new settings::Slider("Slider", "", pl_sliderTest);
				settings::register_setting(slider, debug_category);
			}

			// color
			{
				static auto* pl_colorTest = game::Dvar_RegisterColor(
					"pl_colorTest",
					1.0f,
					1.0f,
					1.0f,
					1.0f,
					game::DVAR_NOFLAG,
					""
				);

				static auto* color = new settings::Color("Color", "", pl_colorTest);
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
				static auto* button = new settings::Button("Button", "", []() -> void
				{
					const auto msg = std::format("count: {}", ++count);
					plugin::pluto()->logging()->info(msg);
				});
				settings::register_setting(button, debug_category);
			}
		}
#endif
	}

	class component final : public component_interface
	{
	public:
		void on_startup() override
		{
			register_settings();

			game_timer::register_settings();
			round_timer::register_settings();

			// debugging options always come last
#ifdef CT5_DEBUG
			register_debug_settings();
#endif

			// be sure to init the overlay after settings
			overlay::init();
		}
	};
}

REGISTER_COMPONENT(config::component)
