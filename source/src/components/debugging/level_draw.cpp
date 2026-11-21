#include <std_include.hpp>

#include "components/callbacks.hpp"

#include <utils/hook.hpp>

#ifdef DEBUG
namespace components::debugging::level_draw
{
	namespace
	{
		using game::structs::VarType;
		using game::structs::VariableUnion;
		using game::structs::VariableValueInternal;
		using game::structs::scrVarGlob_t;

		// level variables from gsc live in the server instance, csc has its own level
		constexpr auto inst = game::structs::SCRIPTINSTANCE_SERVER;

		// limits so a big or deeply nested array can't flood the screen
		constexpr auto max_depth = 4;
		constexpr auto max_array_elements = 32;
		constexpr std::size_t max_text_length = 256;

		// an array child's name holds its key (Scr_GetArrayIndexValue in KisakBlack):
		// below 0x10000 it's a string id, below 0x17FFE it's an object id + 0x10000,
		// and anything else is an int + 0x800000
		constexpr unsigned int string_key_end = 0x10000;
		constexpr unsigned int object_key_end = 0x17FFE;
		constexpr unsigned int object_key_bias = 0x10000;
		constexpr unsigned int int_key_bias = 0x800000;

		std::mutex values_mutex;
		std::map<std::string, std::string> variable_values{};

		struct format_context
		{
			scrVarGlob_t* glob;
			unsigned int level_id;
			std::string out;

			bool full() const
			{
				return out.size() >= max_text_length;
			}
		};

		// these mirror the scr_variable.h inlines (GetObjectType, FindFirstSibling,
		// FindNextSibling, ...), which have no function of their own in the binary.
		// objects (arrays, structs, entities) are parents, everything else is a child
		const VariableValueInternal* get_object_entry(const scrVarGlob_t* glob, unsigned int id)
		{
			if (!id || id + 1 >= VARIABLELIST_CHILD_BEGIN)
			{
				return nullptr;
			}

			return &glob->parentVariables[id + 1];
		}

		const VariableValueInternal* get_child_entry(const scrVarGlob_t* glob, unsigned int id)
		{
			if (!id || id >= VARIABLELIST_CHILD_SIZE)
			{
				return nullptr;
			}

			return &glob->childVariables[id];
		}

		bool is_free(const VariableValueInternal* entry)
		{
			return (entry->w.status & game::structs::VAR_STAT_MASK) == 0;
		}

		VarType get_type(const VariableValueInternal* entry)
		{
			return static_cast<VarType>(entry->w.status & game::structs::VAR_TYPE_MASK);
		}

		unsigned int get_name(const VariableValueInternal* entry)
		{
			return entry->w.status >> game::structs::VAR_NAME_SHIFT;
		}

		unsigned int find_first_sibling(const scrVarGlob_t* glob, unsigned int parent_id)
		{
			const auto* entry = get_object_entry(glob, parent_id);
			return entry ? entry->nextSibling : 0;
		}

		unsigned int find_next_sibling(const scrVarGlob_t* glob, unsigned int id)
		{
			const auto* entry = get_child_entry(glob, id);
			if (!entry || !entry->nextSibling)
			{
				return 0;
			}

			// nextSibling is a hash slot, the slot's hash.id is the child's id
			const auto* slot = get_child_entry(glob, entry->nextSibling);
			return slot ? slot->hash.id : 0;
		}

		std::string format_float(float value)
		{
			return std::format("{:.2f}", value);
		}

		std::string convert_string(unsigned int string_value)
		{
			const auto* str = game::funcs::SL_ConvertToString(string_value, inst);
			return str ? str : "";
		}

		void append_value(format_context& ctx, VarType type, VariableUnion u, int depth);

