#include <std_include.hpp>

#ifndef CT5_LITE

#include "threader.hpp"

#include <utils/hook.hpp>

namespace threader
{
	utils::hook::detour com_frame_try_block_function_hook;
	static std::vector<callback_t> main_thread_funcs{};

	namespace
	{
		void com_frame_try_block_function_stub()
		{
			for (const auto& func : main_thread_funcs)
			{
				func();
			}

			com_frame_try_block_function_hook.invoke<void>();
		}
	}

	void add(callback_t render_func)
	{
		main_thread_funcs.emplace_back(render_func);
	}

	struct component final : component_interface
	{
		void on_startup() override
		{
			com_frame_try_block_function_hook.create(game::Com_Frame_Try_Block_Function, com_frame_try_block_function_stub);
		}
	};
}

REGISTER_COMPONENT(threader::component)

#endif
