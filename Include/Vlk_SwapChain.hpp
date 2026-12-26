#pragma once

#include "Vlk_Instance.hpp"

namespace vlk
{
    class SwapChain
    {
        private:
            VkDevice device = VK_NULL_HANDLE;
            VkSurfaceKHR surface = VK_NULL_HANDLE;

        public:
            SwapChain() = default;
            SwapChain(const SwapChain &) = delete;
            SwapChain(SwapChain &&) = delete;
            SwapChain &operator=(const SwapChain &) = delete;
            SwapChain &operator=(SwapChain &&) = delete;
            ~SwapChain();

            void InitSwapChain(VkDevice _device, VkSurfaceKHR _surface);
    };
}