		void append_array(format_context& ctx, unsigned int array_id, const VariableValueInternal* array_entry, int depth)
		{
			if (depth >= max_depth)
			{
				ctx.out += std::format("[array of {}]", array_entry->u.o.u.size);
				return;
			}

			struct element
			{
				unsigned int name;
				int index;
				bool int_key;
				const VariableValueInternal* entry;
			};

			std::vector<element> elements{};
			auto id = find_first_sibling(ctx.glob, array_id);

			// the cap only matters if a layout is wrong and the list loops
			for (auto i = 0; id && i < VARIABLELIST_CHILD_SIZE; ++i)
			{
				const auto* child = get_child_entry(ctx.glob, id);
				if (!child || is_free(child))
				{
					break;
				}

				const auto name = get_name(child);
				const auto int_key = name >= object_key_end;
				elements.emplace_back(name, int_key ? static_cast<int>(name - int_key_bias) : 0, int_key, child);

				id = find_next_sibling(ctx.glob, id);
			}

			// sibling order isn't index order, so put int keys first in index order
			// and leave string and object keys in the order the engine keeps them
			std::ranges::stable_sort(elements, [](const element& a, const element& b)
			{
				if (a.int_key != b.int_key)
				{
					return a.int_key;
				}

				return a.int_key && a.index < b.index;
			});

			ctx.out += '[';

			auto shown = 0;
			for (const auto& element : elements)
			{
				if (ctx.full())
				{
					break;
				}

				if (shown == max_array_elements)
				{
					ctx.out += std::format(", ... (+{})", elements.size() - shown);
					break;
				}

				if (shown > 0)
				{
					ctx.out += ", ";
				}

				if (!element.int_key)
				{
					if (element.name < string_key_end)
					{
						ctx.out += convert_string(element.name);
					}
					else
					{
						VariableUnion key{};
						key.pointerValue = element.name - object_key_bias;
						append_value(ctx, VarType::POINTER, key, max_depth);
					}

					ctx.out += ": ";
				}

				append_value(ctx, get_type(element.entry), element.entry->u.u, depth + 1);
				++shown;
			}

			ctx.out += ']';
		}

		void append_object(format_context& ctx, unsigned int object_id, int depth)
		{
			const auto* entry = get_object_entry(ctx.glob, object_id);
			if (!entry || is_free(entry))
			{
				ctx.out += "<invalid object>";
				return;
			}

			switch (get_type(entry))
			{
			case VarType::ARRAY:
				append_array(ctx, object_id, entry, depth);
				break;
			case VarType::ENTITY:
				ctx.out += std::format("<entity {}>", entry->u.o.u.entnum & 0x3FFF);
				break;
			case VarType::DEAD_ENTITY:
				ctx.out += "<removed entity>";
				break;
			case VarType::OBJECT:
				ctx.out += object_id == ctx.level_id ? "level" : "<struct>";
				break;
			case VarType::THREAD:
			case VarType::NOTIFY_THREAD:
			case VarType::TIME_THREAD:
			case VarType::CHLD_THREAD:
			case VarType::DEAD_THREAD:
				ctx.out += "<thread>";
				break;
			default:
				ctx.out += "<object>";
				break;
			}
		}

		void append_value(format_context& ctx, VarType type, VariableUnion u, int depth)
		{
			switch (type)
			{
			case VarType::UNDEFINED:
				ctx.out += "undefined";
				break;
			case VarType::POINTER:
				append_object(ctx, u.pointerValue, depth);
				break;
			case VarType::STRING:
			case VarType::ISTRING:
				ctx.out += convert_string(u.stringValue);
				break;
			case VarType::VECTOR:
				if (u.vectorValue)
				{
					ctx.out += std::format("({}, {}, {})", format_float(u.vectorValue[0]),
						format_float(u.vectorValue[1]), format_float(u.vectorValue[2]));
				}
				break;
			case VarType::FLOAT:
				ctx.out += format_float(u.floatValue);
				break;
			case VarType::INTEGER:
				ctx.out += std::to_string(u.intValue);
				break;
			case VarType::FUNCTION:
				ctx.out += "<function>";
				break;
			case VarType::ANIMATION:
				ctx.out += "<animation>";
				break;
			default:
				ctx.out += std::format("<type {}>", static_cast<int>(type));
				break;
			}
		}

