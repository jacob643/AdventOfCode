cmake_minimum_required(VERSION 3.12)
project(AoC LANGUAGES CXX)

include(CTest)

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS "src/*.cpp")
file(GLOB_RECURSE HEADERS CONFIGURE_DEPENDS "src/*.h")

# Keep the entry point out of the reusable core library.
list(FILTER SOURCES EXCLUDE REGEX "/src/AdventOfCode\\.cpp$")

# Catch2 is vendored for the tests, but shared headers currently include it,
# so every target that compiles src/ needs its headers (including the
# generated catch_user_config.hpp). EXCLUDE_FROM_ALL keeps its targets out
# of the default build unless something links them.
add_subdirectory(tests/libs/Catch2-3.16.1 EXCLUDE_FROM_ALL)

# All solver code, minus main(), so tests can call it directly.
add_library(aoc_core STATIC ${SOURCES} ${HEADERS})
target_include_directories(aoc_core PUBLIC src)
target_include_directories(aoc_core PUBLIC
	$<TARGET_PROPERTY:Catch2,INTERFACE_INCLUDE_DIRECTORIES>)
target_compile_features(aoc_core PUBLIC cxx_std_20)

add_executable(AoC src/AdventOfCode.cpp)
target_link_libraries(AoC PRIVATE aoc_core)
target_compile_features(AoC PRIVATE cxx_std_20)

# Maximum optimization for Release builds:
#   - CMAKE_BUILD_TYPE=Release already implies /O2 (maximize speed) on MSVC.
#   - /Ob3 aggressively inlines even in functions not marked inline.
#   - Interprocedural optimization enables /GL + link-time code generation (/LTCG).
if(MSVC)
	target_compile_options(aoc_core PRIVATE $<$<CONFIG:Release>:/Ob3>)
	target_compile_options(AoC PRIVATE $<$<CONFIG:Release>:/Ob3>)
endif()
set_property(TARGET aoc_core PROPERTY INTERPROCEDURAL_OPTIMIZATION_RELEASE TRUE)
set_property(TARGET AoC PROPERTY INTERPROCEDURAL_OPTIMIZATION_RELEASE TRUE)

# Make the puzzle data available next to the executable so days that read
# files (GetInput(year, day)) work regardless of the working directory.
add_custom_command(TARGET AoC POST_BUILD
	COMMAND ${CMAKE_COMMAND} -E copy_directory
		"${CMAKE_SOURCE_DIR}/data"
		"$<TARGET_FILE_DIR:AoC>/data"
)

if(BUILD_TESTING)
	add_subdirectory(tests)
endif()
