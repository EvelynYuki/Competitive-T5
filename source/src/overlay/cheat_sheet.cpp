#include <std_include.hpp>

#include "overlay/style.hpp"
#include "cheat_sheet.hpp"

#include "components/rounds.hpp"
#include "components/round_sph.hpp"
#include "components/overlay.hpp"
#include "components/game_timer.hpp"

#include <utils/timer.hpp>

namespace cheat_sheet
{
	using namespace components;

	static nuke_times_t nuke_times =
	{
		// solo
		{
			{ "1", "10.5" },
			{ "2", "14" },
			{ "3", "22.8" },
			{ "4", "30.6" },
			{ "5", "40.25" },
			{ "6", "42.9" },
			{ "7", "41.85" },
			{ "8", "40.5" },
			{ "9", "40.6" },
			{ "10", "43.2" },
			{ "11", "42.9" },
			{ "12", "43.75" },
			{ "13", "45.6" },
			{ "14", "46" },
			{ "15", "47.3" },
			{ "16", "48.3" },
			{ "17", "49" },
			{ "18", "49.4" },
			{ "19", "49.5" },
			{ "20", "50.15" },
			{ "21", "49.6" },
			{ "22", "52.8" },
			{ "23", "52.5" },
			{ "24", "51.8" },
			{ "25", "55.3" },
			{ "26", "53.95" },
			{ "27", "57.2" },
			{ "28", "55.8" },
			{ "29", "58.8" },
			{ "30", "57.2" },
			{ "31", "59.95" },
			{ "32", "57.5" },
			{ "33", "1:00.5" },
			{ "34", "57.15" },
			{ "35", "59.85" },
		},

		// 2p
		{
			{ "1", "12.3" },
			{ "2", "15.6" },
			{ "3", "25.9" },
			{ "4", "35" },
			{ "5", "44.2" },
			{ "6", "48" },
			{ "7", "46.5" },
			{ "8", "46.4" },
			{ "9", "46.2" },
			{ "10", "53.3" },
			{ "11", "55" },
			{ "12", "57.6" },
			{ "13", "1:00.95" },
			{ "14", "1:03.8" },
			{ "15", "1:06.15" },
			{ "16", "1:09" },
			{ "17", "1:11.25" },
			{ "18", "1:12.9" },
			{ "19", "1:13.95" },
			{ "20", "1:16" },
			{ "21", "1:16.5" },
			{ "22", "1:22.5" },
			{ "23", "1:22.6" },
			{ "24", "1:21.9" },
			{ "25", "1:27.75" },
			{ "26", "1:26.4" },
			{ "27", "1:32.4" },
			{ "28", "1:30.2" },
			{ "29", "1:35.7" },
			{ "30", "1:32.5" },
			{ "31", "1:37.5" },
			{ "32", "1:33.15" },
			{ "33", "1:38.55" },
			{ "34", "1:32.4" },
			{ "35", "1:37.2" },
		},

		// 3p
		{
			{ "1", "16.4" },
			{ "2", "17.55" },
			{ "3", "31.45" },
			{ "4", "42" },
			{ "5", "52.7" },
			{ "6", "59.2" },
			{ "7", "58.5" },
			{ "8", "1:00.9" },
			{ "9", "1:01.6" },
			{ "10", "1:16.7" },
			{ "11", "1:22.5" },
			{ "12", "1:28.8" },
			{ "13", "1:35.45" },
			{ "14", "1:42.3" },
			{ "15", "1:49.2" },
			{ "16", "1:55" },
			{ "17", "2:00.65" },
			{ "18", "2:05.1" },
			{ "19", "2:09.2" },
			{ "20", "2:13.6" },
			{ "21", "2:15.75" },
			{ "22", "2:27.75" },
			{ "23", "2:29.1" },
			{ "24", "2:29.5" },
			{ "25", "2:41.2" },
			{ "26", "2:39.6" },
			{ "27", "2:51" },
			{ "28", "2:47.75" },
			{ "29", "2:58.75" },
			{ "30", "2:53.5" },
			{ "31", "3:04" },
			{ "32", "2:55.95" },
			{ "33", "3:06.75" },
			{ "34", "2:55.6" },
			{ "35", "3:05.6" },
		},

		// 4p
		{
			{ "1", "18.45" },
			{ "2", "21.45" },
			{ "3", "37" },
			{ "4", "49" },
			{ "5", "1:01.2" },
			{ "6", "1:10.4" },
			{ "7", "1:12" },
			{ "8", "1:13.95" },
			{ "9", "1:17" },
			{ "10", "1:40.1" },
			{ "11", "1:50" },
			{ "12", "2:00" },
			{ "13", "2:11.1" },
			{ "14", "2:20.8" },
			{ "15", "2:31.2" },
			{ "16", "2:41" },
			{ "17", "2:50.05" },
			{ "18", "2:57.3" },
			{ "19", "3:04.45" },
			{ "20", "3:11.2" },
			{ "21", "3:15.75" },
			{ "22", "3:33" },
			{ "23", "3:35.6" },
			{ "24", "3:37.1" },
			{ "25", "3:54" },
			{ "26", "3:52.8" },
			{ "27", "4:09.6" },
			{ "28", "4:05.3" },
			{ "29", "4:22.35" },
			{ "30", "4:14.5" },
			{ "31", "4:30.5" },
			{ "32", "4:18.75" },
			{ "33", "4:34.95" },
			{ "34", "4:18.8" },
			{ "35", "4:33.6" },
		}
	};

