#include <std_include.hpp>

#ifndef CT5_LITE

#include "astronaut.hpp"

#include <utils/memory.hpp>
#include <utils/hook.hpp>

namespace astronaut
{
	static std::vector<std::string> default_names = {
		"PLivingstone",
		"Astronaut Greer",
		"RElghazi",
		"ATabor",
		"GSpinrad",
		"ALivingston",
		"BPearson",
		"Cosmonaut Alex",
		"PonyGirl66",
		"JSimanello",
		"CCowell",
		"RHiga",
		"CAyers",
		"DLaufer",
		"Lamia",
		"Admiral Athena",
		"Nouriani",
		"Pink Unicorn",
		"JZielinski",
		"DSielke",
		"ducki02",
		"DKing",
		"SuzieQ64",
		"MAnthony",
		"CPierro",
		"ObusWolf",
		"Rezbox",
		"M Maestas",
		"HCheng",
		"WIp",
		"ABhura",
		"OGonzalez",
		"Spationaute Laura",
		"ALawton",
		"DDumlao",
		"DAnthony",
		"Zoe",
		"JDelgado",
		"BGlines",
		"Gordon"
	};
	static std::vector<std::string> custom_names{};

	utils::hook::detour scr_set_zombie_name_hook;

	namespace
	{
		ent_t* get_ent(unsigned int ent_num)
		{
			return reinterpret_cast<ent_t*>(ENTITY_BASE + ENTITY_SIZE * ent_num);
		}

		char* get_ent_name(ent_t* ent)
		{
			auto* ai = reinterpret_cast<ai_t*>(ent->ai);
			return ai->name;
		}

		char* scr_set_zombie_name_stub(unsigned int ent_num)
		{
			// vanilla checks
			if (ent_num > 0xFFFF)
			{
				game::Com_Error(0, "scr_set_zombie_name_stub: not an entity");
				return nullptr;
			}

			auto* ent = get_ent(ent_num);
			if (!ent->ai)
			{
				game::Com_Error(0, "scr_set_zombie_name_stub: not an ai");
				return nullptr;
			}

			// select a random one from whichever list we're using
			const auto& names = custom_names.empty() ? default_names : custom_names;

			static std::mt19937 rng{ std::random_device{}() };
			std::uniform_int_distribution<size_t> dist(0, names.size() - 1);

			// set the name
			const char* name = names[dist(rng)].c_str();
			char* dst = get_ent_name(ent);

			while ((*dst++ = *name++));
			return dst;
		}

		void load_custom_names()
		{
			const auto names_file = game::get_pluto_path() / "storage" / "t5" / "astronaut-names.txt";

			// create so that they know about it
			if (!utils::io::file_exists(names_file))
			{
				utils::io::write_file(names_file, "");
				return;
			}

			// clear the custom list before reloading them
			custom_names.clear();

			auto file_data = utils::io::read_file(names_file);
			std::stringstream stream(file_data);
			std::string line{};

			// go line by line for each name
			while (std::getline(stream, line))
			{
				if (!line.empty() && line.back() == '\r')
				{
					line.pop_back();
				}

				if (line.empty())
				{
					continue;
				}

				// it actually allows for 31, but 30 just looks better
				if (line.size() > MAX_NAME_LENGTH)
				{
					line.resize(MAX_NAME_LENGTH);
				}

				custom_names.push_back(line);
			}

			LOG_INFO("Loaded {} custom astronaut names", custom_names.size());
		}

#ifdef ASTRO_DEBUG
		void print_original_names()
		{
			const auto max_names = 40; // crashes past this
			for (int i = 0; i < max_names; i++)
			{
				const char* name = game::zombieDevNames[i];
				if (name)
				{
					LOG_INFO("astro name: {} - {}", i, name);
				}
			}
		}
#endif
	}

	class component final : public component_interface
	{
	public:
		void on_startup() override
		{
#ifdef ASTRO_DEBUG
			print_original_names();
#endif

			scr_set_zombie_name_hook.create(game::Scr_SetZombieName, scr_set_zombie_name_stub);

			load_custom_names();
			Cmd_AddCommand(reloadAstroNames, load_custom_names);
		}
	};
}

REGISTER_COMPONENT(astronaut::component)

#endif
