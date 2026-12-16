#include <std_include.hpp>

#include "localization.hpp"
#include "style.hpp"
#include <utils/nt.hpp>

namespace localization
{
	namespace
	{
		using catalog = std::map<std::string, std::string, std::less<>>;
		const catalog* active = nullptr;
		constexpr auto language_dvar = "pl_menuLanguage";

		catalog parse(std::string_view json)
		{
			if (json.starts_with("\xEF\xBB\xBF"))
			{
				json.remove_prefix(3);
			}
			rapidjson::Document doc;
			doc.Parse<rapidjson::kParseValidateEncodingFlag>(json.data(), json.size());
			if (!doc.IsObject())
			{
				return {};
			}

			catalog result;
			for (auto entry = doc.MemberBegin(); entry != doc.MemberEnd(); ++entry)
			{
				if (entry->value.IsString() && entry->value.GetStringLength())
				{
					result.emplace(entry->name.GetString(), entry->value.GetString());
				}
			}
			return result;
		}

		// The resource compiler and the loader share the same generated IDs.
		constexpr std::pair<const char*, int> resources[] = {
			#define CT5_LANGUAGE(id, code, filename) {code, id},
			#include <languages.inc>
			#undef CT5_LANGUAGE
		};

		const auto& languages()
		{
			static const auto catalogs = []
			{
				std::map<std::string, catalog> result;
				for (const auto& [code, id] : resources)
				{
					auto strings = parse(utils::nt::load_resource(id));
					if (!strings.empty())
					{
						result.emplace(code, std::move(strings));
					}
				}

				auto& english = result["en"];
				english.try_emplace("language.name", "English");
				for (auto& [code, strings] : result)
				{
					auto& name = strings["language.name"];
					if (name.empty() || (code != "en" && name == english.at("language.name")))
					{
						name = code;
					}
				}
				return result;
			}();
			return catalogs;
		}

		class language_selector final : public settings::Setting
		{
		public:
			language_selector() : Setting("general.language", "general.language.description", language_dvar) {}

			void draw_ui_component() override
			{
				ImGui::TextUnformatted(get_name().c_str());
				ImGui::SetNextItemWidth(overlay::style::scaled(settings::COMPONENT_WIDTH));
				if (ImGui::BeginCombo("##language", translate("language.name")))
				{
					for (const auto& [code, strings] : languages())
					{
						ImGui::PushID(code.c_str());
						if (ImGui::Selectable(strings.at("language.name").c_str(), active == &strings))
						{
							game::funcs::Dvar_SetString(get_dvar(), code.c_str());
						}
						ImGui::PopID();
					}
					ImGui::EndCombo();
				}
			}
		};
	}

	void initialize()
	{
		game::funcs::Dvar_RegisterString(language_dvar, "en", game::structs::DVAR_ARCHIVE, "");
		update();
	}

	void register_selector(settings::Category* category)
	{
		settings::register_setting(new language_selector(), category);
	}

	void update()
	{
		const auto& catalogs = languages();
		const auto it = catalogs.find(game::get_dvar_string(language_dvar));
		active = it == catalogs.end() ? &catalogs.at("en") : &it->second;
	}

	const char* translate(const char* key)
	{
		if (!key || !*key)
		{
			return key;
		}
		const auto& english = languages().at("en");
		const auto& current = active ? *active : english;
		const auto it = current.find(key);
		if (it != current.end())
		{
			return it->second.c_str();
		}
		const auto fallback = english.find(key);
		return fallback == english.end() ? key : fallback->second.c_str();
	}
}
