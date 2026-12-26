cmake_minimum_required(VERSION 3.26.0)
project(PL3DGE VERSION 1.0.0)
cmake_policy(SET CMP0074 NEW)
cmake_policy(SET CMP0091 NEW)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_MODULE_PATH "${CMAKE_SOURCE_DIR}/source/cmake")
find_package(OpenGL REQUIRED)
find_package(GLFW3 REQUIRED)

add_executable(PL3DGE 
    "neon-vista/source/neon-vista.cpp"
    "source/rendering/glad.c"
	"source/utilities/utilities.cpp"
    "source/rendering/renderer.cpp" 
    "source/windowing/windowing.cpp"
    "neon-vista/source/gameplay/world/initialize/initialize.cpp"
    "source/physics/physics.cpp"
    "source/audio/audio.cpp"
    "source/motor/PL3DGE.cpp"
    "neon-vista/source/gameplay/main-menu/main-menu.cpp" 
    "neon-vista/source/gameplay/settings/settings.cpp"
)

add_custom_command(TARGET PL3DGE POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_SOURCE_DIR}/source/rendering/shaders"
        "$<TARGET_FILE_DIR:PL3DGE>/source/rendering/shaders"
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
    "${CMAKE_SOURCE_DIR}/source"
    "${CMAKE_SOURCE_DIR}/external/include"
    "${CMAKE_SOURCE_DIR}/neon-vista/source/gameplay"
)

target_link_libraries(PL3DGE 
    ${GLFW3_LIBRARY} 
    OpenGL::GL
)