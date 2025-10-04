#include <std_include.hpp>

#include <game/game.hpp>
#include <components/config/dvars.hpp>

#include <utils/string.hpp>
#include <utils/flags.hpp>
#include <utils/finally.hpp>

namespace game
{
	Font_s* get_optional_font(const dvar_s* dvar)
	{
		const int font = dvar->current.integer;

		switch (font)
		{
		case 0:
			return bigDevFont;
		case 1:
			return smallDevFont;
		case 2:
			return extraBigFont;
		case 3:
			return bigFont;
		case 4:
			return boldFont;
		case 5:
			return normalFont;
		case 6:
			return smallFont;
		default:
			return normalFont;
		}
	}

	// because the original crashes if font is nullptr
	int R_TextHeight(const Font_s* font)
	{
		if (!font)
		{
			return 0;
		}
		return font->pixelHeight;
	}

	const char* label_text(const char* text, const char* label)
	{
		static char buffer[128];

		if (Dvar_GetInt("cg_drawFPSLabels") == 0)
		{
			return text;
		}

		if (dvars::cg_reverseLabels->current.enabled)
		{
			snprintf(buffer, sizeof(buffer), "%s %s", text, label);
		}
		else
		{
			snprintf(buffer, sizeof(buffer), "%s: %s", label, text);
		}

		return buffer;
	}

	void draw_text(
		const char* text,
		Font_s* font,
		const float x,
		const float y,
		const float scale,
		const float color[4],
		const bool shadow
	)
	{
		if (!font)
		{
			return;
		}

		// draw text shadow
		if (shadow)
		{
			constexpr float shadow_color[4] = { 0.0f, 0.0f, 0.0f, 0.2f };
			R_AddCmdDrawText(
				text,
				std::numeric_limits<int>::max(),
				font,
				x + 1,
				y + 1,
				scale,
				scale,
				0.0,
				shadow_color,
				0
			);
		}

		// draw normal text
		R_AddCmdDrawText(
			text,
			std::numeric_limits<int>::max(),
			font,
			x,
			y,
			scale,
			scale,
			0.0,
			color,
			0
		);
	}

	float draw_corner_text(const float y, const char* text)
	{
		constexpr float scale = 0.75f;
		constexpr float color[4] = { 1.0f, 1.0f, 1.0f, 0.90f };
		
		ScreenPlacement* scrPlaceFull = reinterpret_cast<ScreenPlacement*>(0xC78E18);

		// base the x off the screen placement and debug corner offset
		const float x = scrPlaceFull->virtualViewableMax[0] - scrPlaceFull->virtualViewableMin[0]
			+ cg_debugInfoCornerOffset->current.value;

		// draw the text
		return CG_DrawDevString(scrPlaceFull, x, y, scale, scale, text, color, 6, smallDevFont) * scale;
	}

	int get_free_variables()
	{
		const DWORD base_address = *reinterpret_cast<DWORD*>(SCR_VAR_GLOB_ADDY);

		// is the base address valid?
		if (base_address)
		{
			constexpr int offset = 0x60000;
			DWORD entry_address = base_address + offset + 0x18;
			int free_variables = 0;

			// limit of vars is 65533
			for (int i = 0; i < VAR_MAX; ++i)
			{
				const unsigned int variable_value_w = *reinterpret_cast<unsigned int*>(entry_address);
				const unsigned char variable_value_w_lsb = variable_value_w & 0xff;

				// make sure its actually free
				if ((variable_value_w_lsb & 0x60) == VAR_STAT_FREE)
				{
					++free_variables;
				}

				// increase to the next var
				entry_address += 0x10;
			}

			return free_variables;
		}

		// uh
		return -1;
	}

	int get_num_ents()
	{
		int current_ent = 0x1A7981C;
		int index = 0;
		int active_ents = 0;

		while (index < *G_EntitiesAllocated)
		{
			// check if the entity is actually valid
			if (*reinterpret_cast<int*>(current_ent - 71) != 0)
			{
				active_ents++;
			}

			current_ent += 844;
			index++;
		}

		return active_ents;
	}

	int get_claymore_count()
	{
		int current_ent = 0x1A7981C;
		int ent_count = 0;
		int claymores = 0;

		while (ent_count < *G_EntitiesAllocated)
		{
			// check if the entity is actually valid
			// also check the entity type for 4
			// this does also take grenades into account but its mostly claymores
			if (*reinterpret_cast<int*>(current_ent - 71) != 0
				&& *reinterpret_cast<uint16_t*>(current_ent - 102) == 4)
			{
				claymores++;
			}

			current_ent += 844;
			ent_count++;
		}

		return claymores;
	}

