#include <std_include.hpp>

#include "notifies.hpp"

#include <utils/hook.hpp>

#define NOTIFY_DEBUG

namespace notifies
{
	namespace
	{
		static std::unordered_map<std::string, std::vector<callback_t>> notify_listeners;
		utils::hook::detour vm_notify_hook;

		void process_notify(const char* notify_name)
		{
			const std::string name = notify_name;
			const auto it = notify_listeners.find(name);

			if (it == notify_listeners.end())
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
			const char* notify_name = game::SL_ConvertToString(stringValue, game::SCRIPTINSTANCE_SERVER);
			if (notify_name)
			{
				process_notify(notify_name);
			}
		}

		void* o_vm_notify = nullptr;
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

	void listen(const std::string& sound_name, callback_t callback)
	{
		notify_listeners[sound_name].emplace_back(std::move(callback));
	}

	class component final : public component_interface
	{
	public:
		void on_startup() override
		{
			vm_notify_hook.create(game::VM_Notify, vm_notify_stub);
			o_vm_notify = vm_notify_hook.get_original();
		}
	};
}

REGISTER_COMPONENT(notifies::component)
