#include <std_include.hpp>

#include "general.hpp"
#include "dvars.hpp"
#include "characters.hpp"

namespace general
{
	namespace
	{
		void register_syncs()
		{

		}
	}

	void register_settings()
	{
		// general
		static auto* general = new settings::Category("General");
		settings::register_category(general);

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

	class component final : public component_interface
	{
	public:
		void on_startup() override
		{
			register_syncs();
		}
	};
}

REGISTER_COMPONENT(general::component)