		std::string get_level_value(const std::string& name)
		{
			auto* glob = *game::vars::gScrVarGlob;
			const auto level_id = game::vars::gScrVarPub.get()[inst].levelId;
			if (!glob || !level_id)
			{
				return "<scripts not loaded>";
			}

			// field names are stored as canonical ids of the lowercased name, and a
			// name that was never interned or made canonical can't be a field
			const auto string_value = game::funcs::SL_FindLowercaseString(name.c_str(), inst);
			const auto& canonical_strings = game::vars::gScrCompilePub.get()[inst].canonicalStrings;
			if (!string_value || string_value >= std::size(canonical_strings))
			{
				return "undefined";
			}

			const auto canonical = canonical_strings[string_value];
			if (!canonical)
			{
				return "undefined";
			}

			const auto id = game::funcs::FindVariable(inst, level_id, canonical);
			const auto* entry = get_child_entry(glob, id);
			if (!entry || is_free(entry))
			{
				return "undefined";
			}

			format_context ctx{ glob, level_id, {} };
			append_value(ctx, get_type(entry), entry->u.u, 0);

			if (ctx.out.size() > max_text_length)
			{
				ctx.out.resize(max_text_length);
				ctx.out += "...";
			}

			return ctx.out;
		}

		float draw_line(const std::string& text, float x, float y)
		{
			const auto scale = 0.75f;
			const auto line_spacing = 13.0f * scale;
			const float color[4] = { 1.0f, 1.0f, 1.0f, 0.9f };
			auto* scr_place_full = reinterpret_cast<game::structs::ScreenPlacement*>(0xC78E18);
			game::funcs::CG_DrawDevString(scr_place_full, x, y, scale, scale, text.c_str(), color, 6, game::drawing::smallDevFont);
			return line_spacing;
		}

		void draw_level_values()
		{
			if (!game::is_ingame())
			{
				return;
			}

			constexpr auto bounds = 50.0f;
			auto y = bounds;

			std::lock_guard _(values_mutex);
			for (const auto& [name, value] : variable_values)
			{
				const auto text = std::format("level.{}: {}", name, value);
				y += draw_line(text, bounds, y);
			}
		}

		void update_level_values()
		{
			if (!game::is_ingame())
			{
				return;
			}

			// a coop client has no server script variables
			const auto non_host = game::is_non_host();

			std::lock_guard _(values_mutex);
			for (auto& [name, value] : variable_values)
			{
				value = non_host ? "<host only>" : get_level_value(name);
			}
		}

		std::string normalize_name(std::string name)
		{
			name = utils::string::to_lower(name);

			constexpr std::string_view prefix = "level.";
			if (name.starts_with(prefix))
			{
				name.erase(0, prefix.size());
			}

			return name;
		}

		void level_draw_f()
		{
			const auto args = game::command::args();
			if (args.size() != 2)
			{
				LOG_ERROR("USAGE: level_draw <add/remove> <variable name>");
				return;
			}

			const auto& mode = args.at(0);
			if (mode != "add" && mode != "remove")
			{
				LOG_ERROR("{} is not a valid mode.", mode);
				return;
			}

			const auto name = normalize_name(args.at(1));
			if (name.empty())
			{
				LOG_ERROR("variable name is empty.");
				return;
			}

			std::lock_guard _(values_mutex);
			if (mode == "add")
			{
				variable_values.try_emplace(name);
			}
			else
			{
				variable_values.erase(name);
			}
		}
	}

	class component final : public component_interface
	{
	public:
		void on_startup() override
		{
			game::command::add("level_draw", level_draw_f);
			callbacks::on_frame(update_level_values);
			callbacks::on_draw(draw_level_values);
		}
	};
}

REGISTER_COMPONENT(components::debugging::level_draw::component)
#endif
