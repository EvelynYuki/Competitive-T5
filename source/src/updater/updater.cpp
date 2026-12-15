#include <std_include.hpp>

#include "updater.hpp"

#include <utils/http.hpp>
#include <utils/flags.hpp>
#include <utils/thread.hpp>

#define UPDATE_FILE L"https://raw.githubusercontent.com/EvelynYuki/Competitive-T5/refs/heads/main/source/version.json"

#undef GetObject

namespace updater
{
	std::thread update_thread;

	namespace
	{
		void remove_old_file()
		{
			const auto old_file = game::get_pluto_path() / "plugins" / "ct5.dll.old";
			if (utils::io::file_exists(old_file))
			{
				utils::io::remove_file(old_file);
			}
		}

		void rename_old_file()
		{
			const auto plugin_path = game::get_plugin_path();
			const auto new_path = game::get_pluto_path() / "plugins" / "ct5.dll.old";
			utils::io::move_file(plugin_path, new_path);
		}

		void write_new_file(const std::string& url)
		{
			const auto plugin_path = game::get_plugin_path();
			const auto plugin_url = std::wstring(url.begin(), url.end());
			const auto new_plugin_data = utils::http::get_data(plugin_url);
			utils::io::write_file(plugin_path, new_plugin_data);
		}

		void update_plugin_file(const std::string& url)
		{
			rename_old_file();
			write_new_file(url);
		}

		version_parse_result parse_version_data(const std::string& json)
		{
			rapidjson::Document doc{};
			doc.Parse(json.data(), json.size());

			if (!doc.IsArray())
			{
				return { false, "", "" };
			}

			for (const auto& element : doc.GetArray())
			{
				if (!element.IsObject())
				{
					continue;
				}

				auto obj = element.GetObject();
				const auto valid = obj.HasMember("branch")
					&& obj.HasMember("revision")
					&& obj.HasMember("url");

				if (!valid)
				{
					continue;
				}

				const auto branch = obj["branch"].GetString();
				const auto revision = obj["revision"].GetString();
				const auto url = obj["url"].GetString();

				if (!utils::string::compare(branch, GIT_BRANCH))
				{
					continue;
				}

				if (!utils::string::compare(revision, GIT_REVISION_STR))
				{
					return { true, url, revision };
				}
			}

			return { false, "", "" };
		}

		void check_for_updates()
		{
			LOG_INFO("Checking for updates...");

			const auto cache_str = utils::http::get_cache_buster();
			const auto cache_buster = std::wstring(cache_str.begin(), cache_str.end());
			const auto file = UPDATE_FILE + cache_buster;
			const auto version_data = utils::http::get_data(file);
			const auto result = parse_version_data(version_data);

			if (result.outdated)
			{
				LOG_INFO("Outdated revision ({}), latest is {}", GIT_REVISION_STR, result.revision);
				update_plugin_file(result.url);

				LOG_INFO("Updated plugin file, restarting Plutonium.");
				std::this_thread::sleep_for(2s);

				utils::nt::relaunch_host();
				utils::nt::terminate(0);
			}
			else
			{
				LOG_INFO("No updates found.");
			}
		}

		void check_plugin_count()
		{
			const auto plugins_path = game::get_pluto_path() / "plugins";
			size_t plugin_count = 0;

			for (const auto& entry : std::filesystem::directory_iterator(plugins_path))
			{
				if (!entry.is_regular_file())
				{
					continue;
				}

				if (entry.path().extension() == ".dll")
				{
					++plugin_count;
				}
			}

			if (plugin_count > 1)
			{
				game::show_error(
					"Competitive-T5 (ct5.dll) must be the only plugin loaded.\n"
					"Remove all other files from \"%LocalAppData%\\Plutonium\\plugins\" and try again."
				);
			}
		}

		bool multiple_instances()
		{
			const utils::nt::library host{};
			const auto name = host.get_name();
			return utils::nt::get_process_count(name) > 1;
		}
	}

	void run()
	{
		try
		{
			// still check these things no matter what, as any build type can still conflict with other plugins
			remove_old_file();
			check_plugin_count();

			if (multiple_instances())
			{
				return;
			}

		#ifndef STAGING_BUILD
			// give them the option to pause plugin updates
			// also don't check for updates if we just updated
			if (utils::flags::has_flag("noupdate")
				|| utils::flags::has_flag("justupdated"))
			{
				LOG_INFO("Skipping update check.");
				return;
			}

			check_for_updates();
		#endif
		}
		catch (const std::exception& e)
		{
			LOG_ERROR("Failed to check for updates: {}", e.what());
		}
	}
}
