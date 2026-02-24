#pragma once

#include <plutonium_sdk.hpp>

namespace plugin
{
	class plugin : public plutonium::sdk::plugin
	{
	public:
		~plugin() = default;

		const char* plugin_name() override;
		bool is_game_supported(plutonium::sdk::game game) override;

		void on_startup(plutonium::sdk::iinterface* interface_ptr, plutonium::sdk::game game) override;
		void on_shutdown() override;

		plutonium::sdk::iinterface* get_interface();

	private:
		plutonium::sdk::iinterface* interface_{};
	};

	plugin* get();
}
