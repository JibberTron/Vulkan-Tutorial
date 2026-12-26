#include "Vlk_Surface.hpp"

namespace vlk
{
    Surface::~Surface()
    {
        std::cout << "Destroyed Surface\n";
        if(surface != VK_NULL_HANDLE)
        {
            vkDestroySurfaceKHR(instance, surface, nullptr);
        }
    }

    void Surface::CreateSurface(const VkInstance _instance, GLFWwindow* window)
    {
        std::cout << "Initialized Surface\n";
        instance = _instance;

        if(glfwCreateWindowSurface(instance, window, nullptr, &surface) != VK_SUCCESS)
        {
            throw std::runtime_error("failed to create window surface");
        }
    }
}