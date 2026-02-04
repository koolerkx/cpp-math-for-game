cmake_minimum_required(VERSION 3.31.6)

project("cpp-math-for-game")

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_MODULE_PATH "${CMAKE_SOURCE_DIR}/cmake")

add_executable(app
  main.cpp
  Math.cpp
)

include(msvc)
set_msvc_runtime(app)
