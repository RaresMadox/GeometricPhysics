cmake_minimum_required(VERSION  3.28.3)
project(OpenGL_Project)

include_directories(include)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

file(GLOB SOURCES "src/*.cpp")

find_package(OpenGL REQUIRED)
find_package(glfw3 REQUIRED)
find_package(Threads REQUIRED)

add_executable(MyApp ${SOURCES})

target_link_libraries(MyApp 
    OpenGL::GL 
    glfw 
    Threads::Threads
)

