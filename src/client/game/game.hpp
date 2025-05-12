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

	size_t get_base();
	DWORD get_header_checksum();

	// recreated font registration
	Font_s* __cdecl R_RegisterFont(const char* name, int imageTrack);

	float get_str_width(const char* text, float scale);

	// text drawing function for convenience
	void draw_text(const char* text, const char* font_name, float x, float y,
		float scale, const float color[4], bool shadow);

	void draw_debug_text(const char* text, const char* font_name, float x, float y, const float color[4]);

	// for the box error tracker
	int get_free_variables();
}

#include "symbols.hpp"