	static std::vector<table_entry_t> claymores_per_round =
	{
		{ "30-33",	"2" },
		{ "34-39",	"3" },
		{ "40-43",	"4" },
		{ "44-46",	"5" },
		{ "47-49",	"6" },
		{ "50-51",	"7" },
		{ "52-53",	"8" },
		{ "54",		"9" },
		{ "55-56",	"10" },
		{ "57",		"11" },
		{ "58",		"12" },
		{ "59",		"13" },
		{ "60-61",	"14" },
		{ "62",		"15" },
		{ "63",		"17" },
		{ "64",		"18" },
		{ "65",		"21" },
		{ "66",		"22" },
		{ "67",		"24" },
		{ "68",		"26" },
		{ "69",		"28" },
		{ "70",		"31" },
		{ "71",		"33" },
		{ "72",		"36" },
		{ "73",		"39" },
		{ "74",		"42" },
		{ "75",		"46" },
	};

	static std::vector<table_entry_t> insta_work_rounds =
	{
		{ "139", "sheet.1_shot" },
		{ "147", "sheet.1_shot" },
		{ "148", "sheet.1_shot" },
		{ "154", "sheet.2_shots" },
		{ "155", "sheet.1_shot" },
		{ "161", "sheet.2_shots" },
	};

	static std::vector<table_entry_t> scav_per_round =
	{
		{ "1-33",	"sheet.1_shot" },
		{ "34-41",	"sheet.2_shots" },
		{ "42-45",	"sheet.3_shots" },
		{ "46-48",	"sheet.4_shots" },
		{ "49-50",	"sheet.5_shots" },
		{ "51-52",	"sheet.6_shots" },
		{ "53-54",	"sheet.7_shots" },
		{ "55",		"sheet.8_shots" },
		{ "56-57",	"sheet.9_shots" },
		{ "58-59",	"sheet.11_shots" },
		{ "60-61",	"sheet.13_shots" },
		{ "62-63",	"sheet.15_shots" },
		{ "64-65",	"sheet.18_shots" },
		{ "66-67",	"sheet.22_shots" },
		{ "68-69",	"sheet.27_shots" },
		{ "70-71",	"sheet.32_shots" },
		{ "72-73",	"sheet.39_shots" },
		{ "74-75",	"sheet.47_shots" },
		{ "76-77",	"sheet.57_shots" },
		{ "78",		"sheet.69_shots" },
	};

	std::set<int> insta_rounds =
	{
		163, 165, 167, 169,
		171, 173, 175, 177, 179,
		181, 183, 185, 188, 189,
		191, 194, 196, 197, 199,
		202, 204, 205, 207,
		210, 211, 214, 216, 217, 219,
		222, 224, 225, 228, 229,
		231, 234, 236, 237, 239,
		242, 243, 246, 248, 249,
		252, 253, 255, 258, 259,
		262, 264, 265
	};

	static const char* const pull_trap_note = "sheet.trap_leak";

