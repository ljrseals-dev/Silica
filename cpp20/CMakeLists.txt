cmake_minimum_required(VERSION 3.20)
project(silica-pipeline-cpp20 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(silica_pipeline
  src/host.cpp
  src/pipeline.cpp
  src/stage.cpp
  src/catalog.cpp
  src/defensive.cpp
)

target_include_directories(silica_pipeline PUBLIC include)

add_executable(example_qwen examples/example_qwen.cpp)
target_link_libraries(example_qwen PRIVATE silica_pipeline)

add_executable(example_registry examples/example_registry.cpp)
target_link_libraries(example_registry PRIVATE silica_pipeline)

enable_testing()
add_test(NAME example_qwen COMMAND example_qwen)
add_test(NAME example_registry COMMAND example_registry)