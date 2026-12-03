set(_saved_build_testing "${BUILD_TESTING}")
set(BUILD_TESTING OFF) # keep subprocess' own CxxTest suite out of our build
add_subdirectory(libs/subprocess-0.6.0)
set(BUILD_TESTING "${_saved_build_testing}")
unset(_saved_build_testing)

add_subdirectory(libs/Catch2-3.16.1)

file(GLOB TEST_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp")

add_executable(aoc_tests ${TEST_SOURCES})
target_compile_features(aoc_tests PRIVATE cxx_std_20)
target_include_directories(aoc_tests PRIVATE "${CMAKE_SOURCE_DIR}/src")
target_link_libraries(aoc_tests PRIVATE Catch2::Catch2WithMain subprocess)
target_compile_definitions(aoc_tests PRIVATE
	AOC_EXE="$<TARGET_FILE:AoC>"
	AOC_DIR="$<TARGET_FILE_DIR:AoC>")
add_dependencies(aoc_tests AoC)

include(Catch)
catch_discover_tests(aoc_tests)
