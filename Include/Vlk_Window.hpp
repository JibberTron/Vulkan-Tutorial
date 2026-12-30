#pragma once

#include "Vlk_Surface.hpp"
#include "Vlk_SwapChain.hpp"
#include "Vlk_Pipeline.hpp"

namespace vlk
{
    class Window 
    {
        private:
            GLFWwindow *window = nullptr;
            Instance instance;
            Surface surface;
            Device device;
            SwapChain swapChain;
            Pipeline graphicsPipeline;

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

