#include <std_include.hpp>

#include "config.hpp"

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
				static game::dvar_s* cg_drawPluginWatermark = game::RegisterDvarBool(
					"cg_drawPluginWatermark",
					true,
					game::DVAR_ARCHIVE,
					"Draw plugin's watermark?"
				);
				static settings::Setting* draw_watermark = new settings::BoolSetting(
					"Draw Watermark",
					"Toggle for drawing the top right watermark.",
					cg_drawPluginWatermark
				);
				settings::register_setting(general_category, draw_watermark);
			}

			register_timer_settings();
		}

#ifdef CT5_DEBUG
		void register_tests()
		{
			static settings::Category* test_category = new settings::Category("Test Category");
			settings::register_category(test_category);

			static game::dvar_s* cg_testVar = game::RegisterDvarBool(
				"cg_testVar",
				true,
				game::DVAR_NOFLAG,
				"Just a test."
			);
			static settings::Setting* test_setting = new settings::BoolSetting(
				"Test Setting",
				"Just a test.",
				cg_testVar
			);
			settings::register_setting(test_category, test_setting);
		}
#endif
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
#ifdef CT5_DEBUG
			register_tests();
#endif

			register_settings();
			load();
			overlay::init();
		}

		void on_shutdown() override
		{
			save();
		}

		component_priority priority() const override
		{
			return component_priority::high;
		}
	};
}

REGISTER_COMPONENT(config::component)
