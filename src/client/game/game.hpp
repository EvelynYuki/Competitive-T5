#pragma once

#include <utils/nt.hpp>

namespace game
{
	template <typename T> struct base_symbol
	{
		base_symbol(const std::size_t address) : address_(address) {}

		[[nodiscard]] T* get() const { return reinterpret_cast<T*>(this->address_); }

		operator T* () const { return this->get(); }

		T* operator->() const { return this->get(); }

	private:
		std::size_t address_{};
	};

	template <typename T> struct symbol : base_symbol<T>
	{
		using base_symbol<T>::base_symbol;
	};

	template <typename T, typename... Args>
	struct symbol<T(Args...)> : base_symbol<T(Args...)>
	{
		using func_type = T(Args...);
		using base_symbol<func_type>::base_symbol;

		T operator()(Args... args) const
		{
			return ((T(*)(Args...))(this->get()))(args...);
		}
	};

	extern Font_s* bigDevFont;
	extern Font_s* smallDevFont;
	extern Font_s* extraBigFont;
	extern Font_s* bigFont;
	extern Font_s* boldFont;
	extern Font_s* smallFont;

	void init_fonts();

	// drawing
	float get_str_width(const char* text, float scale);

	std::string label_text(std::string text, std::string label);

	void draw_text(const char* text, Font_s* font, float x, float y,
		float scale, const float color[4], bool shadow);

	void draw_centered_text(const char* text, Font_s* font, float x, float y,
		float scale, const float color[4], bool shadow);

	float draw_corner_text(
		float y,
		const char* text
	);

	// internal game data
	int get_free_variables();
	int get_num_ents();
	int get_claymore_count();

	std::string time_til_reset();
	std::string level_time_str();
	std::string level_time_ms_str();

	bool add_dvar_flags(dvar_t* dvar, int flags_to_add);
	bool remove_dvar_flags(dvar_t* dvar, int flags_to_remove);

	bool in_zombies_map();

	void set_mouse_control(bool state);
}

#include "symbols.hpp"