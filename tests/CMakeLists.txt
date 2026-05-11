set(CONQU_TEST_TARGET conqu_tests)

include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/03597a01ee50ed33e9dfd640b249b4be3799d395.zip
)
# For Windows: prevents overriding the compiler's optimization settings
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

enable_testing()

get_filename_component(CONQU_TEST_SOURCE_PATH "./" ABSOLUTE)

CollectSources("${CONQU_TEST_SOURCE_PATH}" CONQU_TEST_SOURCES)

add_executable(${CONQU_TEST_TARGET} ${CONQU_TEST_SOURCES})
target_include_directories(${CONQU_TEST_TARGET} PUBLIC ${CONQU_TEST_SOURCE_PATH})
target_link_libraries(${CONQU_TEST_TARGET} GTest::gtest_main conqu)

include(GoogleTest)
gtest_discover_tests(${CONQU_TEST_TARGET})
