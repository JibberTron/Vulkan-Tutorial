#include "Vlk_Window.hpp"

namespace vlk
{
    Window::~Window()
    {
        std::cout << "Destroyed Window\n";
        
        glfwDestroyWindow(window);
        glfwTerminate();
    };

    void Window::Run()
    {
        InitWindow();
        InitVulkan();
        MainLoop();
    }

    void Window::InitWindow()
    {
        std::cout << "Initialized Window\n";
        glfwInit(); // initialize glfw library
        glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
        glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);

        window = glfwCreateWindow(VulkanConfig::WIDTH, VulkanConfig::HEIGHT, "Vulkan", nullptr, nullptr);
    };

    void Window::InitVulkan()
    {
        instance.InitInstance();
        surface.CreateSurface(instance.GetInstance(), window);
        device.InitDevice(instance.GetInstance(), surface.GetSurface());
        swapChain.InitSwapChain(device, surface.GetSurface(), window);
        graphicsPipeline.InitGraphicsPipeline(device.GetDevice(), swapChain.GetSwapChainExtent(), swapChain.GetSwapChainImageFormat());
    };

    void Window::MainLoop()
    {
        while(!ShouldCloseWindow())
        {
            glfwPollEvents();
        }
    };
}