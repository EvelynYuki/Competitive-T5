#include <std_include.hpp>

#include "command.hpp"

namespace game::command
{
	namespace
	{
		// commands must end with \n
		void validate_cmd_end(std::string& cmd)
		{
			if (utils::string::ends_with(cmd, "\n"))
			{
				return;
			}

			cmd.append("\n");
		}
	}

	cmd_builder& cmd_builder::add(const std::string& cmd)
    {
        this->commands_.push_back(cmd);
        return *this;
    }

    std::string cmd_builder::build() const
    {
		std::string buffer{};

		for (const auto& cmd : this->commands_)
		{
			buffer.append(cmd);
			validate_cmd_end(buffer);
		}

		return buffer;
    }

    void execute(std::string text)
    {
		validate_cmd_end(text);

        const auto* cmd = text.c_str();
		game::funcs::Cbuf_AddText(0, cmd);
    }

	void execute(const cmd_builder& builder)
	{
		execute(builder.build());
	}

	void add(const char* name, void(*callback)())
	{
		structs::cmd_function_s* allocation = utils::memory::allocate<structs::cmd_function_s>();
		game::funcs::Cmd_AddCommandInternal(name, callback, allocation);
	}

	std::vector<std::string> args()
	{
		std::vector<std::string> args{};
		const auto count = game::funcs::Cmd_Argc();

		// arg 0 is always the command's name
		// but i will never care about that
		if (count <= 1)
		{
			return {};
		}

		args.reserve(count - 1);

		for (auto i = 1; i < count; i++)
		{
			const auto* arg = game::funcs::Cmd_Argv(i);
			args.emplace_back(arg);
		}

		return args;
	}
}
