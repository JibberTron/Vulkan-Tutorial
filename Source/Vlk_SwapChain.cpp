#include "Vlk_SwapChain.hpp"

namespace vlk
{
    SwapChain::~SwapChain()
    {
        int i = 0;
        if(swapChain != VK_NULL_HANDLE)
        {
            std::cout << "Destroyed SwapChain\n";
            vkDestroySwapchainKHR(device, swapChain, nullptr);
        }

        for(VkFramebuffer framebuffer : swapChainFramebuffer)
        {
            ++i;
            std::cout << "Destroyed Framebuffer " << i << std::endl;
            vkDestroyFramebuffer(device, framebuffer, nullptr);
        }

        i = 0;

        for(VkImageView view : swapChainImageViews)
        {
            ++i;
            std::cout << "Destroyed ImageView " << i << std::endl;
            vkDestroyImageView(device, view, nullptr);
        }
    }

    void SwapChain::InitSwapChain(Device &_device, VkSurfaceKHR _surface, GLFWwindow *window)
    {
        std::cout << "Initialized SwapChain\n";

        surface = _surface;
        glfwWindow = window;
        supportDetails = _device.GetSwapChainSupportDetails();
        familyIndices = _device.GetQueueFamilyIndices();
        device = _device.GetDevice();
        
        CreateSwapChain();
        CreateImageViews();
    }

    void SwapChain::InitFrameBuffer(VkRenderPass renderpass)
    {
        std::cout << "Initialized FrameBuffer\n";
        CreateFrameBuffer(renderpass);
    }

    VkSurfaceFormatKHR SwapChain::ChooseSwapSurfaceFormat(const std::vector<VkSurfaceFormatKHR>& availableFormats)
    {
        for(const VkSurfaceFormatKHR& format : availableFormats)
        {
            if(format.format == VK_FORMAT_B8G8R8A8_SRGB && format.colorSpace == VK_COLOR_SPACE_SRGB_NONLINEAR_KHR)
            {
                return format;
            }
        }
        return availableFormats[0];
    }

    VkPresentModeKHR SwapChain::ChooseSwapSurfacePresent(const std::vector<VkPresentModeKHR>& availablePresents)
    {
        for(const VkPresentModeKHR& present : availablePresents)
        {
            if(present == VK_PRESENT_MODE_MAILBOX_KHR)
            {
                return present;
            }
        }
        return VK_PRESENT_MODE_FIFO_KHR;
    }

    VkExtent2D SwapChain::ChooseSwapExtent(const VkSurfaceCapabilitiesKHR &capabilities)
    {
        if(capabilities.currentExtent.width != std::numeric_limits<uint32_t>::max())
        {
            return capabilities.currentExtent;
        }else{
            int width, height;
            glfwGetFramebufferSize(glfwWindow, &width, &height);
            VkExtent2D actualExtent =
            {
                static_cast<uint32_t>(width),
                static_cast<uint32_t>(height)
            };

            actualExtent.width = std::clamp(actualExtent.width, capabilities.minImageExtent.width, capabilities.maxImageExtent.width);
            actualExtent.height = std::clamp(actualExtent.height, capabilities.minImageExtent.height, capabilities.maxImageExtent.height);

            return actualExtent;
        }
    }

