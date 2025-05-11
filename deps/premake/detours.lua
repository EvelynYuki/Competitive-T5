dependencies.detours = {
    source = path.join(dependencies.basePath, "detours")
}

function dependencies.detours.import()
    includedirs { path.join(dependencies.detours.source, "include") }
    libdirs { path.join(dependencies.detours.source, "lib") }
    links { "detours" }
end

function dependencies.detours.project()
    -- No project function needed since we're using pre-built lib
end

table.insert(dependencies, dependencies.detours)
