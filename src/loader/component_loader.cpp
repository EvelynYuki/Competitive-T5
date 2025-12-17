#include <std_include.hpp>

#include <loader/component_loader.hpp>
#include <utils/nt.hpp>

namespace component_loader
{
	namespace
	{
		std::vector<std::unique_ptr<generic_component>>& get_components()
		{
			using component_vector = std::vector<std::unique_ptr<generic_component>>;
			using component_vector_container = std::unique_ptr<component_vector, std::function<void(component_vector*)>>;

			static component_vector_container components(new component_vector,
				[](const component_vector* vec)
				{
					on_shutdown();
					delete vec;
				}
			);

			return *components;
		}

		std::vector<registration_functor>& get_registration_functors()
		{
			static std::vector<registration_functor> functors;
			return functors;
		}

		void init_component(std::unique_ptr<generic_component> component)
		{
			auto& components = get_components();
			components.push_back(std::move(component));

			std::ranges::stable_sort(components,
				[](const std::unique_ptr<generic_component>& a, const std::unique_ptr<generic_component>& b)
				{
					return a->priority() > b->priority();
				}
			);
		}
	}

	void register_component(registration_functor functor)
	{
		if (!get_components().empty())
		{
			throw std::runtime_error("Registration is too late");
		}

		get_registration_functors().emplace_back(std::move(functor));
	}

	bool init()
	{
		static auto res = []
		{
			try
			{
				for (auto& functor : get_registration_functors())
				{
					init_component(functor());
				}
			}
			catch (const std::exception& e)
			{
				SHOW_ERROR(e.what());
				return false;
			}

			return true;
		}();

		return res;
	}

	bool on_startup()
	{
		static auto res = []
		{
			try
			{
				for (const auto& component : get_components())
				{
					component->on_startup();
				}
			}
			catch (const std::exception& e)
			{
				SHOW_ERROR(e.what());
				return false;
			}

			return true;
		}();

		return res;
	}

	void on_shutdown()
	{
		static auto res = []
		{
			try
			{
				for (const auto& component : get_components())
				{
					component->on_shutdown();
				}
			}
			catch (const std::exception& e)
			{
				SHOW_ERROR(e.what());
				return false;
			}

			return true;
		}();

		if (!res)
		{
			TerminateProcess(GetCurrentProcess(), 1);
		}
	}
}
