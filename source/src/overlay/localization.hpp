#pragma once

namespace settings { class Category; }

namespace localization
{
	void initialize();
	void update();
	const char* translate(const char* key);
	void register_selector(settings::Category* category);
}
