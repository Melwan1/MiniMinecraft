cmake_minimum_required(VERSION 3.30)
project(MiniMinecraft)

set(CMAKE_CXX_STANDARD 20)
add_compile_options(-Wall -Wextra -Werror -pedantic -std=c++20 -g -O0 -fno-inline)
add_link_options(-fsanitize=address)

find_package(OpenGL REQUIRED)
find_package(GLUT REQUIRED)

find_package(GLEW CONFIG QUIET)
if (NOT GLEW_FOUND)
    find_package(GLEW REQUIRED)
endif()

# GLFW/glfw3
set(GLFW_TARGET "")
find_package(GLFW CONFIG QUIET)
if (TARGET GLFW::GLFW)
    set(GLFW_TARGET GLFW::GLFW)
elseif (NOT TARGET GLFW::GLFW)
    find_package(glfw3 CONFIG QUIET)
    if (TARGET glfw)
        set(GLFW_TARGET glfw)
    endif()
endif()

if (NOT GLFW_TARGET)
    message(FATAL_ERROR "Neither GLFW nor glfw3 could be found.")
endif()

add_library(libmc SHARED)
set_target_properties(libmc PROPERTIES OUTPUT_NAME mc)
message(GLEW_LIBRARY: ${GLEW_LIBRARIES})
target_link_libraries(libmc ${OPENGL_LIBRARIES} GLEW::GLEW  ${GLFW_TARGET} ${GLUT_LIBRARIES})
target_include_directories(libmc PUBLIC src)
target_include_directories(libmc PUBLIC ${OPENGL_INCLUDE_DIRS} ${GLUT_INCLUDE_DIRS} ${GLEW_INCLUDE_DIRS} ${GLFW_INCLUDE_DIRS})

add_executable(main)
target_link_libraries(main PUBLIC ${OPENGL_LIBRARIES} ${GLEW_LIBRARY} ${GLFW_TARGET} ${GLUT_LIBRARY} libmc)
target_include_directories(main PUBLIC src)

add_subdirectory(src)