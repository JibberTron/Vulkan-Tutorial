#pragma once

#include "Vlk_Device.hpp"
#include "Vlk_Surface.hpp"
#include "Vlk_SwapChain.hpp"

namespace vlk
{
    constexpr uint32_t WIDTH = 800;
    constexpr uint32_t HEIGHT = 600;

    class Window 
    {
        private:
            GLFWwindow *window = nullptr;
            Instance instance;
            Surface surface;
            Device device;
            SwapChain swapChain;

            void InitWindow(); // initialize a glfw window
            void InitVulkan(); // initialize vulkan
            void MainLoop(); // main loop

        public:
            Window() = default;
            Window(const Window &) = delete;
            Window(Window &&) = delete;
            Window &operator=(const Window &) = delete;
            Window &operator=(Window &&) = delete;
            ~Window();

            void Run(); // will be called in main to run program
            bool ShouldCloseWindow() { return glfwWindowShouldClose(window); } // returns a check for events to close the glfw window
    };
}

