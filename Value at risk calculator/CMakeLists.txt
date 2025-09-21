cmake_minimum_required(VERSION 3.15)
project(myengine LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(Python3 COMPONENTS Interpreter Development.Module REQUIRED)
find_package(pybind11 CONFIG REQUIRED)

# (optional) keep your hello test module
add_library(hello MODULE hello.cpp)
target_link_libraries(hello PRIVATE Python3::Module)
set_target_properties(hello PROPERTIES PREFIX "" SUFFIX ".pyd")

# --- build the real engine python module ---
pybind11_add_module(myengine engine.cpp engine_bindings.cpp)
target_link_libraries(myengine PRIVATE Python3::Module)
set_target_properties(myengine PROPERTIES 
  PREFIX "" 
  SUFFIX ".pyd"
  LIBRARY_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}"
)