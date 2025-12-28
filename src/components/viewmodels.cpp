#include <std_include.hpp>

#include <utils/hook.hpp>

namespace viewmodels
{
	utils::hook::detour g_modelindex_hook;
	game::dvar_s* pl_viewModelOverride;

	namespace
	{
		const char* get_model_name(const char* name)
		{
			// for testing
			if (std::strcmp(name, "viewmodel_zom_gellar_arms") == 0)
			{
				plugin::pluto()->logging()->info("Overriding gellar hands with trejo");
				return "viewmodel_zom_trejo_arms";
			}

			return name;
		}

		int set_viewmodel_g_modelindex_stub(const char* name)
		{
			const char* overridden = get_model_name(name);
			return g_modelindex_hook.invoke<int>(overridden);
		}
	}

	class component final : public component_interface
	{
	public:
		void on_startup() override
		{
			pl_viewModelOverride = game::Dvar_RegisterInt("pl_viewModelOverride", 0, 0, 3, game::DVAR_ARCHIVE, "");
			g_modelindex_hook.create(game::G_ModelIndex, set_viewmodel_g_modelindex_stub);
		}
	};
}

REGISTER_COMPONENT(viewmodels::component)
