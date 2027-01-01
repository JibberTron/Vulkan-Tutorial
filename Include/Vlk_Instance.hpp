#pragma once

#include "Vlk_VulkanConfig.hpp"

namespace vlk
{
        class Instance
        {
        private:
            VkInstance instance = VK_NULL_HANDLE;
            VkDebugUtilsMessengerEXT debugMessenger = VK_NULL_HANDLE;
            
            VkResult valid_vkCreateInstance(const VkInstanceCreateInfo *pInfo, const VkAllocationCallbacks *pAllocation, VkInstance *pInstance);
            void CreateInstance();
            void SeeAvailableExtensions();
            void SeeAvailableLayers();
            void SetupDebugMessenger();
            void PopulateDebugMessengerCreateInfo(VkDebugUtilsMessengerCreateInfoEXT &createInfo);
            bool CheckValidationLayerSupport();
            std::vector<const char *> GetRequiredInstanceExtensions();

        public:
            Instance() = default;
            Instance(const Instance &) = delete;
            Instance(Instance &&) = delete;
            Instance &operator=(const Instance &) = delete;
            Instance &operator=(Instance &&) = delete;
            ~Instance();

            void InitInstance();
            
            VkInstance GetInstance() const { return instance; }
    };
}