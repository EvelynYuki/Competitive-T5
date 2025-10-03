#include <std_include.hpp>

#include <loader/component_loader.hpp>

#include "dvars.hpp"
#include "window.hpp"
#include <plugin.hpp>

#include <rapidjson/document.h>
#include <rapidjson/prettywriter.h>
#include <rapidjson/stringbuffer.h>

#include <utils/finally.hpp>
#include <utils/string.hpp>
#include <utils/io.hpp>

namespace config
{
	static std::unordered_map<std::string, std::string> dvar_value_cache{};
	std::mutex config_mutex;
	bool config_initialized = false;

	namespace
	{
		std::unique_lock<std::mutex> lock()
		{
			return std::unique_lock(config_mutex);
		}

		std::string value_to_string(const game::dvar_s* dvar)
		{
			switch (dvar->type)
			{
			case game::DvarType::DVAR_TYPE_INT:
				return std::to_string(dvar->current.integer);

			case game::DvarType::DVAR_TYPE_BOOL:
				return dvar->current.enabled ? "true" : "false";

			case game::DvarType::DVAR_TYPE_FLOAT:
				return std::to_string(dvar->current.value);
			default:
				return {};
			}
		}

		void show_config_window()
		{
			if (!config_initialized)
			{
				return;
			}

			config::window::show();
		}

		std::filesystem::path get_appdata_path()
		{
			PWSTR path;
			if (!SUCCEEDED(SHGetKnownFolderPath(FOLDERID_LocalAppData, 0, nullptr, &path)))
			{
				throw std::runtime_error("Failed to read APPDATA path!");
			}

			auto _ = utils::finally([&path]
			{
				CoTaskMemFree(path);
			});

			static auto appdata = std::filesystem::path(path) / "Plutonium";
			return appdata;
		}

		std::filesystem::path get_config_file()
		{
			static auto config = get_appdata_path() / "storage/t5/players/competitive-t5.json";
			return config;
		}

		void migrate_if_needed()
		{
			try
			{
				const auto new_config_path = get_config_file();
				const auto old_config_path = get_appdata_path() / "storage/t5/players/t5m.json";

				const auto new_config_exists = utils::io::file_exists(new_config_path);
				const auto old_config_exists = utils::io::file_exists(old_config_path);

				// nothing to migrate
				// the config already exists or the old one never existed
				if (new_config_exists || !old_config_exists)
				{
					return;
				}

				// copy the contents of the old one into the new one
				const auto old_content = utils::io::read_file(old_config_path);
				utils::io::write_file(new_config_path, old_content);
			}
			catch (const std::exception& e)
			{
				plugin::pluto()->logging()->error(e.what());
			}
		}

		void save()
		{
			try
			{
				const auto _ = lock();

				rapidjson::Document doc;
				doc.SetObject();
				auto& allocator = doc.GetAllocator();

				// only support certain dvar types
				for (const auto* dvar : dvars::config_dvars)
				{
					if (!dvar || !dvar->name)
					{
						plugin::pluto()->logging()->info("Couldn't save dvar.");
						continue;
					}

					rapidjson::Value name(dvar->name, allocator);

					switch (dvar->type)
					{
					case game::DvarType::DVAR_TYPE_INT:
						doc.AddMember(name, dvar->current.integer, allocator);
						break;

					case game::DvarType::DVAR_TYPE_BOOL:
						doc.AddMember(name, dvar->current.enabled, allocator);
						break;

					case game::DvarType::DVAR_TYPE_FLOAT:
						doc.AddMember(name, dvar->current.value, allocator);
						break;

					// skip other types for now
					default:
						break;
					}
				}

				rapidjson::StringBuffer buffer;
				rapidjson::PrettyWriter<rapidjson::StringBuffer> writer(buffer);
				doc.Accept(writer);

				// write the file
				utils::io::write_file(
					get_config_file().string(),
					buffer.GetString(),
					false
				);
			}
			catch (const std::exception& e)
			{
				plugin::pluto()->logging()->error("Failed to save the config:");
				plugin::pluto()->logging()->error(e.what());
			}
		}

