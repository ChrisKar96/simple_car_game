cmake_minimum_required(VERSION 3.16)
project(car_game LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(OpenGL REQUIRED)
find_package(GLUT REQUIRED)

add_executable(car_game src/main.cpp)

# OpenGL::GLU is available on CMake >= 3.10 when GLU is found with OpenGL.
# GLUT::GLUT is the modern imported target from FindGLUT.
if(TARGET OpenGL::GLU)
  target_link_libraries(car_game PRIVATE OpenGL::GL OpenGL::GLU)
else()
  target_link_libraries(car_game PRIVATE OpenGL::GL ${OPENGL_glu_LIBRARY})
endif()

if(TARGET GLUT::GLUT)
  target_link_libraries(car_game PRIVATE GLUT::GLUT)
else()
  target_include_directories(car_game PRIVATE ${GLUT_INCLUDE_DIR})
  target_link_libraries(car_game PRIVATE ${GLUT_LIBRARIES})
endif()

# freeglut on Windows needs the dll next to the exe for casual runs;
# document system install / vcpkg instead of vendoring glut32.dll.
install(TARGETS car_game RUNTIME DESTINATION bin)
