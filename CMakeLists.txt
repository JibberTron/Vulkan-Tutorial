cmake_minimum_required(VERSION 4.2)

set(PROJECT_NAME VulkanTutorial)

project(${PROJECT_NAME} LANGUAGES C CXX)

if(WIN32)

    if(NOT MSVC)
        message(FATAL_ERROR "This project requires MSVC.")
    endif()

    if(MSVC_VERSION LESS 1950)
        message(FATAL_ERROR "This project requires Visual Studio 2026.")
    endif()

endif()

include(CTest)
enable_testing()

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Vulkan REQUIRED)
find_package(glfw3 REQUIRED)

add_executable(${PROJECT_NAME}  
Source/main.cpp
Source/Vlk_Window.cpp
Source/Vlk_Instance.cpp
Source/Vlk_Device.cpp
Source/Vlk_Surface.cpp
Source/Vlk_SwapChain.cpp
Source/Vlk_Pipeline.cpp
Source/Vlk_CommandBuffer.cpp
Source/Vlk_RenderPass.cpp

Include/Vlk_Window.hpp
Include/Vlk_Instance.hpp
Include/Vlk_Device.hpp
Include/Vlk_VulkanConfig.hpp
Include/Vlk_Surface.hpp
Include/Vlk_SwapChain.hpp
Include/Vlk_Pipeline.hpp
Include/Vlk_CommandBuffer.hpp
Include/Vlk_RenderPass.hpp
Include/Vlk_VulkanTypes.hpp
) 

target_include_directories(${PROJECT_NAME} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/Source)
target_include_directories(${PROJECT_NAME} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/Include)

target_link_libraries(${PROJECT_NAME} PRIVATE Vulkan::Vulkan glfw) 

set_property(TARGET ${PROJECT_NAME} PROPERTY CXX_STANDARD 20) 