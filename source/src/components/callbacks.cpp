#include <std_include.hpp>

#include "callbacks.hpp"

namespace components::callbacks
{
    static std::vector<callback_t> draw_callbacks{};
    static std::vector<callback_t> frame_callbacks{};
	static std::unordered_map<std::string, std::vector<callback_t>> gsc_notify_callbacks{};
	static std::unordered_map<std::string, std::vector<snd_callback_t>> sound_callbacks{};
	static std::vector<std::pair<std::string, snd_callback_t>> sound_prefix_callbacks{};

    utils::hook::detour r_end_frame_hook;
	utils::hook::detour com_frame_try_block_function_hook;
	utils::hook::detour sd_start_alias_hook;
	utils::hook::detour vm_notify_hook;

	void* o_vm_notify = nullptr;

	const game::structs::dvar_s* pl_debugPrints;

    namespace
    {
        void com_frame_try_block_function_stub()
		{
			try
			{
				for (const auto& callback : frame_callbacks)
				{
					callback();
				}
			}
			catch (const std::exception& e)
			{
				LOG_ERROR("frame callback error: {}", e.what());
			}

			com_frame_try_block_function_hook.invoke<void>();
		}

        void snd_end_frame_stub()
		{
			try
			{
				for (const auto& callback : draw_callbacks)
				{
					callback();
				}
			}
			catch (const std::exception& e)
			{
				LOG_ERROR("draw callback error: {}", e.what());
			}

			r_end_frame_hook.invoke<void>();
		}

		bool process_sound(game::structs::SndStartAliasInfo* startAliasInfo)
		{
			if (!startAliasInfo || !startAliasInfo->alias)
			{
				return false;
			}

			const char* sound_alias = startAliasInfo->alias->name;
			if (!sound_alias || *sound_alias == '\0')
			{
				return false;
			}

			const std::string_view name{ sound_alias };

			auto execute_callback = [&](const auto& callback) -> bool
			{
				try
				{
					return callback(startAliasInfo);
				}
				catch (const std::exception& e)
				{
					LOG_ERROR("sound callback error for '{}': {}", name, e.what());
				}
				catch (...)
				{
					LOG_ERROR("unknown sound callback error for '{}'", name);
				}

				return false;
			};

			if (const auto it = sound_callbacks.find(std::string(name)); it != sound_callbacks.end())
			{
				for (const auto& callback : it->second)
				{
					if (execute_callback(callback))
					{
						return false;
					}
				}
			}

			for (const auto& [prefix, callback] : sound_prefix_callbacks)
			{
				if (!name.starts_with(prefix))
				{
					continue;
				}

				if (execute_callback(callback))
				{
					return false;
				}
			}

			return true;
		}

		void print_sound_info(game::structs::SndStartAliasInfo* info)
		{
			const auto* alias = info->alias->name;
			const auto* path = info->alias->soundFile->u.loadSnd->name;
			const auto origin = game::vec3_t{ info->org[0], info->org[1], info->org[2] };

			LOG_WARN(
				"SOUND PLAYED:\n"
				"     alias: {}\n"
				"     path: {}\n"
				"     origin: ({}, {}, {})\n",
				alias,
				path,
				origin.x,
				origin.y,
				origin.z
			);
		}

		int sd_start_alias_stub(game::structs::SndStartAliasInfo* startAliasInfo, unsigned int voice)
		{
			if (pl_debugPrints && pl_debugPrints->current.integer == 1)
			{
				print_sound_info(startAliasInfo);
			}

			if (!process_sound(startAliasInfo))
			{
				return -1;
			}

			return sd_start_alias_hook.invoke<int>(startAliasInfo, voice);
		}

		static std::unordered_map<std::string, std::chrono::steady_clock::time_point> notify_debug_times{};

		void process_notify(unsigned int, unsigned int stringValue, game::structs::VariableValue*)
		{
			auto inst = game::structs::scriptInstance_t::SCRIPTINSTANCE_SERVER;
			if (game::is_non_host())
			{
				inst = game::structs::scriptInstance_t::SCRIPTINSTANCE_CLIENT;
			}

			const auto* str = game::funcs::SL_ConvertToString(stringValue, inst);
			if (!str || *str == '\0')
			{
				return;
			}

			const std::string name = str;

			// debug printing of notify strings
			if (pl_debugPrints && pl_debugPrints->current.integer == 2)
			{
				const auto now = std::chrono::steady_clock::now();
				auto& last_print = notify_debug_times[name];

				if (last_print == std::chrono::steady_clock::time_point{} ||
					now - last_print >= 10s)
				{
					last_print = now;
					LOG_WARN("NOTIFY: {}", name);
				}
			}

			const auto it = gsc_notify_callbacks.find(name);
			if (it == gsc_notify_callbacks.end())
			{
				return;
			}

			try
			{
				for (const auto& callback : it->second)
				{
					callback();
				}
			}
			catch (const std::exception& e)
			{
				LOG_ERROR("notify callback error: {}", e.what());
			}
		}

		void __declspec(naked) vm_notify_stub()
		{
			__asm
			{
				// save inst
				push    eax

				// args
				mov     eax, [esp + 0x10]
				push    eax

				mov     eax, [esp + 0x10]
				push    eax

				mov     eax, [esp + 0x10]
				push    eax

				call    process_notify
				add     esp, 0x0C // pop args

				// restore inst
				pop     eax

				// call the original
				mov     edx, o_vm_notify
				jmp     edx
			}
		}
    }

	void on_frame(callback_t callback)
	{
		frame_callbacks.emplace_back(callback);
	}

	void on_draw(callback_t callback)
	{
		draw_callbacks.emplace_back(callback);
	}

	void on_sound(const std::string& name, snd_callback_t callback)
	{
		sound_callbacks[name].emplace_back(std::move(callback));
	}

	void on_sound_prefix(const std::string& prefix, snd_callback_t callback)
	{
		sound_prefix_callbacks.emplace_back(prefix, std::move(callback));
	}

	void on_gsc_notify(const std::string& name, callback_t callback)
	{
		gsc_notify_callbacks[name].emplace_back(std::move(callback));
	}

	void on_gsc_notifies(const std::vector<std::string>& names, callback_t callback)
	{
		for (const auto& name : names)
		{
			on_gsc_notify(name, callback);
		}
	}

    struct component final : component_interface
	{
		void on_startup() override
		{
			pl_debugPrints = game::funcs::Dvar_RegisterInt("pl_debugPrints", 0, 0, 2, game::structs::DVAR_CHEAT,
				"Enable debug prints build into CT5. Requires sv_cheats to be set to 1."
				"\n0: Disabled."
				"\n1: Print playing sound effect locations and file names."
				"\n2: Print notify strings as they are processed.");

			com_frame_try_block_function_hook.create(game::funcs::Com_Frame_Try_Block_Function, com_frame_try_block_function_stub);
			
            // SND_EndFrame because pluto drawing needs to be above the plugin hud
			r_end_frame_hook.create(game::funcs::SND_EndFrame, snd_end_frame_stub);
			sd_start_alias_hook.create(game::funcs::SD_StartAlias, sd_start_alias_stub);

			vm_notify_hook.create(game::funcs::VM_Notify, vm_notify_stub);
			o_vm_notify = vm_notify_hook.get_original();
		}
	};
}

REGISTER_COMPONENT(components::callbacks::component)
