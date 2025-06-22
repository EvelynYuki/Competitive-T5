#include <std_include.hpp>

#include "game.hpp"

#include <utils/string.hpp>
#include <utils/flags.hpp>
#include <utils/finally.hpp>

namespace game
{
	namespace fonts
	{
		Font_s* bigDevFont = nullptr;
		Font_s* smallDevFont = nullptr;
		Font_s* extraBigFont = nullptr;
		Font_s* bigFont = nullptr;
		Font_s* boldFont = nullptr;
		Font_s* normalFont = nullptr;
		Font_s* smallFont = nullptr;
	}

	void init_fonts()
	{
		fonts::bigDevFont = R_RegisterFont("fonts/bigDevFont", 1);
		fonts::smallDevFont = R_RegisterFont("fonts/smallDevFont", 1);
		fonts::extraBigFont = R_RegisterFont("fonts/extrabigfont", 1);
		fonts::bigFont = R_RegisterFont("fonts/bigfont", 1);
		fonts::boldFont = R_RegisterFont("fonts/boldfont", 1);
		fonts::smallFont = R_RegisterFont("fonts/smallfont", 1);
		fonts::normalFont = R_RegisterFont("fonts/normalfont", 1);
	}

	Font_s* get_optional_font(const char* dvar_name)
	{
		const char* font = GetDvarString(dvar_name);

		if (utils::string::compare(font, "Large Debug"))
		{
			return fonts::bigDevFont;
		}
		else if (utils::string::compare(font, "Small Debug"))
		{
			return fonts::smallDevFont;
		}
		else if (utils::string::compare(font, "Extra Large"))
		{
			return fonts::extraBigFont;
		}
		else if (utils::string::compare(font, "Large"))
		{
			return fonts::bigFont;
		}
		else if (utils::string::compare(font, "Bold"))
		{
			return fonts::boldFont;
		}
		else if (utils::string::compare(font, "Normal"))
		{
			return fonts::normalFont;
		}
		else if (utils::string::compare(font, "Small"))
		{
			return fonts::smallFont;
		}

		// in case they set it to some random garbage
        return fonts::normalFont;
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

		if (GetDvarInt("cg_drawFPSLabels") == 0)
		{
			return text;
		}

		if (GetDvarInt("cg_reverseLabels") == 1)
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
		
		auto* scrPlaceFull = reinterpret_cast<ScreenPlacement*>(0xC78E18);
		const auto* cg_debugInfoCornerOffset = GetDvar("cg_debugInfoCornerOffset");

		// base the x off the screen placement and debug corner offset
		const float x = scrPlaceFull->virtualViewableMax[0] - scrPlaceFull->virtualViewableMin[0]
			+ cg_debugInfoCornerOffset->current.value;

		// draw the text
		return CG_DrawDevString(scrPlaceFull, x, y, scale, scale, text, color, 6, fonts::smallDevFont) * scale;
	}

	int get_free_variables()
	{
		const DWORD base_address = *reinterpret_cast<DWORD*>(SCR_VAR_PUB_ADDY);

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
		int index = 0;
		int ent_count = 0;

		while (index < *G_EntitiesAllocated)
		{
			// check if the entity is actually valid
			// also check the entity type for 4
			// this does also take grenades into account but its mostly claymores
			if (*reinterpret_cast<int*>(current_ent - 71) != 0
				&& *reinterpret_cast<uint16_t*>(current_ent - 102) == 4)
			{
				ent_count++;
			}

			current_ent += 844;
			index++;
		}

		return ent_count;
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


	std::string level_time_str()
	{
		const int level_time = *G_LevelTime;

		if (level_time == 0)
		{
			return { "0" };
		}

		const auto time = static_cast<int64_t>(level_time) * 500000LL;
		const auto total_ms = time / 10000;
		const int hours = static_cast<int>(total_ms / (1000 * 60 * 60));
		const int minutes = static_cast<int>(total_ms % (1000 * 60 * 60) / (1000 * 60));
		const int seconds = static_cast<int>(total_ms % (1000 * 60) / 1000);

		char buffer[1025];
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
			sprintf_s(buffer, "%d", seconds);
		}

		return { buffer };
	}

	std::string level_time_ms_str()
	{
		const int level_time = *G_LevelTime;

		if (level_time == 0)
		{
			return { "00" };
		}

		const auto time = static_cast<int64_t>(level_time) * 500000LL;
		const auto total_ms = time / 10000;
		const int milliseconds = static_cast<int>(total_ms % 1000 / 10); // 2 digits

		char buffer[1025];
		sprintf_s(buffer, "%02d", milliseconds);

		return { buffer };
	}

	bool add_dvar_flags(dvar_s* dvar, const int flags_to_add)
	{
		if (!dvar)
		{
			return false;
		}

		DWORD old_protect;
		if (VirtualProtect(&dvar->flags, sizeof(dvar->flags), PAGE_EXECUTE_READWRITE, &old_protect))
		{
			dvar->flags |= flags_to_add;
			VirtualProtect(&dvar->flags, sizeof(dvar->flags), old_protect, &old_protect);
		}
		else
		{
			return false;
		}

		return true;
	}

	bool remove_dvar_flags(dvar_s* dvar, const int flags_to_remove)
	{
		if (!dvar)
		{
			return false;
		}

		DWORD old_protect;
		if (VirtualProtect(&dvar->flags, sizeof(dvar->flags), PAGE_EXECUTE_READWRITE, &old_protect))
		{
			dvar->flags &= ~flags_to_remove;
			VirtualProtect(&dvar->flags, sizeof(dvar->flags), old_protect, &old_protect);
		}
		else
		{
			return false;
		}

		return true;
	}

	bool in_zombies_map()
	{
		const int map = *G_LevelID;
		return map != 0 && map != -1 && map != 5;
	}

	void set_mouse_control(const bool state)
	{
		static auto in_mouse = reinterpret_cast<int**>(0x0276C098);
		static auto b_in_mouse = reinterpret_cast<bool*>(0x0276C0C1);

		*(*in_mouse + 0x18) = state;
		*b_in_mouse = state;
	}
}