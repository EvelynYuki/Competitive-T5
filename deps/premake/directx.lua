dependencies.directx = {
    source = path.join(dependencies.basePath, "directx")
}

function dependencies.directx.import()
    includedirs { path.join(dependencies.directx.source, "include") }
    libdirs { path.join(dependencies.directx.source, "lib") }
    links { "d3d9", "d3dx9" }
end

function dependencies.directx.project()
    -- No project function needed since we're using pre-built lib
end

table.insert(dependencies, dependencies.directx)
