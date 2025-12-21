#pragma once

#define COMPONENT_WIDTH 200.0f

namespace settings
{
	class Setting
	{
	public:
		virtual ~Setting() = default;

		const std::string get_name() const
		{
			return name_;
		}

		const std::string get_description() const
		{
			return description_;
		}

		game::dvar_s* get_dvar() const
		{
			return dvar_;
		}

		virtual void render() {}

	protected:
		Setting(const std::string name, const std::string description, game::dvar_s* dvar)
			: name_(std::move(name)), description_(std::move(description)), dvar_(dvar)
		{
		}

	private:
		std::string name_;
		std::string description_;
		game::dvar_s* dvar_;
	};

	class Category
	{
	public:
		Category(std::string name)
			: name_(std::move(name))
		{
		}

		virtual ~Category() = default;

	public:
		const std::string& get_name() const
		{
			return name_;
		}

		void add_setting(Setting* setting)
		{
			this->settings_.emplace_back(setting);
		}

		std::vector<Setting*> get_settings()
		{
			return this->settings_;
		}

	private:
		std::string name_;
		std::vector<Setting*> settings_;
	};

	void register_category(Category* category);
	void register_setting(Category* category, Setting* setting);
	game::Font_s* get_font_from_dvar(const game::dvar_s* dvar);

	std::vector<Category*> get_categories();
}
