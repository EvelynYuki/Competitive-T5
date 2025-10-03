
dependencies = {
    basePath = "deps"
}

function dependencies.load()
    dir = path.join(dependencies.basePath, "premake/*.lua")
    deps = os.matchfiles(dir)

    for i, dep in pairs(deps) do
        dep = dep:gsub(".lua", "")
        require(dep)
    end
end

function dependencies.imports()
    for i, proj in pairs(dependencies) do
        if type(i) == 'number' then
            proj.import()
        end
    end
end

function dependencies.projects()
    for i, proj in pairs(dependencies) do
        if type(i) == 'number' then
            proj.project()
        end
    end
end

dependencies.load()

workspace "competitive-t5"
    startproject "plugin"
    location "./build"
    objdir "%{wks.location}/obj"
    targetdir "%{wks.location}/bin/%{cfg.platform}/%{cfg.buildcfg}"

    configurations { "Release" }
    language "C++"
    cppdialect "C++20"
    architecture "x86"
    systemversion "latest"
    symbols "On"
    staticruntime "Off"
    warnings "Extra"
    characterset "ASCII"

    filter "configurations:Release"
        optimize "Size"
        buildoptions { "/GL" }
        linkoptions { "/LTCG" }
        defines { "NDEBUG" }
        runtime "Release"
    filter {}

project "plugin"
    kind "SharedLib"
    language "C++"

    targetname "competitive-t5"

    pchheader "std_include.hpp"
    pchsource "src/plugin/std_include.cpp"

    files { "./src/plugin/**.rc", "./src/plugin/**.hpp", "./src/plugin/**.cpp", "./src/plugin/resources/**.*" }

    includedirs { "./src/plugin", "./src/common", "%{prj.location}/src" }

    resincludedirs { "$(ProjectDir)src" }

    links { "common" }

    dependencies.imports()

    -- regenerating resets it in the project so im doing it this way
    postbuildcommands {
        'move /Y "$(ProjectDir)\\bin\\Release\\competitive-t5.dll" "%LocalAppData%\\Plutonium\\plugins"'
    }

project "common"
    kind "StaticLib"
    language "C++"

    files { "./src/common/**.hpp", "./src/common/**.cpp" }

    includedirs { "./src/common", "%{prj.location}/src" }

    resincludedirs { "$(ProjectDir)src" }

    dependencies.imports()

group "Dependencies"
    dependencies.projects()