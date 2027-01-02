#pragma once

#include "Vlk_Instance.hpp"
#include "Vlk_Device.hpp"

namespace vlk
{
    class SwapChain
    {
        private:
            VkDevice device = VK_NULL_HANDLE;
            VkSurfaceKHR surface = VK_NULL_HANDLE;
            VkSwapchainKHR swapChain = VK_NULL_HANDLE;
            VkFormat swapChainImageFormat;
            VkExtent2D swapChainExtent;
            GLFWwindow *glfwWindow = nullptr;
            vlk_type::SwapChainSupportDetails supportDetails;
            vlk_type::QueueFamilyIndices familyIndices;
            std::vector<VkImage> swapChainImages;
            std::vector<VkImageView> swapChainImageViews;
            std::vector<VkFramebuffer> swapChainFramebuffer;

            VkSurfaceFormatKHR ChooseSwapSurfaceFormat(const std::vector<VkSurfaceFormatKHR> &availableFormats);
            VkPresentModeKHR ChooseSwapSurfacePresent(const std::vector<VkPresentModeKHR> &availablePresents);
            VkExtent2D ChooseSwapExtent(const VkSurfaceCapabilitiesKHR &capabilities);

            void CreateSwapChain();
            void CreateImageViews();
            void CreateFrameBuffer(VkRenderPass renderpass);
            
    public:
            SwapChain() = default;
            SwapChain(const SwapChain &) = delete;
            SwapChain(SwapChain &&) = delete;
            SwapChain &operator=(const SwapChain &) = delete;
            SwapChain &operator=(SwapChain &&) = delete;
            ~SwapChain();
            
            void InitSwapChain(Device &_device, VkSurfaceKHR _surface, GLFWwindow *window);
            void InitFrameBuffer(VkRenderPass renderpass);

            VkExtent2D GetSwapChainExtent() const { return swapChainExtent; }
            VkFormat GetSwapChainImageFormat() const { return swapChainImageFormat; }
    };
}