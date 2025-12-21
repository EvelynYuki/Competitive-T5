#include <std_include.hpp>

#include "config.hpp"
#include "dvars.hpp"

#include "settings/overlay/overlay.hpp"
#include "settings/settings.hpp"

#include "settings/types/toggle.hpp"
#include "settings/types/combo.hpp"
#include "settings/types/slider.hpp"
#include "settings/types/button.hpp"
#include "settings/types/label.hpp"

namespace config
{
	namespace
	{
		void register_timer_settings()
		{
			// game timer
			{

			}

			// round timer
			{

			}
		}

		void register_settings()
		{
			static auto* general_category = new settings::Category("General");
			settings::register_category(general_category);

			// toggle for watermark
			{
				static auto* draw_watermark = new settings::Toggle(
					"Draw Watermark",
					"Draw the top right watermark?",
					dvars::pl_drawWatermark
				);
				settings::register_setting(general_category, draw_watermark);
			}

			register_timer_settings();
		}

#ifdef CT5_DEBUG
		void register_debug_settings()
		{
			static auto* debug_category = new settings::Category("Debug");
			settings::register_category(debug_category);

			// toggle
			{
				static auto* pl_toggleTest = game::RegisterDvarBool("pl_toggleTest", true, game::DVAR_NOFLAG, "");
				static auto* toggle = new settings::Toggle("Toggle Setting", "", pl_toggleTest);
				settings::register_setting(debug_category, toggle);
			}

			// combo
			{
				static auto* pl_comboTest = game::RegisterDvarString("pl_comboTest", "Option 1", game::DVAR_NOFLAG, "");
				static auto* combo = new settings::Combo(
					"Combo Setting",
					"",
					{ "Option 1", "Option 2", "Option 3" },
					pl_comboTest
				);
				settings::register_setting(debug_category, combo);
			}

			// slider
			{
				static auto* pl_sliderTest = game::RegisterDvarFloat(
					"pl_sliderTest",
					0.5f,
					0.0f,
					1.0f,
					game::DVAR_NOFLAG,
					""
				);
				static auto* slider = new settings::Slider("Slider Setting", "", pl_sliderTest);
				settings::register_setting(debug_category, slider);
			}

			// button
			{
				static int count = 0;
				static auto* button = new settings::Button("Button", "", []() -> void
				{
					const auto msg = std::format("count: {}", count++);
					plugin::pluto()->logging()->info(msg);
				});
				settings::register_setting(debug_category, button);
			}

			// label
			{
				static auto* label = new settings::Label("Label");
				settings::register_setting(debug_category, label);
			}
		}
#endif
	}

	class component final : public component_interface
	{
	public:
		void on_startup() override
		{
#ifdef CT5_DEBUG
			register_debug_settings();
#endif

			register_settings();
			overlay::init();
		}
	};
}

REGISTER_COMPONENT(config::component)
