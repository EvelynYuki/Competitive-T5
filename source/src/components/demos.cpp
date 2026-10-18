#include <std_include.hpp>

namespace components::demos
{
	constexpr long long SEC_PER_HOUR = 3600;
	constexpr long long SEC_PER_MIN = 60;
	constexpr long long MS_PER_SEC = 1000;
	constexpr auto LL_MAX = static_cast<long long>(std::numeric_limits<int>::max());

	namespace
	{
		void start_recording()
		{
			game::command::execute("record");
		}

		void stop_recording()
		{
			game::command::execute("stoprecord");
		}

		constexpr long long to_milliseconds(int hours, int minutes, int seconds)
		{
			const long long ll_hours = static_cast<long long>(hours);
			const long long ll_minutes = static_cast<long long>(minutes);
			const long long ll_seconds = static_cast<long long>(seconds);

			const long long total_seconds =
				ll_hours * SEC_PER_HOUR +
				ll_minutes * SEC_PER_MIN +
				ll_seconds;

			return total_seconds * MS_PER_SEC;
		}

		void skip_in_demo()
		{
			const auto hours = game::get_dvar_int("pl_jumpHours");
			const auto minutes = game::get_dvar_int("pl_jumpMinutes");
			const auto seconds = game::get_dvar_int("pl_jumpSeconds");

			// combine everything into total milliseconds
			const long long total_ms = to_milliseconds(hours, minutes, seconds);

			// clamp to signed int cap, surely some idiot will try higher
			const int clamped = static_cast<int>(std::clamp(total_ms, 0LL, LL_MAX));
			game::funcs::Dvar_SetIntByName("cl_jumpDemoTime", clamped);
		}

		void open_demos_folder()
		{
			const auto demos_path = game::get_pluto_path() / "storage" / "t5" / "demos";
			LOG_INFO("Opening demos folder: {}", demos_path.string());

			// they might not have a demo yet
			if (!utils::io::directory_exists(demos_path))
			{
				utils::io::create_directory(demos_path);
			}

			ShellExecuteW(
				nullptr,
				L"open",
				demos_path.wstring().c_str(),
				nullptr,
				nullptr,
				SW_SHOWNORMAL
			);
		}
	}

	class component final : public component_interface
	{
	public:
		void on_startup() override
		{
			const auto max_hours = 12;
			const auto max_minutes = 60;
			const auto max_seconds = 60;

			game::funcs::Dvar_RegisterInt("pl_jumpHours",	0, 0, max_hours, game::structs::DVAR_ARCHIVE, "");
			game::funcs::Dvar_RegisterInt("pl_jumpMinutes",	0, 0, max_minutes, game::structs::DVAR_ARCHIVE, "");
			game::funcs::Dvar_RegisterInt("pl_jumpSeconds",	0, 0, max_seconds, game::structs::DVAR_ARCHIVE, "");
		}

		void register_settings() override
		{
			static auto* demos = new settings::Category("Demos");
			settings::register_category(demos);

			// short tutorial
			{
				static auto* text_tut = new settings::Text(
					"A demo allows you to have the game record itself, so if you ever lose gameplay, then you have a backup.\n\n"

					"Demo files will not take up much space on their own, a full game to reset is only a few gigabytes.\n"
					"You'll want to save the demo file for your game somewhere safe.\n\n"

					"To play back a demo, go to the main menu, open the console and type \"demo [file name]\", then press Enter.\n"
					"NOTE: You may want to set \"fx_enable\" to 0 in the console before skipping around in a demo to avoid a game crash.\n"
					"Example: \"demo my_first_demo\"",
					{
						1.0f,
						200.0f / 255.0f,
						55.0f / 255.0f,
						0.85f
					}
				);
				settings::register_setting(text_tut, demos);
			}

			// manual recording
			{
				static auto* recording_sep = new settings::Separator("Recording Options");
				settings::register_setting(recording_sep, demos);

				// auto record
				{
					static auto* auto_record = new settings::Toggle(
						"Record Automatically (Recommended)",
						"Will automatically record demos.",
						"cl_autodemorecord"
					);

					settings::register_setting(auto_record, demos);
				}

				// open demos folder
				{
					static auto* demos_folder = new settings::Button(
						"Open Demos Folder",
						"",
						open_demos_folder
					);
					settings::register_setting(demos_folder, demos);
				}

				// start
				{
					static auto* start_rec = new settings::Button(
						"Start Recording",
						"Starts recording a new demo.",
						start_recording
					);
					settings::register_setting(start_rec, demos);
				}

				// stop
				{
					static auto* stop_rec = new settings::Button(
						"Stop Recording",
						"Stops recording the current demo.",
						stop_recording
					);
					settings::register_setting(stop_rec, demos);
				}
			}

			// viewing
			{
				static auto* recording_sep = new settings::Separator("Watching Options");
				settings::register_setting(recording_sep, demos);

				// pause
				{
					static auto* pause = new settings::Toggle(
						"Pause",
						"Will pause the current demo you are watching.",
						"cl_pauseDemo"
					);
					settings::register_setting(pause, demos);
				}

				// jump pos
				{
					// hours
					{
						static auto* hours = new settings::Slider(
							"Skip Hours",
							"",
							"pl_jumpHours"
						);
						settings::register_setting(hours, demos);
					}

					// minutes
					{
						static auto* minutes = new settings::Slider(
							"Skip Minutes",
							"",
							"pl_jumpMinutes"
						);
						settings::register_setting(minutes, demos);
					}

					// seconds
					{
						static auto* seconds = new settings::Slider(
							"Skip Seconds",
							"",
							"pl_jumpSeconds"
						);
						settings::register_setting(seconds, demos);
					}

					// skip
					{
						static auto* jump = new settings::Button(
							"Skip Ahead",
							"Will jump ahead in the current demo you are watching, based on the time you set above.",
							skip_in_demo
						);
						settings::register_setting(jump, demos);
					}
				}
			}
		}

		setting_priority settings_priority() const override
		{
			return setting_priority::demos;
		}
	};
}

REGISTER_COMPONENT(components::demos::component)
