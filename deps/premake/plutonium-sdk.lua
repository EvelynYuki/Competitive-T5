plutonium_sdk = {
	source = path.join(dependencies.basePath, "plutonium-sdk"),
}

function plutonium_sdk.import()
	plutonium_sdk.includes()
end

function plutonium_sdk.includes()
	includedirs {
		plutonium_sdk.source,
	}
end

function plutonium_sdk.project()
	project "plutonium-sdk"
	language "C++"
	kind "Utility"
	warnings "Off"

	plutonium_sdk.includes()

	files {
		path.join(plutonium_sdk.source, "**.hpp"),
	}
end

table.insert(dependencies, plutonium_sdk)