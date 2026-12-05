cmake_minimum_required(VERSION 3.26.0)
project(PL3DGE VERSION 1.0.0)
cmake_policy(SET CMP0074 NEW)
cmake_policy(SET CMP0091 NEW)
# set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>DLL")

set(CMAKE_MODULE_PATH ${CMAKE_MODULE_PATH} "${CMAKE_CURRENT_SOURCE_DIR}/cmake")
find_package(OpenGL REQUIRED)
find_package(GLFW3 REQUIRED)

add_executable(PL3DGE 
	main.cpp 
	glad.c
)

if(MSVC)
    target_link_options(PL3DGE PRIVATE "$<$<CONFIG:Debug>:/NODEFAULTLIB:MSVCRT>")
endif()

target_include_directories(PL3DGE PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/include")

target_link_libraries(PL3DGE ${GLFW3_LIBRARY} OpenGL::GL)