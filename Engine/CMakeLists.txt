cmake_minimum_required(VERSION 3.20.0)

project(Engine)
add_subdirectory(Libraries)

find_package(Vulkan REQUIRED)

file(GLOB sources 
    "${PROJECT_SOURCE_DIR}/Core/*.cpp"
    "${PROJECT_SOURCE_DIR}/Renderer/*.cpp"
    "${PROJECT_SOURCE_DIR}/Renderer/Vulkan/*.cpp"
    "${PROJECT_SOURCE_DIR}/Maths/*.cpp"
)

add_library(Engine STATIC ${sources})
target_link_libraries(Engine glfw)
target_link_libraries(Engine stb)
target_link_libraries(Engine Vulkan::Vulkan)
