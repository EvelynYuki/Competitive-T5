imgui = {
    source = path.join(dependencies.basePath, "imgui")
}

function imgui.import()
    imgui.includes()
    links { "imgui" }
end

function imgui.includes()
    includedirs {
        path.join(imgui.source),
        path.join(imgui.source, "backends")
    }
end

function imgui.project()
    project "imgui"
        kind "StaticLib"
        language "C++"
        cppdialect "C++17"
        staticruntime "Off"

        imgui.includes()

        files {
            path.join(imgui.source, "*.cpp"),
            path.join(imgui.source, "*.h"),
            path.join(imgui.source, "backends/imgui_impl_dx9.cpp"),
            path.join(imgui.source, "backends/imgui_impl_dx9.h"),
            path.join(imgui.source, "backends/imgui_impl_win32.cpp"),
            path.join(imgui.source, "backends/imgui_impl_win32.h")
        }

        filter "system:windows"
            defines { "IMGUI_IMPL_WIN32_DISABLE_GAMEPAD" }
        filter {}
end

table.insert(dependencies, imgui)