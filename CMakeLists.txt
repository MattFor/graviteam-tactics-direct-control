cmake_minimum_required(VERSION 3.21)
project(graviteam-tactics-direct-control VERSION 1.1.0 LANGUAGES CXX)

if(NOT WIN32 OR NOT CMAKE_SIZEOF_VOID_P EQUAL 8 OR MSVC)
	message(FATAL_ERROR "Build with MinGW-w64 for 64-bit Windows: cmake --preset mingw")
endif()

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_SHARED_LIBRARY_PREFIX "")
add_compile_options(-Wall -Wextra -fno-exceptions -fno-rtti)
# no runtime DLLs: the game folder has none of them
add_link_options(-static)

add_library(direct-control SHARED src/direct-control.cpp)

# cmake --install build --prefix "<game folder>"
install(TARGETS direct-control RUNTIME DESTINATION modkit/mods)
install(FILES direct-control.ini DESTINATION modkit/mods)
