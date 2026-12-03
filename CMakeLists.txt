cmake_minimum_required(VERSION 3.12)
project(AoC LANGUAGES CXX)


file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS "src/*.cpp")
file(GLOB_RECURSE HEADERS CONFIGURE_DEPENDS "src/*.h")

add_executable(AoC ${SOURCES} ${HEADERS})

target_include_directories(AoC PRIVATE src)

target_compile_features(AoC PRIVATE cxx_std_20)

include(CTest)
if(BUILD_TESTING)
	add_subdirectory(tests)
endif()