#include <std_include.hpp>

#include "characters.hpp"

namespace components::characters
{
	const character_data_t* cached_character = nullptr;

	utils::hook::detour g_modelindex_hook;
	utils::hook::detour snd_find_alias_id_hook;

	static std::vector<const char*> ultimis_maps = {
		"zombie_theater",
		"zombie_pentagon",
		"zombie_cosmodrome",
		"zombie_temple",
		"zombie_moon",
		"zombie_cod5_prototype",
		"zombie_cod5_asylum",
		"zombie_cod5_sumpf",
		"zombie_cod5_factory"
	};

	static std::vector<character_data_t> characters = {
		{ "Dempsey",			"viewmodel_usa_pow_arms",				"vox_plr_0_",		ultimis_maps },
		{ "Nikolai",			"viewmodel_rus_prisoner_arms",			"vox_plr_1_",		ultimis_maps },
		{ "Takeo",				"viewmodel_vtn_nva_standard_arms",		"vox_plr_2_",		ultimis_maps },
		{ "Richtofen",			"viewmodel_usa_hazmat_arms",			"vox_plr_3_",		ultimis_maps },

		// Five
		{ "JFK",				"viewmodel_usa_pow_arms",				"vox_plr_0_",		{ "zombie_pentagon" } },
		{ "McNamara",			"viewmodel_usa_pow_arms",				"vox_plr_1_",		{ "zombie_pentagon" } },
		{ "Nixon",				"viewmodel_usa_pow_arms",				"vox_plr_2_",		{ "zombie_pentagon" } },
		{ "Castro",				"viewmodel_usa_pow_arms",				"vox_plr_3_",		{ "zombie_pentagon" } },

		// COTD
		{ "Sarah Gellar",		"viewmodel_zom_gellar_arms",			"vox_plr_0_",		{ "zombie_coast" } },
		{ "Robert Englund",		"viewmodel_zom_englund_arms",			"vox_plr_1_",		{ "zombie_coast" } },
		{ "Danny Trejo",		"viewmodel_zom_trejo_arms",				"vox_plr_2_",		{ "zombie_coast" } },
		{ "Michael Rooker",		"viewmodel_zom_rooker_arms",			"vox_plr_3_",		{ "zombie_coast" } }
	};

	static std::vector<character_group_t> character_groups = {
		// white player
		{
			"Dempsey - JFK - Sarah Gellar",
			{
				"Dempsey",
				"JFK",
				"Sarah Gellar"
			}
		},

		// blue player
		{
			"Nikolai - McNamara - Robert Englund",
			{
				"Nikolai",
				"McNamara",
				"Robert Englund"
			}
		},

		// yellow player
		{
			"Takeo - Nixon - Danny Trejo",
			{
				"Takeo",
				"Nixon",
				"Danny Trejo"
			}
		},

		// green player
		{
			"Richtofen - Castro - Michael Rooker",
			{
				"Richtofen",
				"Castro",
				"Michael Rooker"
			}
		}
	};

	namespace
	{
		bool is_character_valid_on_map(const character_data_t& c, const std::string& map)
		{
			if (!c.maps.empty())
			{
				return std::find(c.maps.begin(), c.maps.end(), map) != c.maps.end();
			}

			for (const auto& other : characters)
			{
				if (!other.maps.empty())
				{
					if (std::find(other.maps.begin(), other.maps.end(), map) != other.maps.end())
					{
						return false;
					}
				}
			}

			return true;
		}

		const character_data_t* get_character_data()
		{
			const auto override_name = game::get_dvar_string("pl_characterOverride");
			const auto map_name = game::get_map_name();

			// the character group is how we find the data for each one
			const character_group_t* group = nullptr;
			for (auto& cg : character_groups)
			{
				if (std::strcmp(cg.option_name, override_name.c_str()) == 0)
				{
					group = &cg;
					break;
				}
			}

			// no group found, return nullptr so it defaults to vanilla
			if (!group)
			{
				return nullptr;
			}

			// locate the specific character based on the option name
			// they are combined into 3 characters per option, since its easier due to how t5 sets them
			const character_data_t* character = nullptr;
			for (const auto& name : group->character_names)
			{
				for (const auto& c : characters)
				{
					// character name does not match
					if (std::strcmp(c.name, name) != 0)
					{
						continue;
					}

					// character is not on the current map
					if (!is_character_valid_on_map(c, map_name))
					{
						continue;
					}

					character = &c;
					break;
				}

				if (character)
				{
					break;
				}
			}

			// no character found, return nullptr so it defaults to vanilla
			if (!character)
			{
				return nullptr;
			}

			return character;
		}

		bool is_character_vox(const char* alias_name)
		{
			for (const auto& c : characters)
			{
				if (std::strncmp(alias_name, c.voice_prefix, std::strlen(c.voice_prefix)) == 0)
				{
					return true;
				}
			}

			return false;
		}

		bool is_character_viewmodel(const std::string& model_name)
		{
			// don't set on five
			const auto mapname = game::get_map_name();
			if (mapname == "zombie_pentagon")
			{
				return false;
			}

			// ziplines set this
			if (model_name == "viewmodel_hands_no_model")
			{
				return false;
			}

			for (const auto& c : characters)
			{
				std::string c_model = c.model;

				if (model_name == c_model)
				{
					return true;
				}
			}

			return false;
		}

		const char* get_override_model(const char* model_name)
		{
			const auto* character = cached_character;

			if (!character)
			{
				return model_name;
			}

			return character->model;
		}

		int g_modelindex_stub(const char* model_name)
		{
			// don't set characters on coop
			if (game::is_coop())
			{
				return g_modelindex_hook.invoke<int>(model_name);
			}

			// filter out irrelevant model names
			if (!is_character_viewmodel(model_name))
			{
				return g_modelindex_hook.invoke<int>(model_name);
			}

			// get_override_model will return the original if no override was found
			const auto* overridden = get_override_model(model_name);
			return g_modelindex_hook.invoke<int>(overridden);
		}

		int snd_find_alias_id_stub(const char* alias_name)
		{
			// don't set characters on coop
			if (game::is_coop())
			{
				return snd_find_alias_id_hook.invoke<int>(alias_name);
			}

			// filter out irrelevant sound aliases
			if (!is_character_vox(alias_name))
			{
				return snd_find_alias_id_hook.invoke<int>(alias_name);
			}

			// were we able to find character data for the map?
			const auto* character = cached_character;
			if (!character)
			{
				return snd_find_alias_id_hook.invoke<int>(alias_name);
			}

			// replace the vox prefix with the override one
			for (const auto& other : characters)
			{
				if (strncmp(alias_name, other.voice_prefix, strlen(other.voice_prefix)) == 0)
				{
					const std::string new_name = std::string(character->voice_prefix) + (alias_name + strlen(other.voice_prefix));
					return snd_find_alias_id_hook.invoke<int>(new_name.c_str());
				}
			}

			// do not override
			return snd_find_alias_id_hook.invoke<int>(alias_name);
		}
	}

	class component final : public component_interface
	{
	public:
		void on_startup() override
		{
			g_modelindex_hook.create(game::funcs::G_ModelIndex, g_modelindex_stub);
			snd_find_alias_id_hook.create(game::funcs::SND_FindAliasID, snd_find_alias_id_stub);
		}

		void on_game_init() override
		{
			cached_character = get_character_data();
		}
	};
}

REGISTER_COMPONENT(components::characters::component)