	static const std::vector<const char*> global_box_error_factors =
	{
		"sheet.variable_limit",
		"sheet.dlc_versions",
		"sheet.box_hit",
		"sheet.m16",
		"sheet.launcher",
		"sheet.claymore",
		"sheet.fall_damage",
		"sheet.bullet_points",
		"sheet.attraction",
	};

	static const std::vector<contributor_group_t> map_box_error_factors =
	{
		{
			"sheet.kino",
			{
				"sheet.mannequin",
			}
		},
		{
			"sheet.call_of_the_dead",
			{
				"sheet.zombie_zipline",
				"sheet.zombie_water",
			}
		},
		{
			"sheet.shang",
			{
				"sheet.monkeys",
			}
		},
		{
			"sheet.shi_no_numa",
			{
				"sheet.flogger",
				"sheet.zipline",
				pull_trap_note,
			}
		},
		{
			"sheet.der_riese",
			{
				pull_trap_note,
				"sheet.fly_trap",
			}
		},
		{
			"sheet.verruckt",
			{
				pull_trap_note,
			}
		},
	};

	static const std::vector<const char*> box_error_misinformation =
	{
		"sheet.hud",
		"sheet.semtex",
		"sheet.centrifuge",
	};

	static const std::vector<map_record_t> reset_times =
	{
		{ "sheet.kino_der_toten", "sheet.latest", "76:00", "76:01:49", "sheet.novas" },
		{ "", "1.0 - 1.1", "sheet.around_78_00", "sheet.n_a", "" },
		{ "sheet._five", "sheet.latest", "71:00", "70:57:00", "" },
		{ "", "1.0 - 1.1", "sheet.around_74_00", "sheet.n_a", "" },
		{ "sheet.ascension", "sheet.latest", "70:20", "70:50:58", "" },
		{ "", "1.2", "sheet.untested", "sheet.n_a", "" },
		{ "sheet.call_of_the_dead", "sheet.latest", "78:15", "77:33:29", "sheet.cotd_reset" },
		{ "", "1.4", "sheet.untested", "sheet.n_a", "" },
		{ "sheet.shang", "sheet.latest", "68:45", "70:12:34", "sheet.shang_reset" },
		{ "", "1.6", "sheet.untested", "sheet.n_a", "" },
		{ "sheet.moon", "sheet.latest", "77:00", "77:01:31", "" },
		{ "", "1.9", "sheet.untested", "sheet.n_a", "" },
		{ "sheet.verruckt", "sheet.latest", "85:00", "84:57:45", "" },
		{ "", "1.9", "sheet.untested", "sheet.n_a", "" },
		{ "sheet.shi_no_numa", "sheet.latest", "sheet.around_100_00_00", "98:47:48", "" },
		{ "", "1.9", "sheet.untested", "sheet.n_a", "" },
		{ "sheet.der_riese", "sheet.latest", "77:40-77:45", "77:26:19", "" },
		{ "", "1.9", "sheet.untested", "sheet.n_a", "" },
	};

	static const std::vector<map_record_t> box_error_records =
	{
		{ "sheet.kino_der_toten", "sheet.latest", "sheet.untested", "sheet.2375_didn_t_error", "sheet.unlikely_box_error" },
		{ "", "1.0", "sheet.untested", "sheet.n_a", "" },
		{ "sheet._five_no_power", "sheet.latest", "sheet.untested", "sheet.3190_didn_t_error", "" },
		{ "", "1.0", "sheet.untested", "sheet.n_a", "" },
		{ "sheet.ascension", "sheet.latest", "sheet.3600_w_hk_m16", "sheet.3673_didn_t_error", "" },
		{ "", "1.2", "sheet.untested", "sheet.n_a", "" },
		{ "sheet.ascension_no_power", "sheet.latest", "4650-4700", "4699", "" },
		{ "", "1.2", "9200+", "sheet.n_a", "" },
		{ "sheet.call_of_the_dead", "sheet.latest", "3600-3700", "3714", "sheet.graphic_content" },
		{ "", "1.4", "7000+", "sheet.n_a", "" },
		{ "sheet.shangri_la", "sheet.latest", "3000+", "sheet.2865_no_power", "sheet.grenade_spam" },
		{ "", "1.6", "sheet.untested", "sheet.n_a", "" },
		{ "sheet.moon", "sheet.latest", "3000+", "sheet.2790_didn_t_error", "sheet.hacker" },
		{ "sheet.nacht_der_untoten", "sheet.latest", "4900", "4909", "" },
		{ "sheet.verruckt_no_power", "sheet.latest", "sheet.untested", "sheet.n_a", "" },
		{ "sheet.shi_no_numa", "sheet.latest", "sheet.untested", "sheet.n_a", "" },
		{ "sheet.der_riese", "sheet.latest", "2800", "2821", "" },
	};

