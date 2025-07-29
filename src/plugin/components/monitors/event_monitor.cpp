#include <std_include.hpp>

#include "loader/component_loader.hpp"
#include "event_monitor.hpp"

#include <utils/string.hpp>

namespace event_monitor
{
    namespace
    {
        void hk_VM_Notify(
            game::scriptInstance_t inst,
            unsigned int notifyListOwnerId,
            unsigned int stringValue,
            game::VariableValue value
        )
        {
            // call the original
            game::VM_Notify(inst, notifyListOwnerId, stringValue, value);

            // now do our own logic
            if (stringValue)
            {
                // convert the string
                const char* event_name = game::SL_ConvertToString(
                    stringValue,
                    game::scriptInstance_t::SCRIPTINSTANCE_SERVER
                );
                if (event_name)
                {
                    game::Com_Printf(1, "Event processed: \"%s\"\n", event_name);
                }
            }
        }
    }

    class component final : public client_component
    {
    public:
        void pre_load() override
        {
            // Scr_NotifyNum_Internal
#if T5M_DEBUG == 3
            utils::memory::patch_call(0x41D2E4,
                reinterpret_cast<unsigned int>(hk_VM_Notify));

            // VM_Execute
            utils::memory::patch_call(0x8AB797,
                reinterpret_cast<unsigned int>(hk_VM_Notify));
#endif
        }
    };
}

REGISTER_COMPONENT(event_monitor::component)