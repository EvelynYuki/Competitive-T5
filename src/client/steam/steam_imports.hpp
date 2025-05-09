#pragma once

namespace steam
{
	namespace imports
	{
		bool restart_app_if_necessary_stub();
		std::pair<void**, void*> patch_steam_import(const std::string& func, void* function);
		void patch();
	} // imports
} // steam