	static const std::vector<const char*> reset_factors =
	{
		"sheet.definition",
		"sheet.entity_time",
		"sheet.coop",
		"sheet.quick_revive",
		"sheet.mule_kick",
		"sheet.turret",
		"sheet.tiny_corpses",
		"sheet.fast_restart",
		"sheet.reload",
		"sheet.reduced_content",
		"sheet.debris",
		"sheet.pre_patch",
		"sheet.song",
		"sheet.maze",
		"sheet.snn_zipline",
	};

	namespace
	{
		void draw_numbered_list(const std::vector<const char*>& items)
		{
			const float text_offset = ImGui::CalcTextSize("00. ").x;

			for (std::size_t i = 0; i < items.size(); ++i)
			{
				const float start_x = ImGui::GetCursorPosX();
				ImGui::Text("%zu.", i + 1);
				ImGui::SameLine();
				ImGui::SetCursorPosX(start_x + text_offset);
				ImGui::TextWrapped("%s", localization::translate(items[i]));
			}
		}

		void draw_contributor_groups(const std::vector<contributor_group_t>& groups)
		{
			for (const auto& group : groups)
			{
				if (ImGui::CollapsingHeader(localization::translate(group.name)))
				{
					draw_numbered_list(group.items);
				}
			}
		}

		void draw_map_record_table(
			const char* id,
			const char* predicted_header,
			const char* legitimate_header,
			const std::vector<map_record_t>& records)
		{
			const char* columns[] = { "sheet.map", "sheet.version", predicted_header, legitimate_header, "sheet.notes" };

			if (!ImGui::BeginTable(id, IM_ARRAYSIZE(columns), ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg))
			{
				return;
			}

			for (int i = 0; i < IM_ARRAYSIZE(columns); ++i)
			{
				const bool is_notes = i == IM_ARRAYSIZE(columns) - 1;
				ImGui::TableSetupColumn(localization::translate(columns[i]), is_notes ? ImGuiTableColumnFlags_WidthStretch : ImGuiTableColumnFlags_WidthFixed);
			}

			ImGui::TableHeadersRow();

			for (const auto& row : records)
			{
				ImGui::TableNextRow();

				for (const char* cell : { row.map, row.version, row.predicted, row.legitimate })
				{
					ImGui::TableNextColumn();
					ImGui::TextUnformatted(localization::translate(cell));
				}

				ImGui::TableNextColumn();
				ImGui::TextWrapped("%s", localization::translate(row.notes));
			}

			ImGui::EndTable();
		}

		float calc_table_height(int rows, int max_rows)
		{
			auto& style = ImGui::GetStyle();
			auto row_height = ImGui::GetTextLineHeight() + style.CellPadding.y * 2.0f;
			auto header_height = row_height;
			return header_height + (std::min(rows, max_rows) * row_height);
		}

		template <typename T, typename draw_row_t>
		void draw_table(
			const char* id,
			const char* name,
			const char* description,
			const std::vector<T>& data,
			const std::vector<const char*>& columns,
			const float width,
			const int max_rows,
			draw_row_t&& draw_row
		)
		{
			if (columns.empty())
			{
				return;
			}

			const auto table_flags = ImGuiTableFlags_SizingFixedFit
				| ImGuiTableFlags_Borders
				| ImGuiTableFlags_RowBg
				| ImGuiTableFlags_ScrollY;

			const float table_height = calc_table_height(data.size(), max_rows);
			const auto table_size = ImVec2(::overlay::style::scaled(width), table_height);

			ImGui::BeginGroup();

			if (name)
			{
				ImGui::SeparatorText(localization::translate(name));
			}

			if (description)
			{
				ImGui::TextWrapped("%s", localization::translate(description));
			}

			if (ImGui::BeginTable(
				id,
				static_cast<int>(columns.size()),
				table_flags,
				table_size))
			{
				// headers
				for (const auto* column : columns)
				{
					ImGui::TableSetupColumn(localization::translate(column));
				}

				ImGui::TableHeadersRow();

				// rows
				for (const auto& item : data)
				{
					ImGui::TableNextRow();
					draw_row(item);
				}

				ImGui::EndTable();
			}

			ImGui::EndGroup();
		}
	}

