cmake_minimum_required(VERSION 3.21)
project(graviteam-tactics-direct-control VERSION 1.2.1 LANGUAGES CXX)

if(NOT WIN32 OR MSVC)
	message(FATAL_ERROR "Build with MinGW-w64: cmake --preset mingw, or --preset mingw32 for the 32-bit games")
endif()

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_SHARED_LIBRARY_PREFIX "")
add_compile_options(-Wall -Wextra -fno-exceptions -fno-rtti)
# no runtime DLLs: the game folder has none of them
add_link_options(-static)
if(CMAKE_SIZEOF_VOID_P EQUAL 4)
	# the engine keeps the stack at 4 bytes
	add_compile_options(-msse2 -mfpmath=sse -mstackrealign)
endif()

add_library(direct-control SHARED src/direct-control.cpp src/hud.cpp)

# cmake --install build --prefix "<game folder>"
install(TARGETS direct-control RUNTIME DESTINATION modkit/mods)