	const char* get_reset_estimate()
	{
		static char time_str[128]; // just in case the game decides to go wonky

		const int snapshot_entities = *Num_SnapshotEntities;
		const int current_entities = *G_CurrentEntities;

		if (current_entities != 0)
		{
			const int total_seconds = (0x7fffffff - snapshot_entities) / 0x14 / current_entities;
			const int hours = total_seconds / 3600;
			const int minutes = total_seconds / 60 % 60;
			const int seconds = total_seconds % 60;
			snprintf(time_str, sizeof(time_str), "%02d:%02d:%02d", hours, minutes, seconds);

			return time_str;
		}

		return "";
	}

	const char* get_blackscreen_estimate()
	{
		// do calculations here
		const uintptr_t ms_left = 2147483648U - *Com_FrameTime;
		const int total_ms = static_cast<int>(ms_left);
		const int hours = total_ms / (1000 * 60 * 60);
		const int minutes = total_ms / (1000 * 60) % 60;
		const int seconds = total_ms / 1000 % 60;
		
		// put it in the str
		static char time_str[128];
		snprintf(time_str, sizeof(time_str), "%02d:%02d:%02d", hours, minutes, seconds);

		return time_str;
	}


	std::string get_formatted_time(bool draw_ms)
	{
		const int level_time = *G_LevelTime;

		// we don't need to calculate anything if the level isnt valid
		if (level_time == 0)
		{
			return { draw_ms ? "0.00" : "0:00" };
		}

		const auto time = static_cast<int64_t>(level_time) * 500000LL;
		const auto total_ms = time / 10000;
		const int hours = static_cast<int>(total_ms / (1000 * 60 * 60));
		const int minutes = static_cast<int>(total_ms % (1000 * 60 * 60) / (1000 * 60));
		const int seconds = static_cast<int>(total_ms % (1000 * 60) / 1000);

		static char buffer[128];
		if (hours > 0)
		{
			sprintf_s(buffer, "%d:%02d:%02d", hours, minutes, seconds);
		}
		else if (minutes > 0)
		{
			sprintf_s(buffer, "%d:%02d", minutes, seconds);
		}
		else
		{
			sprintf_s(buffer, draw_ms ? "%d" : "0:%02d", seconds);
		}

		return { buffer };
	}

	std::string get_formatted_time_ms(bool draw_ms)
	{
		const int level_time = *G_LevelTime;

		// don't need to calculate if its still 0
		if (level_time == 0)
		{
			return { draw_ms ? "" : "00" };
		}

		const auto time = static_cast<int64_t>(level_time) * 500000LL;
		const auto total_ms = time / 10000;
		const int milliseconds = static_cast<int>(total_ms % 1000 / 10); // 2 digits

		static char buffer[128];
		sprintf_s(buffer, "%02d", milliseconds);

		return { buffer };
	}

	std::string get_map_name()
	{
		const auto* map_name = game::Dvar_GetString("mapname");

		if (!map_name)
		{
			return "";
		}

		return map_name;
	}

	std::string get_dvar_type_str(dvarType_t type)
	{
		std::string type_str{};

		switch (type)
		{
		case game::DVAR_TYPE_BOOL:              type_str = "DVAR_TYPE_BOOL"; break;
		case game::DVAR_TYPE_FLOAT:             type_str = "DVAR_TYPE_FLOAT"; break;
		case game::DVAR_TYPE_FLOAT_2:           type_str = "DVAR_TYPE_FLOAT_2"; break;
		case game::DVAR_TYPE_FLOAT_3:           type_str = "DVAR_TYPE_FLOAT_3"; break;
		case game::DVAR_TYPE_FLOAT_4:           type_str = "DVAR_TYPE_FLOAT_4"; break;
		case game::DVAR_TYPE_INT:               type_str = "DVAR_TYPE_INT"; break;
		case game::DVAR_TYPE_ENUM:              type_str = "DVAR_TYPE_ENUM"; break;
		case game::DVAR_TYPE_STRING:            type_str = "DVAR_TYPE_STRING"; break;
		case game::DVAR_TYPE_COLOR:             type_str = "DVAR_TYPE_COLOR"; break;
		case game::DVAR_TYPE_INT64:             type_str = "DVAR_TYPE_INT64"; break;
		case game::DVAR_TYPE_LINEAR_COLOR_RGB:  type_str = "DVAR_TYPE_LINEAR_COLOR_RGB"; break;
		case game::DVAR_TYPE_COLOR_XYZ:         type_str = "DVAR_TYPE_COLOR_XYZ"; break;
		case game::DVAR_TYPE_COUNT:             type_str = "DVAR_TYPE_COUNT"; break;
		default:                                type_str = "UNKNOWN_DVAR_TYPE"; break;
		}

		return type_str;
	}

	bool is_paused()
	{
		return game::Dvar_GetInt("cl_paused") == 1;
	}

	bool is_sv_running()
	{
		game::dvar_s* sv_running = game::Dvar_FindVar("sv_running");
		return sv_running && sv_running->current.enabled;
	}
}