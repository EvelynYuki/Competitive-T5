#include <std_include.hpp>
#include "loader/component_loader.hpp"

#include "sound_monitor.hpp"
#include "components/scheduler.hpp"

#include <utils/string.hpp>

namespace drop_tracker
{
    int drops_grabbed = 0;

    namespace
    {

    }

    class component final : public client_component
    {
    public:
        void pre_load() override
        {

        }
    };
}

REGISTER_COMPONENT(drop_tracker::component)