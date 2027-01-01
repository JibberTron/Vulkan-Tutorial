#pragma once

#include "Vlk_Instance.hpp"

namespace vlk
{
    class Surface
    {
        private:
            VkSurfaceKHR surface = VK_NULL_HANDLE;
            VkInstance instance = VK_NULL_HANDLE;

        public:
            Surface() = default;
            Surface(const Surface &) = delete;
            Surface(Surface &&) = delete;
            Surface &operator=(const Surface &) = delete;
            Surface &operator=(Surface &&) = delete;
            ~Surface();
        
            void CreateSurface(const VkInstance _instance, GLFWwindow* window);
            
            VkSurfaceKHR GetSurface() const { return surface; }
    };
}