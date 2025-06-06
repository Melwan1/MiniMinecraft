cmake_minimum_required(VERSION 3.30)
project(MiniMinecraft)

set(CMAKE_CXX_STANDARD 20)
add_compile_options(-Wall -Wextra -Werror -pedantic -std=c++20 -Wold-style-cast)
add_link_options(-lGLEW -lGL -lglut -lpthread)

find_package(OpenGL REQUIRED)
find_package(GLUT REQUIRED)
find_package(GLEW REQUIRED)


add_library(libmc SHARED)
set_target_properties(libmc PROPERTIES OUTPUT_NAME mc)
target_link_libraries(libmc ${OPENGL_LIBRARIES} ${GLEW_LIBRARY} ${GLUT_LIBRARY})
target_include_directories(libmc PUBLIC src)
target_include_directories(libmc PUBLIC ${OPENGL_INCLUDE_DIRS} ${GLUT_INCLUDE_DIRS} ${GLEW_INCLUDE_DIRS})

add_executable(main)
target_link_libraries(main PUBLIC ${OPENGL_LIBRARIES} ${GLEW_LIBRARY} ${GLUT_LIBRARY} libmc)

add_subdirectory(src)