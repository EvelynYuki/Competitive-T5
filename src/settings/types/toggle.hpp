#pragma once

namespace settings
{
	class Toggle final : public Setting
	{
	public:
		Toggle(const std::string name, const std::string description, game::dvar_s* dvar)
			: Setting(name, description, dvar)
		{
		}

		void render() override;
		bool get() const;

	private:
		void set(bool value);
	};
}
