#pragma once

namespace dvar_sync
{
	struct sync_entry_t
	{
		std::function<void()> apply;
	};

	extern std::vector<sync_entry_t> sync_entries;

	template <typename T>
	void sync_dvar(game::dvar_s* dvar, const T& value)
	{
		// dvar was invalid
		if (!dvar)
		{
			return;
		}

		if constexpr (std::is_same_v<T, game::vec2_t>)
		{
			const auto val = static_cast<game::vec2_t>(value);
			const auto vec = dvar->current.vector;
			const auto matches = vec[0] == val.x && vec[1] == val.y;

			if (!matches)
			{
				game::Dvar_SetVec2(dvar, val.x, val.y);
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
	void register_sync(game::dvar_s* target, std::function<T()> compute)
	{
		sync_entries.push_back(
		{
			[target, compute]()
			{
				sync_dvar(target, compute());
			}
		});
	}

	void init();
}
