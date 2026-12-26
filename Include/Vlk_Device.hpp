#pragma once

#include "Vlk_Instance.hpp"

namespace vlk
{
    struct QueueFamilyIndices
    {
        std::optional<uint32_t> graphicsFamily;
        std::optional<uint32_t> presentFamily;
        bool IsComplete() { return graphicsFamily.has_value() && presentFamily.has_value(); }
    };

    struct SwapChainSupportDetails
    {
        VkSurfaceCapabilitiesKHR capabilities;
        std::vector<VkSurfaceFormatKHR> formats;
        std::vector<VkPresentModeKHR> presents;
    };

    class Device
    {
        private:
            VkPhysicalDevice physicalDevice = VK_NULL_HANDLE;
            VkDevice device = VK_NULL_HANDLE;
            VkQueue graphicsQueue = VK_NULL_HANDLE;
            VkQueue presetQueue = VK_NULL_HANDLE;
            VkSurfaceKHR surface= VK_NULL_HANDLE;
            QueueFamilyIndices queueFamilyIndices;
            SwapChainSupportDetails swapChainDetails;

            void PickPhysicalDevice(const VkInstance instance);
            void CreateLogicalDevice();
            SwapChainSupportDetails QuerySwapChainSupport(VkPhysicalDevice device);
            VkSurfaceFormatKHR ChooseSwapSurfaceFormat(const std::vector<VkSurfaceFormatKHR> &formats);
            bool CheckDeviceExtensionSupport(VkPhysicalDevice device);
            bool IsDeviceSuitable(VkPhysicalDevice device);
            void FindQueueFamilies(VkPhysicalDevice device);
            void CheckPhysicalDeviceFeatures(VkPhysicalDeviceFeatures deviceFeatures, VkPhysicalDeviceProperties deviceProperties);

        public:
            Device() = default;
            Device(const Device &) = delete;
            Device(Device &&) = delete;
            Device &operator=(const Device &) = delete;
            Device &operator=(Device &&) = delete;
            ~Device();

            void InitDevice(const VkInstance instance, VkSurfaceKHR _surface);
            VkDevice GetDevice() const { return device; }
            QueueFamilyIndices GetQueueFamilyIndices() const { return queueFamilyIndices; }
            SwapChainSupportDetails GetSwapChainSupportDetails() const { return swapChainDetails; }
    };
}