#include <std_include.hpp>

#include "renderer.hpp"

#include <utils/hook.hpp>

namespace renderer
{
	utils::hook::detour r_end_frame_hook;
	static std::vector<callback_t> functions{};

	namespace
	{
		void r_end_frame_stub()
		{
			for (const auto& func : functions)
			{
				func();
			}

			r_end_frame_hook.invoke<void>();
		}
	}

	void add(callback_t render_func)
	{
		functions.emplace_back(render_func);
	}

	struct component final : component_interface
	{
		void on_startup() override
		{
			// SND_EndFrame
			r_end_frame_hook.create(0x55C2E0, r_end_frame_stub);
		}
	};
}

REGISTER_COMPONENT(renderer::component)
