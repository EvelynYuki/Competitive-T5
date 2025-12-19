#pragma once

namespace overlay::handler
{
	extern bool initialized;

	bool init_imgui(IDirect3DDevice9* pDevice);
	void init();
}
