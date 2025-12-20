#include <std_include.hpp>

#include "config.hpp"
#include "dvars.hpp"

#include "settings/overlay/overlay.hpp"
#include "settings/settings.hpp"
#include "settings/types/bool.hpp"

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
			static settings::Category* general_category = new settings::Category("General");
			settings::register_category(general_category);

			// toggle for watermark
			{
				static settings::Setting* draw_watermark = new settings::BoolSetting(
					"Draw Watermark",
					"Toggle for drawing the top right watermark.",
					dvars::cg_drawPluginWatermark
				);
				settings::register_setting(general_category, draw_watermark);
			}

			register_timer_settings();
		}
	}

	void load()
	{

	}

	void save()
	{

	}

	class component final : public component_interface
	{
	public:
		void on_startup() override
		{
			register_settings();
			load();
			overlay::init();
		}

		void on_shutdown() override
		{
			save();
		}
	};
}

REGISTER_COMPONENT(config::component)
