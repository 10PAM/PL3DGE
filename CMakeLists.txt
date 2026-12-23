cmake_minimum_required(VERSION 3.26.0)
project(PL3DGE VERSION 1.0.0)
cmake_policy(SET CMP0074 NEW)
cmake_policy(SET CMP0091 NEW)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_MODULE_PATH 
    ${CMAKE_MODULE_PATH} 
    "${CMAKE_CURRENT_SOURCE_DIR}/source/cmake"
)
find_package(OpenGL REQUIRED)
find_package(GLFW3 REQUIRED)

add_executable(PL3DGE 
	"source/neon-vista.cpp" 
	source/utilities/utilities.cpp
	source/glad.c
	"source/core/PL3DGE.cpp" 
    "Neon-Vista/source/neon-vista.cpp" 
    "Neon-Vista/source/include/initialize/inititalize.cpp"
     "source/rendering/renderer.cpp" 
     "source/windowing/windowing.h" 
     "source/windowing/windowing.cpp"
)

set(VENDORS_DIR "${CMAKE_SOURCE_DIR}/vendors")

add_custom_command(TARGET PL3DGE POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_CURRENT_SOURCE_DIR}/source/rendering"
        "$<TARGET_FILE_DIR:PL3DGE>/source/rendering"
    COMMENT "Copying rendering assets to build directory..."
)

add_custom_command(TARGET PL3DGE POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    "${CMAKE_SOURCE_DIR}/source/media"
    "$<TARGET_FILE_DIR:PL3DGE>/source/media"
)

if(MSVC)
    target_link_options(PL3DGE PRIVATE "$<$<CONFIG:Debug>:/NODEFAULTLIB:MSVCRT>")
endif()

target_include_directories(PL3DGE PRIVATE 
    "${CMAKE_CURRENT_SOURCE_DIR}/source"#/source/include"
    "${CMAKE_CURRENT_SOURCE_DIR}/source/vendors/include"
     "Neon-Vista/source/include/"
)

target_link_libraries(PL3DGE 
    ${GLFW3_LIBRARY} 
    OpenGL::GL
)