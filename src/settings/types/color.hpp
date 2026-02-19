#pragma once

namespace settings
{
	class Color final : public Setting
	{
	public:
		Color(const std::string name, const std::string description, game::dvar_s* dvar)
			: Setting(name, description, dvar)
		{
		}

		void render() override;
		game::color_t get() const;

	private:
		void set(game::color_t value);
	};
}
