#include "Vlk_SwapChain.hpp"

namespace vlk
{
    SwapChain::~SwapChain()
    {
        std::cout << "Destroyed SwapChain\n";
    }

    void SwapChain::InitSwapChain(VkDevice _device, VkSurfaceKHR _surface)
    {
        std::cout << "Initialized SwapChain\n";

        device = _device;
        surface = _surface;
    }
}