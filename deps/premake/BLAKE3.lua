BLAKE3 = {
    source = path.join(dependencies.basePath, "BLAKE3/c")
}

function BLAKE3.import()
    links {"BLAKE3"}
    BLAKE3.includes()
end

function BLAKE3.includes()
    includedirs {
        BLAKE3.source
    }
end


function BLAKE3.project()
    project "BLAKE3"
        language "C"

        BLAKE3.includes()

        files {
            path.join(BLAKE3.source,"blake3.c"),
            path.join(BLAKE3.source,"blake3.h"),
            path.join(BLAKE3.source,"blake3_dispatch.c"),
            path.join(BLAKE3.source,"blake3_dispatch.h"),
            path.join(BLAKE3.source,"blake3_portable.c"),
            path.join(BLAKE3.source,"blake3_portable.h"),
            path.join(BLAKE3.source, "blake3_avx512.c"),
            path.join(BLAKE3.source, "blake3_avx2.c"),
            path.join(BLAKE3.source, "blake3_sse2.c"),
            path.join(BLAKE3.source, "blake3_sse41.c")
        }

        kind "StaticLib"
end

table.insert( dependencies, BLAKE3 )