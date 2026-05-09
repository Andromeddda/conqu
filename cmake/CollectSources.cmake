macro(CollectSources Dir OutSources)
    file(GLOB_RECURSE DirCxxSources CONFIGURE_DEPENDS ${Dir}/*.cpp)
    file(GLOB_RECURSE DirCxxHeaders ${Dir}/*.hpp)
    file(GLOB_RECURSE DirCSources ${Dir}/*.h)
    file(GLOB_RECURSE DirCHeaders ${Dir}/*.h)
    file(GLOB_RECURSE DirAsmSources ${Dir}/*.S)
    set(${OutSources} ${${OutSources}} 
        ${DirCxxSources} ${DirCxxHeaders} ${DirCSources} ${DirCHeaders} ${DirAsmSources})
endmacro()
