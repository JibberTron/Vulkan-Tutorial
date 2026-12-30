#pragma once
#include <vulkan/vulkan.h>
#define GLFW_INCLUDE_VULKAN
#include <Glfw/glfw3.h>
#include <vector>
#include <iostream>
#include <stdexcept>
#include <cstdlib>
#include <optional>
#include <set>
#include <string>
#include <cstdint>
#include <limits>
#include <algorithm>
#include <fstream>

namespace VulkanConfig
{
#ifdef NDEBUG
        inline constexpr bool enableValidationLayers = false;
#else
        inline constexpr bool enableValidationLayers = true;
#endif

        inline constexpr uint32_t WIDTH = 800;
        inline constexpr uint32_t HEIGHT = 600;

        inline const std::vector<const char *> validationLayers = {"VK_LAYER_KHRONOS_validation"};
        inline const std::vector<const char *> deviceExtensions = {VK_KHR_SWAPCHAIN_EXTENSION_NAME};

        inline std::vector<char> readFile(const std::string& fileName)
        {
                std::ifstream file(fileName, std::ios::ate | std::ios::binary);
                
                if(!file.is_open())
                {
  
                        throw std::runtime_error("failed to open file");
                }

                size_t fileSize = (size_t)file.tellg();
                std::vector<char> buffer(fileSize);

                file.seekg(0);
                file.read(buffer.data(), fileSize);
                file.close();

                return buffer;
        }
}