    void SwapChain::CreateSwapChain()
    {
        std::cout << "Creating Swap Chain\n";
        VkSurfaceFormatKHR surfaceFormat = ChooseSwapSurfaceFormat(supportDetails.formats);
        VkPresentModeKHR presentMode = ChooseSwapSurfacePresent(supportDetails.presents);
        VkExtent2D extent = ChooseSwapExtent(supportDetails.capabilities);

        uint32_t imageCount = supportDetails.capabilities.minImageCount + 1;

        if(supportDetails.capabilities.minImageCount > 0 && imageCount > supportDetails.capabilities.minImageCount)
        {
            imageCount = supportDetails.capabilities.maxImageCount;
        }

        uint32_t queueFamilyIndices[] = {familyIndices.graphicsFamily.value(), familyIndices.presentFamily.value()};

        VkSwapchainCreateInfoKHR swapchainCreate{};
        swapchainCreate.sType = VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR;
        swapchainCreate.surface = surface;
        swapchainCreate.minImageCount = imageCount;
        swapchainCreate.imageExtent = extent;
        swapchainCreate.imageFormat = surfaceFormat.format;
        swapchainCreate.imageColorSpace = surfaceFormat.colorSpace;
        swapchainCreate.imageArrayLayers = 1;
        swapchainCreate.imageUsage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT;

        if(familyIndices.graphicsFamily != familyIndices.presentFamily)
        {
            swapchainCreate.imageSharingMode = VK_SHARING_MODE_CONCURRENT;
            swapchainCreate.queueFamilyIndexCount = 2;
            swapchainCreate.pQueueFamilyIndices = queueFamilyIndices;
        }else{
            swapchainCreate.imageSharingMode = VK_SHARING_MODE_EXCLUSIVE;
            swapchainCreate.queueFamilyIndexCount = 0;
            swapchainCreate.pQueueFamilyIndices = nullptr;
        }
        swapchainCreate.preTransform = supportDetails.capabilities.currentTransform;
        swapchainCreate.compositeAlpha = VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR;
        swapchainCreate.presentMode = presentMode;
        swapchainCreate.clipped = VK_TRUE;
        swapchainCreate.oldSwapchain = VK_NULL_HANDLE;

        if(vkCreateSwapchainKHR(device, &swapchainCreate, nullptr, &swapChain) != VK_SUCCESS)
        {
            throw std::runtime_error("swapchain not created");
        }else{
            std::cout << "Created Swap Chain\n";
        }

        vkGetSwapchainImagesKHR(device, swapChain, &imageCount, nullptr);
        swapChainImages.resize(imageCount);
        vkGetSwapchainImagesKHR(device, swapChain, &imageCount, swapChainImages.data());

        swapChainImageFormat = surfaceFormat.format;
        swapChainExtent = extent;
    }

    void SwapChain::CreateImageViews()
    {
        std::cout << "Creating Image View\n";
        swapChainImageViews.resize(swapChainImages.size());

        for (size_t i = 0; i < swapChainImages.size(); ++i)
        {
            VkImageViewCreateInfo viewCreateInfo{};
            viewCreateInfo.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
            viewCreateInfo.image = swapChainImages[i];
            viewCreateInfo.viewType = VK_IMAGE_VIEW_TYPE_2D;
            viewCreateInfo.format = swapChainImageFormat;
            viewCreateInfo.components.r = VK_COMPONENT_SWIZZLE_IDENTITY;
            viewCreateInfo.components.g = VK_COMPONENT_SWIZZLE_IDENTITY;
            viewCreateInfo.components.b = VK_COMPONENT_SWIZZLE_IDENTITY;
            viewCreateInfo.components.a = VK_COMPONENT_SWIZZLE_IDENTITY;
            viewCreateInfo.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
            viewCreateInfo.subresourceRange.baseMipLevel = 0;
            viewCreateInfo.subresourceRange.levelCount = 1;
            viewCreateInfo.subresourceRange.baseArrayLayer = 0;
            viewCreateInfo.subresourceRange.layerCount = 1;

            if(vkCreateImageView(device, &viewCreateInfo, nullptr, &swapChainImageViews[i]) != VK_SUCCESS)
            {
                throw std::runtime_error("failed to create image view");
            }else{
                std::cout << "Created Image View\n";
            }
        }
    }

    void SwapChain::CreateFrameBuffer(VkRenderPass renderpass)
    {
        std::cout << "Creating Frame Buffer\n";
        swapChainFramebuffer.resize(swapChainImageViews.size());

        for (size_t i = 0; i < swapChainImageViews.size(); ++i)
        {
            VkImageView attachment[] = {swapChainImageViews[i]};

            VkFramebufferCreateInfo framebufferInfo{};
            framebufferInfo.sType = VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO;
            framebufferInfo.renderPass = renderpass;
            framebufferInfo.attachmentCount = 1;
            framebufferInfo.pAttachments = attachment;
            framebufferInfo.height = swapChainExtent.height;
            framebufferInfo.width = swapChainExtent.width;
            framebufferInfo.layers = 1;

            if(vkCreateFramebuffer(device, &framebufferInfo, nullptr, &swapChainFramebuffer[i]) != VK_SUCCESS)
            {
                throw std::runtime_error("failed to create framebuffer");
            }else{
                std::cout << "Created Frame Buffer\n";
            }
        }
    }
}