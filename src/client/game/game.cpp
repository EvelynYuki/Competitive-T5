#include <std_include.hpp>

#include "game.hpp"

#include <utils/flags.hpp>
#include <utils/finally.hpp>

namespace game
{
	Font_s* bigDevFont = nullptr;
	Font_s* smallDevFont = nullptr;
	Font_s* extraBigFont = nullptr;
	Font_s* bigFont = nullptr;
	Font_s* boldFont = nullptr;
	Font_s* smallFont = nullptr;

	namespace
	{
		Font_s* __cdecl R_RegisterFont(const char* name, int imageTrack)
		{
			if (GetDvarInt("useFastFile") == 1)
			{
				return R_RegisterFont_FastFile(name, imageTrack);
			}
			else
			{
				return R_RegisterFont_LoadObj(name, imageTrack);
			}
		}
	}

	void init_fonts()
	{
		bigDevFont = R_RegisterFont("fonts/bigDevFont", 1);
		smallDevFont = R_RegisterFont("fonts/smallDevFont", 1);
		extraBigFont = R_RegisterFont("fonts/extrabigfont", 1);
		bigFont = R_RegisterFont("fonts/bigfont", 1);
		boldFont = R_RegisterFont("fonts/boldfont", 1);
		smallFont = R_RegisterFont("fonts/smallfont", 1);
	}

	float get_str_width(const char* text, float scale)
	{
		float str_width = 0.0f;
		for (int i = 0; text[i] != '\0'; ++i)
		{
			str_width += 9.0f;
		}

		return str_width * scale;
	}

	std::string label_text(std::string text, std::string label)
	{
		// vanilla t5 labels toggle dvar
		if (GetDvarInt("cg_drawFPSLabels") == 0)
		{
			return text;
		}

		// t5m reverse labels toggle dvar
		if (GetDvarInt("cg_reverseLabels") == 1)
		{
			text = text + " " + label;
		}
		else
		{
			text = label + ": " + text;
		}

		return text;
	}

	void draw_text(const char* text, Font_s* font, float x, float y,
		float scale, const float color[4], bool shadow)
	{
		if (!font)
		{
			return;
		}

		// draw normal text
		game::R_AddCmdDrawText(
			text,
			std::numeric_limits<int>::max(),
			font,
			x,
			y * scale,
			scale,
			scale,
			0.0,
			color,
			0
		);

		// draw text shadow
		if (shadow)
		{
			float color[4] = { 0.0f, 0.0f, 0.0f, 0.1f };
			game::R_AddCmdDrawText(
				text,
				std::numeric_limits<int>::max(),
				font,
				x + 1,
				(y * scale) + 1,
				scale,
				scale,
				0.0,
				color,
				0
			);
		}
	}

	void draw_centered_text(const char* text, Font_s* font, float x, float y,
		float scale, const float color[4], bool shadow)
	{
		x -= get_str_width(text, scale);
		draw_text(text, font, x, y, scale, color, shadow);
	}

	float CG_CornerDebugPrint(
		float x,
		float y,
		const char* text,
		const char* label
	)
	{
		int delta;
		int textDelta;
		int yDelta;
		int labelDelta;

		float color[4] = { 1.0f, 1.0f, 1.0f, 0.8f };
		game::ScreenPlacement* scrPlaceFull = (game::ScreenPlacement*)0xC78E18;
		game::dvar_t* cg_drawFPSLabels = game::GetDvar("cg_drawFPSLabels");
		float scale = 0.75f;
		float label_width = game::R_TextWidth(label, 0, game::smallDevFont) * scale;

		if (cg_drawFPSLabels->current.enabled)
		{
			textDelta = CG_DrawDevString(
				scrPlaceFull,
				x - label_width,
				y,
				scale,
				scale,
				text,
				color,
				6,
				smallDevFont
			);
			labelDelta = CG_DrawDevString(
				scrPlaceFull,
				x - label_width,
				y,
				scale,
				scale,
				label,
				color,
				5,
				smallDevFont
			);

			if (textDelta < labelDelta)
			{
				delta = labelDelta;
			}
			else
			{
				delta = textDelta;
			}

			yDelta = delta;
		}
		else
		{
			yDelta = CG_DrawDevString(scrPlaceFull, x, y, scale, scale, text, color, 6, smallDevFont);
		}

		return (float)yDelta * scale;
	}

	int get_free_variables()
	{
		int offset = 0x60000;
		DWORD base_address = *reinterpret_cast<DWORD*>(SCR_VAR_PUB_ADDY);

		// is the base address valid?
		if (base_address)
		{
			DWORD entry_address = base_address + offset + 0x18;
			int free_variables = 0;

			// limit of vars is 65533
			for (int i = 0; i < VAR_MAX; ++i)
			{
				unsigned int variable_value_w = *reinterpret_cast<unsigned int*>(entry_address);
				unsigned char variable_value_w_lsb = variable_value_w & 0xff;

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

	std::string time_til_reset()
	{
		int snapshot_entities = *Num_SnapshotEntities;
		int current_entities = *G_CurrentEntities;

		// total time til reset estimate
		if (current_entities != 0)
		{
			int total_seconds = ((0x7fffffff - snapshot_entities) / 0x14) / current_entities;
			int hours = total_seconds / 3600;
			int minutes = (total_seconds / 60) % 60;
			int seconds = total_seconds % 60;

			std::ostringstream oss;
			oss << std::setw(2) << std::setfill('0') << hours << ":"
				<< std::setw(2) << std::setfill('0') << minutes << ":"
				<< std::setw(2) << std::setfill('0') << seconds;
			std::string time_til_reset = oss.str();

#if T5M_DEBUG == 2
			time_til_reset = "999:99:99";
#endif

			return time_til_reset;
		}

		return "";
	}

	std::string level_time_str()
	{
		int level_time = *G_LevelTime;

		if (level_time == 0)
		{
			return "0";
		}

		auto time = static_cast<int64_t>(level_time) * 500000LL;
		auto total_ms = time / 10000;

		int hours = static_cast<int>(total_ms / (1000 * 60 * 60));
		int minutes = static_cast<int>((total_ms % (1000 * 60 * 60)) / (1000 * 60));
		int seconds = static_cast<int>((total_ms % (1000 * 60)) / 1000);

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

		return std::string(buffer);
	}

	std::string level_time_ms_str()
	{
		int level_time = *G_LevelTime;

		if (level_time == 0)
		{
			return "00";
		}

		auto time = static_cast<int64_t>(level_time) * 500000LL;
		auto total_ms = time / 10000;
		int milliseconds = static_cast<int>((total_ms % 1000) / 10); // Two digits

		char buffer[1025];
		sprintf_s(buffer, "%02d", milliseconds);
		return std::string(buffer);
	}

	bool add_dvar_flags(dvar_t* dvar, int flags_to_add)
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

	bool remove_dvar_flags(dvar_t* dvar, int flags_to_remove)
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
		int map = *game::G_LevelId;
		return map != 0 && map != -1 && map != 5;
	}
}