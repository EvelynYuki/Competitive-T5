#include <std_include.hpp>

#include "loader/component_loader.hpp"
#include "components/scheduler.hpp"

#include <discord_rpc.h>
#include <ctime>
#include <utils/string.hpp>

namespace discord_rpc
{
	static std::map<std::string, std::string> map_names = {
		// campaign
		{ "cuba",						"Operation 40" },
		{ "vorkuta",					"Vorkuta" },
		{ "pentagon",					"U.S.D.D." },
		{ "flashpoint",					"Executive Order" },
		{ "khe_sanh",					"S.O.G." },
		{ "hue_city",					"The Defector" },
		{ "kowloon",					"Numbers" },
		{ "fullahead",					"Project Nova" },
		{ "creek_1",					"Victor Charlie" },
		{ "river",						"Crash Site" },
		{ "wmd_sr71",					"WMD" }, // i knew they had to of done this
		{ "wmd",						"WMD" }, // no fucking way that was all one map
		{ "pow",						"Payback" },
		{ "rebirth",					"Rebirth" },
		{ "int_escape",					"Revelations" },
		{ "underwaterbase",				"Redemption" },
		{ "outro",						"Outro" },

		// zombies
		{ "zombie_theater",				"Kino Der Toten" },
		{ "zombie_pentagon",			"\"FIVE\"" },
		{ "zombietron",					"Dead Ops Arcade" },
		{ "zombie_cosmodrome",			"Ascension" },
		{ "zombie_coast",				"Call of The Dead" },
		{ "zombie_temple",				"Shangri-La" },
		{ "zombie_moon",				"Moon" },
		{ "zombie_cod5_prototype",		"Nacht Der Untoten" },
		{ "zombie_cod5_asylum",			"Verruckt" },
		{ "zombie_cod5_sumpf",			"Shi No Numa" },
		{ "zombie_cod5_factory",		"Der Riese" },
	};

	static DiscordRichPresence rpc{};
	static std::string last_map_name{};
	static std::string details_buffer{};
	static std::string state_buffer{};

	namespace
	{
		void update_map(std::string map_name)
		{
			// prevent any discord rate limits
			if (map_name == last_map_name)
			{
				return;
			}
			last_map_name = map_name;

			// get pretty name
			std::string pretty_name = map_names.contains(map_name)
				? map_names.at(map_name)
				: map_name;
			bool is_main_menu = map_name == "frontend";
			bool is_zombies = map_name.starts_with("zombie");

			// get the mode
			std::string full_details;
			if (is_zombies)
			{
				full_details = "Playing ZOMBIES";
			}
			else if (map_names.contains(map_name))
			{
				full_details = "Playing CAMPAIGN";
			}
			else
			{
				full_details = "On Main Menu";
			}

			// update rich presence
			details_buffer = full_details;
			state_buffer = is_main_menu ? "" : utils::string::to_upper(pretty_name);

			rpc.startTimestamp = time(0);
			rpc.details = details_buffer.c_str();
			rpc.state = state_buffer.c_str();

			Discord_UpdatePresence(&rpc);
		}

		void ready(const DiscordUser*)
		{
			ZeroMemory(&rpc, sizeof(rpc));

			rpc.instance = 1;
			rpc.partySize = 0;
			rpc.partyMax = 0;
			rpc.startTimestamp = time(0);

			update_map("frontend");
		}

		void errored(int error_code, const char* message)
		{
			printf("discord-rpc: Error (%i): %s\n", error_code, message);
		}
	}

	class component final : public client_component
	{
	public:
		void pre_load() override
		{
			DiscordEventHandlers handlers{};
			handlers.ready = ready;
			handlers.errored = errored;
			handlers.disconnected = errored;

			Discord_Initialize("1399468981064044728", &handlers, 1, nullptr);
			this->initialized_ = true;

			scheduler::loop(Discord_RunCallbacks, scheduler::pipeline::async, 1s);
		}

		void pre_destroy() override
		{
			if (this->initialized_)
			{
				Discord_Shutdown();
			}
		}

		void on_map_load(const char* map_name) override
		{
			update_map(map_name);
		}

	private:
		bool initialized_ = false;
	};
}

REGISTER_COMPONENT(discord_rpc::component)
