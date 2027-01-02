#pragma once

#include "Vlk_Instance.hpp"

namespace vlk
{
    class Device
    {
        private:
            VkPhysicalDevice physicalDevice = VK_NULL_HANDLE;
            VkDevice device = VK_NULL_HANDLE;
            VkQueue graphicsQueue = VK_NULL_HANDLE;
            VkQueue presetQueue = VK_NULL_HANDLE;
            VkSurfaceKHR surface= VK_NULL_HANDLE;
            vlk_type::QueueFamilyIndices queueFamilyIndices;
            vlk_type::SwapChainSupportDetails swapChainDetails;

            void PickPhysicalDevice(const VkInstance instance);
            void CreateLogicalDevice();
            vlk_type::SwapChainSupportDetails QuerySwapChainSupport(VkPhysicalDevice device);
            bool CheckExtensionSupport(VkPhysicalDevice device);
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
            VkPhysicalDevice GetPhysicalDevice() const { return physicalDevice; }
            vlk_type::QueueFamilyIndices GetQueueFamilyIndices() const { return queueFamilyIndices; }
            vlk_type::SwapChainSupportDetails GetSwapChainSupportDetails() const { return swapChainDetails; }
    };
}