#include <std_include.hpp>

#include <loader/component_loader.hpp>
#include <components/scheduler.hpp>

#include <plugin.hpp>
#include <utils/hook.hpp>

#ifdef DVAR_WATCHER_EXPERIMENT

namespace dvar_watcher_experiment
{
	constexpr auto* DVAR_MODIFIED_NAME = "dvar_modified";
	unsigned short dvar_modified_notify_name = 0;

	namespace
	{
#define Cmd_AddCommand(name, func) \
	static game::cmd_function_s name##_cmd_f{}; \
	game::Cmd_AddCommandInternal(#name, func, &name##_cmd_f);

		void dvar_set_cheat_protected_f()
		{
			const auto arg_count = game::Cmd_Argc();
			if (arg_count < 3)
			{
				t5m::pluto()->logging()->info("USAGE: dvar_set_cheat_protected: <name> <on_off>");
				return;
			}

			const auto* dvar_name = game::Cmd_Argv(1);
			const bool on_off = atoi(game::Cmd_Argv(2)) != 0;
			auto* dvar = game::Dvar_FindVar(dvar_name);

			if (dvar)
			{
				if (on_off)
				{
					dvar->flags |= 0x80u;
				}
				else
				{
					dvar->flags &= ~0x80u;
				}
			}

			const auto debug_msg = dvar
				? std::format("^2{} cheat {} \"{}\" successfully.",
					on_off ? "Added" : "Removed",
					on_off ? "to" : "from",
					dvar_name
				)
				: std::format("^1Dvar \"{}\" does not exist.", dvar_name);
			t5m::pluto()->logging()->info(debug_msg);
		}

		// have to statically allocate these
		// or the description will go missing after another dvar update
		static std::unordered_map<std::string, std::string> dvar_description_overrides{};
		static std::unordered_map<std::string, std::string> dvar_original_descriptions{};

		void dvar_override_description_f()
		{
			// we require args
			const auto arg_count = game::Cmd_Argc();
			if (arg_count < 3)
			{
				t5m::pluto()->logging()->error("USAGE: dvar_override_description: <name> <new_description> <on_off>");
				return;
			}

			const auto* dvar_name = game::Cmd_Argv(1);
			const auto* new_description = game::Cmd_Argv(2);
			const auto on_off = atoi(game::Cmd_Argv(3)) != 0;

			auto* dvar = game::Dvar_FindVar(dvar_name);
			if (dvar)
			{
				if (on_off)
				{
					// looks like they wanna change the description, cool
					// we'll store the original in case they wanna revert it
					dvar_description_overrides.insert_or_assign(dvar->name, new_description);
					dvar_original_descriptions.insert_or_assign(dvar->name, dvar->description);
					dvar->description = dvar_description_overrides.at(dvar->name).c_str();
				}
				else
				{
					// if we have the original description, reset it
					// we'll also remove the override here too
					auto it = dvar_original_descriptions.find(dvar->name);
					if (it != dvar_original_descriptions.end())
					{
						dvar->description = it->second.c_str();
						dvar_original_descriptions.erase(it);
						dvar_description_overrides.erase(dvar->name);
					}
				}
			}

			const auto debug_msg = dvar
				? std::format("^2Set \"{}\"'s description successfully.", dvar_name)
				: std::format("^1Dvar \"{}\" does not exist.", dvar_name);
			t5m::pluto()->logging()->info(debug_msg);
		}

		void dvar_override_domain_f()
		{

		}

		static std::unordered_map<std::string, game::dvar_s*> dvar_watcher_map{};
		void dvar_watch_modified_f()
		{
			const auto arg_count = game::Cmd_Argc();
			if (arg_count < 3)
			{
				t5m::pluto()->logging()->error("USAGE: dvar_watch_modified: <name> <on_off>");
				return;
			}

			const auto* name = game::Cmd_Argv(1);
			auto* dvar = game::Dvar_FindVar(name);
			if (!dvar)
			{
				const auto msg = std::format("Dvar \"{}\" does not exist.", name);
				t5m::pluto()->logging()->error(msg);
				return;
			}

			auto itr = dvar_watcher_map.find(name);
			const auto on_off = atoi(game::Cmd_Argv(2)) != 0;

			if (on_off)
			{
				if (itr == dvar_watcher_map.end())
				{
					dvar_watcher_map.insert_or_assign(name, dvar);

					const auto msg = std::format("^2Started watching dvar \"{}\".", name);
					t5m::pluto()->logging()->info(msg);
				}
				else
				{
					const auto msg = std::format("Dvar \"{}\" is already being watched.", name);
					t5m::pluto()->logging()->error(msg);
					return;
				}
			}
			else
			{
				// make sure its being watched first
				if (itr == dvar_watcher_map.end())
				{
					const auto msg = std::format("Dvar \"{}\" is not currently being watched.", name);
					t5m::pluto()->logging()->error(msg);
					return;
				}
				else
				{
					dvar_watcher_map.erase(name);

					const auto msg = std::format("^2Removed dvar \"{}\" from the watcher list.", name);
					t5m::pluto()->logging()->info(msg);
				}
			}
		}

		void register_commands()
		{
			Cmd_AddCommand(dvar_set_cheat_protected, dvar_set_cheat_protected_f);
			Cmd_AddCommand(dvar_override_description, dvar_override_description_f);
			Cmd_AddCommand(dvar_override_domain, dvar_override_domain_f);
			Cmd_AddCommand(dvar_watch_modified, dvar_watch_modified_f);
		}

		void dvar_modified_call(game::dvar_s* dvar, game::DvarValue* value)
		{
			// the game will crash if sv_running isnt 1
			game::dvar_s* sv_running = game::Dvar_FindVar("sv_running");
			if (!sv_running || !sv_running->current.enabled)
			{
				return;
			}

			// are we watching the dvar?
			const auto* dvar_name = dvar->name;
			auto itr = dvar_watcher_map.find(dvar_name);
			if (itr == dvar_watcher_map.end())
			{
				return;
			}

			const auto* old_val = game::Dvar_DisplayableValue(dvar);

			// store the old value
			game::dvar_s temp_dvar{};
			memcpy(&temp_dvar, dvar, sizeof(game::dvar_s));
			temp_dvar.current = *value;

			const auto* new_val = game::Dvar_DisplayableValue(&temp_dvar);

			// get the level id so we can pass it into Scr_NotifyNum_Internal
			const auto level_id = game::gScrVarPub[0]->levelId;

			const auto debug_msg = std::format(
				"Watched dvar changed: {} ({} -> {}), notify_name = {}, level_id = {}",
				dvar_name,
				old_val,
				new_val,
				dvar_modified_notify_name,
				level_id
			);
			t5m::pluto()->logging()->warn(debug_msg);

			// you have to add these in reverse
			game::Scr_AddString(new_val, game::SCRIPTINSTANCE_SERVER);
			game::Scr_AddString(old_val, game::SCRIPTINSTANCE_SERVER);
			game::Scr_AddString(dvar_name, game::SCRIPTINSTANCE_SERVER);

			// the "3" is the parameter count, might cause a crash if its not correct
			game::Scr_NotifyNum_Internal(game::SCRIPTINSTANCE_SERVER, 0, level_id, -1, dvar_modified_notify_name, 3);
		}

		void __declspec(naked) dvar_modified_stub()
		{
			__asm
			{
				or ds: [0x261CBD0] , edx; //og insn

				lea eax, [esp + 0x42C + 0x8];
				push eax; //value
				push edi; //dvar
				call dvar_modified_call;
				add esp, 0x8;

				push 0x8620C9;
				ret;
			}
		}
	}

	// testing dvar watcher
	class component final : public client_component
	{
	public:
		void on_startup() override
		{
			t5m::pluto()->callbacks()->on_after_dvar_init(register_commands);

			utils::hook::jump(0x8620C3, dvar_modified_stub);
		}

		void on_map_init() override
		{
			// allocate the string, if it hasnt already been allocated
			if (!dvar_modified_notify_name)
			{
				dvar_modified_notify_name = static_cast<unsigned short>(
					game::SL_GetString_(DVAR_MODIFIED_NAME, 1, game::SCRIPTINSTANCE_SERVER));
			}
		}

		void on_map_shutdown() override
		{
			// clear the dvar watcher when they leave a game
			dvar_watcher_map.clear();

			// free the string if it exists
			if (dvar_modified_notify_name)
			{
				game::FreeString(DVAR_MODIFIED_NAME, game::SCRIPTINSTANCE_SERVER);
			}
		}
	};
}

REGISTER_COMPONENT(dvar_watcher_experiment::component)

#endif