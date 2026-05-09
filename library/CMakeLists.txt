set(CONQU_TARGET conqu)

get_filename_component(CONQU_INCLUDE_PATH "./" ABSOLUTE)
get_filename_component(CONQU_SOURCE_PATH "./" ABSOLUTE)

CollectSources("${CONQU_SOURCE_PATH}" CONQU_SOURCES)

add_library(${CONQU_TARGET} STATIC ${CONQU_SOURCES})
target_include_directories(${CONQU_TARGET} PUBLIC ${CONQU_INCLUDE_PATH})



