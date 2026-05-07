#pragma once

namespace updater
{
	struct outdated_result
	{
		bool outdated;
		std::string url;
	};

	void on_startup();
	void on_shutdown();
}
