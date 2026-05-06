#include <std_include.hpp>

#ifndef CT5_LITE
#include "updater.hpp"
#include "watermark.hpp"
#include "renderer.hpp"

#include <utils/http.hpp>
#include <utils/thread.hpp>

#define BASE_URL L"https://gitlab.com/EvelynYuki/Competitive-T5"
#define UPDATE_BRANCH BASE_URL L"/-/raw/main"
#define UPDATE_FILE UPDATE_BRANCH L"/source/version.txt"

namespace updater
{
	bool update_available = false;
	std::thread update_check_thread;

	namespace
	{
		void draw_update_text()
		{
			if (!update_available)
			{
				return;
			}

			// so we don't annoy people
			if (!watermark::should_draw())
			{
				return;
			}

			game::Font_s* font = game::rendering::smallFont;
			if (!font)
			{
				return;
			}

			constexpr float color[4] = { 0.8f, 0.8f, 0.0f, 0.5f };
			constexpr auto* text = "A new plugin update is available!\nOpen the CT5 menu to download.";
			constexpr auto scale = 0.8f;

			const auto max_chars = std::strlen(text);
			const auto width = game::R_TextWidth(text, max_chars, font) * scale;
			const auto height = font->pixelHeight * scale;
			const auto x = (*game::WindowWidth - width) - 10.0f;
			const auto y = height + 50.0f;

			game::rendering::text(text, font, x, y, scale, color, false, false, 0.0f, game::rendering::TEXT_STYLE_SHADOW_NORMAL);
		}

		void check_for_updates()
		{
			const auto cache_str = utils::http::get_cache_buster();
			const auto cache_buster = std::wstring(cache_str.begin(), cache_str.end());
			const auto file = UPDATE_FILE + cache_buster;

			const auto remote_revision = utils::http::get_data(file);
			const std::string local_revision = GIT_REVISION_STR;

			if (remote_revision != local_revision)
			{
				update_available = true;
				LOG_WARN("Outdated revision, latest is {}", remote_revision);
			}
		}
	}

	class component final : public component_interface
	{
	public:
		void on_startup() override
		{
			renderer::add(draw_update_text);

			update_check_thread = utils::thread::create_named_thread("CT5 Updater", []
			{
				try
				{
					check_for_updates();
				}
				catch (const std::exception& e)
				{
					LOG_ERROR("Failed to check for updates: {}", e.what());
				}
			});
		}

		void on_shutdown() override
		{
			if (update_check_thread.joinable())
			{
				update_check_thread.join();
			}
		}

		virtual component_priority priority() const
		{
			return component_priority::high;
		}
	};
}

REGISTER_COMPONENT(updater::component)
#endif
