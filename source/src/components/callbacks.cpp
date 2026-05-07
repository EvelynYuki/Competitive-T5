#include <std_include.hpp>

#include "callbacks.hpp"

#define SOUND_DEBUG

namespace components::callbacks
{
    static std::vector<callback_t> render_callbacks{};
    static std::vector<callback_t> frame_callbacks{};
	static std::unordered_map<std::string, std::vector<callback_t>> gsc_notify_callbacks{};
	static std::unordered_map<std::string, std::vector<snd_callback_t>> sound_callbacks{};
	static std::vector<std::pair<std::string, snd_callback_t>> sound_prefix_callbacks{};

    utils::hook::detour r_end_frame_hook;
	utils::hook::detour com_frame_try_block_function_hook;
	utils::hook::detour sd_start_alias_hook;
	utils::hook::detour vm_notify_hook;

	void* o_vm_notify = nullptr;

    namespace
    {
        void com_frame_try_block_function_stub()
		{
			for (const auto& callback : frame_callbacks)
			{
				callback();
			}

			com_frame_try_block_function_hook.invoke<void>();
		}

        void snd_end_frame_stub()
		{
			for (const auto& callback : render_callbacks)
			{
				callback();
			}

			r_end_frame_hook.invoke<void>();
		}

#ifdef SOUND_DEBUG
		void print_sound_info(game::SndStartAliasInfo* info)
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
#endif

		bool process_sound(game::SndStartAliasInfo* startAliasInfo)
		{
			const auto* sound_alias = startAliasInfo->alias->name;
			if (!sound_alias)
			{
				return false;
			}

			const std::string name = sound_alias;
			const auto it = sound_callbacks.find(name);
			if (it != sound_callbacks.end())
			{
				for (const auto& callback : it->second)
				{
					if (callback(startAliasInfo))
					{
#ifdef SOUND_DEBUG
						LOG_WARN("Sound cancelled: {}", sound_alias);
#endif

						return false;
					}
				}
			}

			for (const auto& [prefix, callback] : sound_prefix_callbacks)
			{
				if (name.starts_with(prefix))
				{
					if (callback(startAliasInfo))
					{
						return false;
					}
				}
			}

			return true;
		}

		int sd_start_alias_stub(game::SndStartAliasInfo* startAliasInfo, unsigned int voice)
		{
			if (!process_sound(startAliasInfo))
			{
				return -1;
			}

#ifdef SOUND_DEBUG
			print_sound_info(startAliasInfo);
#endif

			return sd_start_alias_hook.invoke<int>(startAliasInfo, voice);
		}

		void process_notify(const std::string& name)
		{
			const auto it = gsc_notify_callbacks.find(name);

			if (it == gsc_notify_callbacks.end())
			{
				return;
			}

			for (const auto& callback : it->second)
			{
				callback();
			}
		}

		void preprocess_notify([[maybe_unused]] int notifyListOwnerId, unsigned int stringValue, [[maybe_unused]] game::VariableValue* top)
		{
			const char* name = game::SL_ConvertToString(stringValue, game::SCRIPTINSTANCE_SERVER);
			if (name)
			{
				process_notify(name);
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

				call    preprocess_notify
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

	void on_render(callback_t callback)
	{
		render_callbacks.emplace_back(callback);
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

    struct component final : component_interface
	{
		void on_startup() override
		{
			com_frame_try_block_function_hook.create(game::Com_Frame_Try_Block_Function, com_frame_try_block_function_stub);
			
            // SND_EndFrame because pluto drawing needs to be above everything the plugin renders
			r_end_frame_hook.create(game::SND_EndFrame, snd_end_frame_stub);

			sd_start_alias_hook.create(game::SD_StartAlias, sd_start_alias_stub);

			vm_notify_hook.create(game::VM_Notify, vm_notify_stub);
			o_vm_notify = vm_notify_hook.get_original();
		}
	};
}

REGISTER_COMPONENT(components::callbacks::component)
