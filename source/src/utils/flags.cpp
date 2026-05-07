#include <std_include.hpp>

#include "flags.hpp"
#include "string.hpp"
#include "nt.hpp"
#include "finally.hpp"

namespace utils::flags
{
	namespace
	{
		std::unordered_set<std::string> parse_flags()
		{
			int num_args{};
			auto* const argv = CommandLineToArgvW(GetCommandLineW(), &num_args);
			const auto _ = finally([&argv]
			{
				if (argv)
				{
					LocalFree(argv);
				}
			});

			std::unordered_set<std::string> flags{};

			for (auto i = 0; i < num_args && argv; ++i)
			{
				std::wstring wide_flag(argv[i]);
				if (wide_flag[0] == L'-')
				{
					wide_flag.erase(wide_flag.begin());
					flags.emplace(string::to_lower(string::convert(wide_flag)));
				}
			}

			return flags;
		}
	}

	std::string get_arg(const std::string& name)
	{
		int num_args{};
		auto* const argv = CommandLineToArgvW(GetCommandLineW(), &num_args);
		const auto _ = finally([&argv]
		{
			if (argv)
			{
				LocalFree(argv);
			}
		});

		if (!argv)
		{
			return {};
		}

		const auto wide_name = utils::string::convert(name);
		std::wstring result;

		for (auto i = 0; i < num_args && argv; ++i)
		{
			if (_wcsicmp(argv[i], wide_name.c_str()) == 0)
			{
				result = argv[i + 1];
				break;
			}
		}

		return utils::string::convert(result);
	}

	bool has_flag(const std::string& flag)
	{
		static const auto enabled_flags = parse_flags();
		return enabled_flags.contains(string::to_lower(flag));
	}
}
