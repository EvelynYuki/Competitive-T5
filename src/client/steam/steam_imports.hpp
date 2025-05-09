#pragma once

namespace steam
{
	namespace imports
	{
		std::pair<void**, void*> patch_steam_import(const std::string& func, void* function);
		bool restart_app_if_necessary_stub();
		void patch();
	} // imports
} // steam