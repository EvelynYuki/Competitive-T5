#pragma once

namespace components::dvars
{
	struct sync_entry_t
	{
		std::function<void()> apply;
	};

	extern std::vector<sync_entry_t> sync_entries;

	template <typename T>
	void sync_dvar(const char* target, const T& value)
	{
		// do not sync this in strat tester, let the mod override the dvar instead
		if (!std::strcmp(target, "scr_zm_extra_perk_all") && game::in_strat_tester())
		{
			return;
		}

		const auto* dvar = game::Dvar_FindVar(target);

		// dvar was invalid
		if (!dvar)
		{
			return;
		}

		if constexpr (std::is_same_v<T, game::vec2_t>)
		{
			const auto& val = static_cast<game::vec2_t>(value);
			const auto vec = dvar->current.vector;
			const auto matches = vec[0] == val.x && vec[1] == val.y;

			if (!matches)
			{
				game::Dvar_SetVec2(dvar, val.x, val.y);
			}
		}
		else if constexpr (std::is_same_v<T, game::color_t>)
		{
			float color[4]{};
			game::Dvar_GetUnpackedColor(dvar, color);

			const auto final_color = game::color_t
			{
				color[0],
				color[1],
				color[2],
				color[3]
			};

			const auto val = static_cast<game::color_t>(value);
			const auto matches = game::compare_colors(val, final_color);

			if (!matches)
			{
				game::Dvar_SetColor(dvar, val.r, val.g, val.b, val.a);
			}
		}
		// bool
		else if constexpr (std::is_same_v<T, bool>)
		{
			if (dvar->current.enabled != value)
			{
				game::Dvar_SetBool(dvar, value);
			}
		}
		// int
		else if constexpr (std::is_same_v<T, int>)
		{
			if (dvar->current.integer != value)
			{
				game::Dvar_SetInt(dvar, value);
			}
		}
		// float
		else if constexpr (std::is_same_v<T, float>)
		{
			if (dvar->current.value != value)
			{
				game::Dvar_SetFloat(dvar, value);
			}
		}
		// string
		else if constexpr (std::is_same_v<T, const char*>)
		{
			if (std::strcmp(dvar->current.string, value) == 0)
			{
				game::Dvar_SetString(dvar, value);
			}
		}
	}

	template <typename T>
	void register_sync(const char* target, std::function<T()> compute)
	{
		sync_entries.push_back(
		{
			[target, compute]()
			{
				sync_dvar(target, compute());
			}
		});
	}
}
