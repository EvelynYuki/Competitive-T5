#pragma once

namespace overlay::handler
{
	extern bool initialized;

	void setup_menu(IDirect3DDevice9* pDevice);
	void draw_menu();

	void init();
	void shutdown();
}
