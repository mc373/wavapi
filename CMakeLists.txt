cmake_minimum_required(VERSION 3.20)
project(piper_rest LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_FLAGS_RELEASE "-O3")

# ---- Crow ----
include(FetchContent)
FetchContent_Declare(
  crow
  GIT_REPOSITORY https://github.com/CrowCpp/crow.git
  GIT_TAG        v1.2.0
)
FetchContent_MakeAvailable(crow)

# ---- libpiper (GPL-3) ----
# 假设与本工程同级目录已 clone：
add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/../piper1-gpl/libpiper libpiper-build)

add_executable(piper-rest src/main.cpp)
target_include_directories(piper-rest PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/../piper1-gpl/libpiper/install/include)
target_link_libraries(piper-rest
    crow::crow
    piper::piper          # libpiper 目标
    onnxruntime)          # libpiper 已自带