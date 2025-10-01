#include <std_include.hpp>

#include "loader/component_loader.hpp"
#include <plugin.hpp>

#include <utils/string.hpp>
#include <utils/hook.hpp>

#ifdef NOTIFY_WATCHER_EXPERIMENT

namespace notify_watcher
{
	utils::hook::detour vm_notify_hook;

	static std::unordered_map<std::string, std::function<void()>> notify_callbacks{};

	namespace
	{
        void vm_notify_stub(
            game::scriptInstance_t inst,
            unsigned int notifyListOwnerId,
            unsigned int stringValue,
            game::VariableValue* value
        )
        {
			// figure out how to get the name
			const char* notify_name = "";

			auto itr = notify_callbacks.find(notify_name);
			if (itr == notify_callbacks.end())
			{
				return;
			}

			vm_notify_hook.invoke(inst, notifyListOwnerId, stringValue, value);
        }
	}

	class component final : public client_component
	{
	public:
		void on_startup() override
		{
			vm_notify_hook.create(0x8A87C0, vm_notify_stub);
		}
	};
}

REGISTER_COMPONENT(notify_watcher::component)

#endif