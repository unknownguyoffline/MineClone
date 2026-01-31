cmake_minimum_required(VERSION 3.20.0)

project(Engine)

include_directories("${PROJECT_SOURCE_DIR}/../Engine/")

file(GLOB sources 
    "${PROJECT_SOURCE_DIR}/*.cpp"
)

add_executable(game ${sources})
target_link_libraries(game Engine)