		void load()
		{
			try
			{
				const auto path = get_config_file();
				const auto dir = path.parent_path();

				// first time using the mod
				if (!std::filesystem::exists(dir))
				{
					plugin::pluto()->logging()->warn("Config directory did not exist, creating them.");
					std::filesystem::create_directories(dir);
				}

				// first time using the mod
				if (!utils::io::file_exists(path.string()))
				{
					plugin::pluto()->logging()->warn("Creating default config.");
					save();
					return;
				}

				// can we even read it?
				std::string raw;
				if (!utils::io::read_file(path.string(), &raw))
				{
					plugin::pluto()->logging()->error("Config could not be read.");
					return;
				}

				// check for any parsing errors
				// someone will crash the game from the config if we don't
				rapidjson::Document doc;
				if (doc.Parse(raw.c_str()).HasParseError())
				{
					plugin::pluto()->logging()->error("Config could not be parsed.");
					return;
				}

				for (auto* dvar : dvars::config_dvars)
				{
					if (!dvar || !dvar->name || !doc.HasMember(dvar->name))
					{
						continue;
					}

					const auto& val = doc[dvar->name];

					// only supporting certain dvar types
					switch (dvar->type)
					{
					case game::DvarType::DVAR_TYPE_INT:
						if (val.IsInt())
						{
							dvar->current.integer = val.GetInt();
						}
						break;

					case game::DvarType::DVAR_TYPE_BOOL:
						if (val.IsBool())
						{
							dvar->current.enabled = val.GetBool();
						}
						break;

					case game::DvarType::DVAR_TYPE_FLOAT:
						if (val.IsNumber())
						{
							dvar->current.value = val.GetFloat();
						}
						break;

					default:
						break;
					}
				}

				// populate the dvar value cache
				// will be used to detect config changes
				for (const auto* dvar : dvars::config_dvars)
				{
					if (!dvar || !dvar->name)
					{
						continue;
					}

					const std::string name = dvar->name;
					const std::string val = value_to_string(dvar);

					if (!val.empty())
					{
						dvar_value_cache[name] = val;
					}
				}
			}
			catch (const std::exception& e)
			{
				plugin::pluto()->logging()->error("Failed to load the config:");
				plugin::pluto()->logging()->error(e.what());
			}
		}

		scheduler::evaluation check_for_changes()
		{
			try
			{
				bool changed = false;

				// check the cache and see if any of them changed
				for (const auto* dvar : dvars::config_dvars)
				{
					if (!dvar || !dvar->name)
					{
						continue;
					}

					const std::string name = dvar->name;
					const std::string current_value = value_to_string(dvar);

					// if theres no value, likely not supported
					if (current_value.empty())
					{
						std::string message = "Value for dvar\"" + name + "\" was empty.";
						plugin::pluto()->logging()->info(message);
						continue;
					}

					// check if theres a change
					auto it = dvar_value_cache.find(name);
					if (it == dvar_value_cache.end() || it->second != current_value)
					{
						dvar_value_cache[name] = current_value;
						changed = true;
					}
				}

				// if there was a change, resave the config
				if (changed)
				{
					save();
				}
			}
			catch (const std::exception& e)
			{
				plugin::pluto()->logging()->error("Failed to check config dvars:");
				plugin::pluto()->logging()->error(e.what());
			}

			return scheduler::reschedule;
		}
    }

	void init()
	{
		HRESULT hr = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
		if (FAILED(hr))
		{
			plugin::pluto()->logging()->error("COM initialization failed.");
			return;
		}

		plugin::pluto()->logging()->info("Initializing config.");
		migrate_if_needed();
		load();

		std::thread{ config::window::init }.detach();
		config_initialized = true;
	}

    class component final : public client_component
    {
    public:
        void on_startup() override
        {
			plugin::pluto()->callbacks()->on_after_dvar_init([]()
			{
				init();
			});

			// in-game console command, might bring the keybind back later on though
			game::cmd_function_s* funcs = new game::cmd_function_s[2];
			game::Cmd_AddCommandInternal("t5c", show_config_window, &funcs[0]);

			// remove this later
			game::Cmd_AddCommandInternal("t5m", show_config_window, &funcs[1]);
			
			// save every 1s
			plugin::pluto()->scheduler()->every(
				check_for_changes,
				1000,
				scheduler::thread::main
			);
        }

		void on_shutdown() override
		{
			save();
			CoUninitialize();
		}
    };
}

REGISTER_COMPONENT(config::component)