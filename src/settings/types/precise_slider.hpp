#pragma once

namespace settings
{
	class PreciseSlider final : public Setting
	{
	public:
		PreciseSlider(
			const std::string name,
			const std::string description,
			game::dvar_s* dvar,
			float step = 0.5f,
			float step_fast = 1.0f
		) : Setting(name, description, dvar)
		{
			step_ = step;
			step_fast_ = step_fast;
		}

		void render() override;
		float get() const;

	private:
		void set(float value);

	private:
		float step_;
		float step_fast_;
	};
}
