cmake_minimum_required(VERSION 3.20)
project(cadandpreprocessor LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(cadandpreprocessor
  src/main.cpp
  src/application/CommandManager.cpp
  src/application/Threading/KernelDispatcher.cpp
  src/domain/state/GeometryStateManager.cpp
  src/domain/model/FeatureTree.cpp
  src/infrastructure/parasolid/GeometryKernelFacade.cpp
)

target_include_directories(cadandpreprocessor PRIVATE src)

if (MSVC)
  target_compile_options(cadandpreprocessor PRIVATE /utf-8)
endif()

