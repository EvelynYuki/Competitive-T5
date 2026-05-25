#pragma once

namespace updater
{
	struct version_parse_result
	{
		bool outdated;
		std::string url;
		std::string revision;
	};

	void run();
}
