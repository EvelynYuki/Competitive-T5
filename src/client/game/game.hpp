#pragma once

#include <utils/nt.hpp>

namespace game
{
	template <typename T> struct base_symbol {
		base_symbol(const std::size_t address) : address_(address) {}

		[[nodiscard]] T* get() const { return reinterpret_cast<T*>(this->address_); }

		operator T* () const { return this->get(); }

		T* operator->() const { return this->get(); }

	private:
		std::size_t address_{};
	};

	template <typename T> struct symbol : base_symbol<T> {
		using base_symbol<T>::base_symbol;
	};

	template <typename T, typename... Args>
	struct symbol<T(Args...)> : base_symbol<T(Args...)> {
		using func_type = T(Args...);
		using base_symbol<func_type>::base_symbol;

		// Add this operator
		T operator()(Args... args) const {
			return ((T(*)(Args...))(this->get()))(args...);
		}
	};

	// drawing
	Font_s* __cdecl R_RegisterFont(const char* name, int imageTrack);

	float get_str_width(const char* text, float scale);

	std::string label_text(std::string text, std::string label);

	void draw_text(const char* text, const char* font_name, float x, float y,
		float scale, const float color[4], bool shadow);

	void draw_centered_text(const char* text, const char* font_name, float x, float y,
		float scale, const float color[4], bool shadow);

	void draw_debug_text(const char* text, const char* font_name, float x, float y,
		const float color[4]);

	// internal game data
	int get_free_variables();

	std::string get_time_til_reset();
	std::string get_level_time_str();
	std::string get_level_time_ms_str();

	bool add_dvar_flags(dvar_s* dvar, int flags_to_add);
	bool remove_dvar_flags(dvar_s* dvar, int flags_to_remove);

	bool in_zombies_map();
}

#include "symbols.hpp"