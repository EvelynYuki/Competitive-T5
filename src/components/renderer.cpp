#include <std_include.hpp>

#ifndef CT5_LITE

#include "renderer.hpp"

#include <utils/hook.hpp>

namespace renderer
{
	utils::hook::detour r_end_frame_hook;
	static std::vector<callback_t> render_funcs{};

	namespace
	{
		void snd_end_frame_stub()
		{
			for (const auto& func : render_funcs)
			{
				func();
			}

			r_end_frame_hook.invoke<void>();
		}
	}

	void add(callback_t render_func)
	{
		render_funcs.emplace_back(render_func);
	}

	struct component final : component_interface
	{
		void on_startup() override
		{
			// SND_EndFrame because pluto drawing needs to be above everything
			r_end_frame_hook.create(game::SND_EndFrame, snd_end_frame_stub);
		}
	};
}

REGISTER_COMPONENT(renderer::component)

#endif
