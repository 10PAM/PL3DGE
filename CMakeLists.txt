cmake_minimum_required(VERSION 3.26.0)
project(PL3DGE VERSION 1.0.0)
cmake_policy(SET CMP0074 NEW)
cmake_policy(SET CMP0091 NEW)
# set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>DLL")

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_MODULE_PATH ${CMAKE_MODULE_PATH} "${CMAKE_CURRENT_SOURCE_DIR}/source/cmake")
find_package(OpenGL REQUIRED)
find_package(GLFW3 REQUIRED)

add_executable(PL3DGE 
	source/main.cpp 
	source/include/utils/utils.cpp
	source/glad.c
	 "source/include/PL3DGE/PL3DGE.h" 
	 "source/include/PL3DGE/PL3DGE.cpp" 
	 "source/include/PL3DGE/common/enums.h" 
	 "source/include/PL3DGE/common.h"
)

#target_compile_definitions(PL3DGE PRIVATE
#    ASSETS_DIR="${CMAKE_CURRENT_SOURCE_DIR}/rendering"
#)


add_custom_command(TARGET PL3DGE POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_CURRENT_SOURCE_DIR}/source/rendering"
        "$<TARGET_FILE_DIR:PL3DGE>/source/rendering"
    COMMENT "Copying rendering assets to build directory..."
)

if(MSVC)
    target_link_options(PL3DGE PRIVATE "$<$<CONFIG:Debug>:/NODEFAULTLIB:MSVCRT>")
endif()

target_include_directories(PL3DGE PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/source/include")

target_link_libraries(PL3DGE ${GLFW3_LIBRARY} OpenGL::GL)