	void draw()
	{
		if (ImGui::BeginTabItem((std::string(localization::translate("tab.cheat_sheet")) + "###cheat_sheet").c_str()))
		{
			components::overlay::current_category = nullptr;
			const auto& special_rounds = rounds::special_rounds;

		#ifdef STAGING_BUILD
			if (const auto round = rounds::get_round_number())
			{
				ImGui::Text("%s %i", localization::translate("sheet.current_round"), *round);
			}
			else
			{
				ImGui::TextUnformatted(localization::translate("sheet.current_round_unavailable"));
			}
		#endif

			// round times
			{
				const auto& times = game_timer::get_times();
				draw_table(
					"round_times_table",
					nullptr,
					"sheet.round_times",
					times,
					{ "sheet.round", "sheet.time" },
					235.0f,
					5,
					[](const auto& data)
					{
						ImGui::TableSetColumnIndex(0);
						ImGui::Text("%i", data.round);

						ImGui::TableSetColumnIndex(1);
						const auto time = utils::timer::Timer::format(data.accumulated);
						ImGui::Text("%s", time.c_str());
					}
				);
			}

			ImGui::SameLine();

			draw_table(
				"round_sph_table",
				nullptr,
				"sheet.round_sph",
				round_sph::get_history(),
				{ "sheet.round", "sheet.sph" },
				180.0f,
				5,
				[](const auto& data)
				{
					ImGui::TableSetColumnIndex(0);
					ImGui::Text("%d", data.round);

					ImGui::TableSetColumnIndex(1);
					ImGui::TextUnformatted(data.value.c_str());
				}
			);

			ImGui::SameLine();

			// !dogs !doc !monks
			{
				std::vector<int> special_round_entries{};
				special_round_entries.reserve(special_rounds.size());
				for (auto round : special_rounds)
				{
					special_round_entries.emplace_back(round);
				}

				draw_table(
					"special_rounds_table",
					nullptr,
					"sheet.special_rounds",
					special_round_entries,
					{ "sheet.round" },
					125.0f,
					5,
					[](const auto& data)
					{
						ImGui::TableSetColumnIndex(0);
						ImGui::Text("%d", data);
					}
				);
			}

			ImGui::SameLine();

			// !missed
			{
				std::vector<int> missed_instas_entries{};
				for (auto round : special_rounds)
				{
					const bool is_insta_round = insta_rounds.contains(round);
					if (!is_insta_round)
					{
						continue;
					}

					missed_instas_entries.emplace_back(round);
				}

				draw_table(
					"missed_instas_table",
					nullptr,
					"sheet.missed_instas",
					missed_instas_entries,
					{ "sheet.round" },
					125.0f,
					5,
					[](const auto& data)
					{
						ImGui::TableSetColumnIndex(0);
						ImGui::Text("%d", data);
					}
				);
			}

			ImGui::SeparatorText(localization::translate("sheet.common_information"));

			// nuke times
			draw_table(
				"nuke_times_table",
				nullptr,
				"sheet.nuke_times_solo",
				nuke_times.solo,
				{ "sheet.round", "sheet.time" },
				235.0f,
				5,
				[](const auto& data)
				{
					ImGui::TableSetColumnIndex(0);
					ImGui::Text("%s", data.key);

					ImGui::TableSetColumnIndex(1);
					ImGui::TextUnformatted(localization::translate(data.value));
				}
			);

			ImGui::SameLine();

			draw_table(
				"nuke_times2p_table",
				nullptr,
				"sheet.nuke_times_2p",
				nuke_times.two,
				{ "sheet.round", "sheet.time" },
				235.0f,
				5,
				[](const auto& data)
				{
					ImGui::TableSetColumnIndex(0);
					ImGui::Text("%s", data.key);

					ImGui::TableSetColumnIndex(1);
					ImGui::TextUnformatted(localization::translate(data.value));
				}
			);

			ImGui::SameLine();

			draw_table(
				"nuke_times3p_table",
				nullptr,
				"sheet.nuke_times_3p",
				nuke_times.three,
				{ "sheet.round", "sheet.time" },
				235.0f,
				5,
				[](const auto& data)
				{
					ImGui::TableSetColumnIndex(0);
					ImGui::Text("%s", data.key);

					ImGui::TableSetColumnIndex(1);
					ImGui::TextUnformatted(localization::translate(data.value));
				}
			);

			ImGui::SameLine();

			draw_table(
				"nuke_times4p_table",
				nullptr,
				"sheet.nuke_times_4p",
				nuke_times.four,
				{ "sheet.round", "sheet.time" },
				235.0f,
				5,
				[](const auto& data)
				{
					ImGui::TableSetColumnIndex(0);
					ImGui::Text("%s", data.key);

					ImGui::TableSetColumnIndex(1);
					ImGui::TextUnformatted(localization::translate(data.value));
				}
			);

			ImGui::Separator();

			// 2nd row of info tables
			draw_table(
				"claymores_table",
				nullptr,
				"sheet.claymores_per_round",
				claymores_per_round,
				{ "sheet.rounds", "sheet.claymores" },
				235.0f,
				5,
				[](const auto& data)
				{
					ImGui::TableSetColumnIndex(0);
					ImGui::Text("%s", data.key);

					ImGui::TableSetColumnIndex(1);
					ImGui::TextUnformatted(localization::translate(data.value));
				}
			);

			ImGui::SameLine();

			draw_table(
				"scav_shots_table",
				nullptr,
				"sheet.scavenger_shots_per_round",
				scav_per_round,
				{ "sheet.round", "sheet.shots_to_kill" },
				250.0f,
				5,
				[](const auto& data)
				{
					ImGui::TableSetColumnIndex(0);
					ImGui::Text("%s", data.key);

					ImGui::TableSetColumnIndex(1);
					ImGui::TextUnformatted(localization::translate(data.value));
				}
			);

			ImGui::SameLine();

			draw_table(
				"insta_work_table",
				nullptr,
				"sheet.insta_kill_drop_working_rounds",
				insta_work_rounds,
				{ "sheet.round", "sheet.shots_to_kill" },
				235.0f,
				5,
				[](const auto& data)
				{
					ImGui::TableSetColumnIndex(0);
					ImGui::Text("%s", data.key);

					ImGui::TableSetColumnIndex(1);
					ImGui::TextUnformatted(localization::translate(data.value));
				}
			);

			ImGui::Separator();

			ImGui::TextUnformatted(localization::translate("sheet.all_known_insta_kill_rounds"));
			if (ImGui::BeginTable(
				"insta_rounds_table",
				4,
				ImGuiTableFlags_Borders |
				ImGuiTableFlags_RowBg |
				ImGuiTableFlags_SizingStretchSame))
			{
				for (auto round : insta_rounds)
				{
					ImGui::TableNextColumn();
					ImGui::Text("%d", round);
				}

				ImGui::EndTable();
			}

			ImGui::SeparatorText(localization::translate("sheet.map_reset_times"));
			draw_map_record_table("reset_times_table", "sheet.predicted_time", "sheet.longest_legitimate_time", reset_times);

			ImGui::SeparatorText(localization::translate("sheet.reset_factors"));
			draw_numbered_list(reset_factors);

			ImGui::SeparatorText(localization::translate("sheet.box_error"));
			draw_map_record_table("box_error_table", "sheet.predicted_amount", "sheet.most_legitimate_amount", box_error_records);

			ImGui::SeparatorText(localization::translate("sheet.global_box_error_factors"));
			draw_numbered_list(global_box_error_factors);

			ImGui::SeparatorText(localization::translate("sheet.map_specific_box_error_factors"));
			draw_contributor_groups(map_box_error_factors);

			ImGui::SeparatorText(localization::translate("sheet.common_box_error_misinformation"));
			draw_numbered_list(box_error_misinformation);

			ImGui::EndTabItem();
		}
	}
}
