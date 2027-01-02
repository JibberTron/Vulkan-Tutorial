#include "Vlk_Surface.hpp"

namespace vlk
{
    Surface::~Surface()
    {
        if(surface != VK_NULL_HANDLE)
        {
            std::cout << "Destroyed Surface\n";
            vkDestroySurfaceKHR(instance, surface, nullptr);
        }
    }

    void Surface::CreateSurface(const VkInstance _instance, GLFWwindow* window)
    {
        std::cout << "Creating Surface\n";
        instance = _instance;

        if(glfwCreateWindowSurface(instance, window, nullptr, &surface) != VK_SUCCESS)
        {
            throw std::runtime_error("failed to create window surface");
        }else{
            std::cout << "Created Window Surface\n";
        }
    }
}