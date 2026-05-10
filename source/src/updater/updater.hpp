#pragma once

namespace updater
{
	struct outdated_result
	{
		bool outdated;
		std::string url;
		std::string remote_revision;
	};

	void run();
}
