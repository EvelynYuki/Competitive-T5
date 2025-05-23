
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

workspace "t5-mod"
    startproject "client"
    -- startproject "launcher"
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

project "client"
    kind "SharedLib"
    language "C++"

    targetname "steam_api"

    pchheader "std_include.hpp"
    pchsource "src/client/std_include.cpp"

    files { "./src/client/**.rc", "./src/client/**.hpp", "./src/client/**.cpp", "./src/client/resources/**.*" }

    includedirs { "./src/client", "./src/common", "%{prj.location}/src" }

    resincludedirs { "$(ProjectDir)src" }

    links { "common" }

    dependencies.imports()

    postbuildcommands {
        'move /Y "$(ProjectDir)\\bin\\Release\\steam_api.dll" "C:\\Program Files (x86)\\Steam\\steamapps\\common\\Call of Duty Black Ops"'
    }

-- project "launcher"
--     kind "WindowedApp"
--     language "C++"

--     targetname "launcher"

--     pchheader "std_include.hpp"
--     pchsource "src/launcher/std_include.cpp"

--     files { "./src/launcher/**.rc", "./src/launcher/**.hpp", "./src/launcher/**.cpp", "./src/launcher/resources/**.*" }

--     includedirs { "./src/launcher", "./src/common", "%{prj.location}/src" }

--     resincludedirs { "$(ProjectDir)src" }

--     links { "common" }

--     dependencies.imports()

--     postbuildcommands {
--         'move /Y "$(ProjectDir)\\bin\\Release\\launcher.exe" "C:\\Program Files (x86)\\Steam\\steamapps\\common\\Call of Duty Black Ops\\t5-mod.exe"'
--     }

project "common"
    kind "StaticLib"
    language "C++"

    files { "./src/common/**.hpp", "./src/common/**.cpp" }

    includedirs { "./src/common", "%{prj.location}/src" }

    resincludedirs { "$(ProjectDir)src" }

    dependencies.imports()

group "Dependencies"
    dependencies.projects()