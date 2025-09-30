#include <std_include.hpp>

#include "renderer.hpp"

#include <loader/component_loader.hpp>
#include <utils/hook.hpp>
#include <utils/concurrency.hpp>

namespace renderer
{
	namespace
	{
		struct render_task
		{
			std::function<void()> handler{};
		};

		using task_list = std::vector<render_task>;

		class task_handler
		{
		public:
			void add(render_task&& t)
			{
				pending_.access([&](task_list& tasks)
				{
					tasks.emplace_back(std::move(t));
				});
			}

			void execute()
			{
				active_.access([&](task_list& tasks)
				{
					pending_.access([&](task_list& pending)
					{
						tasks.insert(
							tasks.end(),
							std::move_iterator(pending.begin()),
							std::move_iterator(pending.end())
						);
						pending.clear();
					});

					for (auto it = tasks.begin(); it != tasks.end(); )
					{
						it->handler();
						++it;
					}
				});
			}

		private:
			utils::concurrency::container<task_list> pending_;
			utils::concurrency::container<task_list, std::recursive_mutex> active_;
		};

		task_handler handler;
		utils::hook::detour r_end_frame_hook;

		void r_end_frame_stub()
		{
			handler.execute();
			r_end_frame_hook.invoke<void>();
		}
	}

	void add(const std::function<void()>& callback)
	{
		handler.add(render_task{ callback });
	}

	struct component final : generic_component
	{
		void on_startup() override
		{
			// SND_EndFrame
			r_end_frame_hook.create(0x55C2E0, r_end_frame_stub);
		}
	};
}

REGISTER_COMPONENT(renderer::component)
