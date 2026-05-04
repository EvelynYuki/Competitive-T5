#pragma once

namespace game::command
{
	class cmd_builder
	{
	public:
		cmd_builder& add(const std::string& cmd);
		std::string build() const;

	private:
		std::vector<std::string> commands_;
	};

	void execute(std::string text);
	void execute(const cmd_builder& builder);

	// TODO: params? just in case they're needed
	void add(const char* name, void(*callback)());
}
