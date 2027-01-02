#include "Vlk_Device.hpp"

namespace vlk
{
    Device::~Device()
    {
        if(device != VK_NULL_HANDLE)
        {
            std::cout << "Destroyed Device\n";
            vkDestroyDevice(device, nullptr);
        }
    }

    void Device::InitDevice(const VkInstance instance, VkSurfaceKHR _surface)
    {
        std::cout << "Initialized: Device\n";
        surface = _surface;

        PickPhysicalDevice(instance);
        CreateLogicalDevice();
    }

    void Device::PickPhysicalDevice(const VkInstance instance)
    {
        std::cout << "Picking Physical Device\n";
        uint32_t deviceCount;
        vkEnumeratePhysicalDevices(instance, &deviceCount, nullptr);

        if(deviceCount == 0)
        {
            throw std::runtime_error("no physical devices found");
        }

        std::vector<VkPhysicalDevice> availableDevices(deviceCount);
        vkEnumeratePhysicalDevices(instance, &deviceCount, availableDevices.data());

        for(const auto& device : availableDevices)
        {
            if(IsDeviceSuitable(device))
            {
                VkPhysicalDeviceProperties deviceProps;
                vkGetPhysicalDeviceProperties(device, &deviceProps);
                std::cout << "Physical Device: " << deviceProps.deviceName << std::endl;
                physicalDevice = device;
                break;
            }
        }

        if(physicalDevice == VK_NULL_HANDLE)
        {
            throw std::runtime_error("failed to find suitable GPU");
        }else{
            std::cout << "Picked Physical Device\n";
        }
    }

    void Device::CreateLogicalDevice()
    {
        std::cout << "Creating Logical Device\n";
        float presetQueuePriority = 1.0f;
        std::vector<VkDeviceQueueCreateInfo> queueCreateInfo;
        std::set<uint32_t> uniqueQueueFamily = {queueFamilyIndices.graphicsFamily.value(), queueFamilyIndices.presentFamily.value()}; // set will keep all unique values in a sorted manner

        for(uint32_t queueFamily : uniqueQueueFamily)
        {
            VkDeviceQueueCreateInfo createInfo{};
            createInfo.sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO;
            createInfo.pQueuePriorities = &presetQueuePriority;
            createInfo.queueFamilyIndex = queueFamily;
            createInfo.queueCount = 1;
            queueCreateInfo.push_back(createInfo);
        }

        VkPhysicalDeviceFeatures deviceFeatures{};

        VkDeviceCreateInfo deviceCreateInfo{};
        deviceCreateInfo.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO;
        deviceCreateInfo.pQueueCreateInfos = queueCreateInfo.data();
        deviceCreateInfo.queueCreateInfoCount = static_cast<uint32_t>(queueCreateInfo.size());
        deviceCreateInfo.pEnabledFeatures = &deviceFeatures;
        deviceCreateInfo.enabledExtensionCount = static_cast<uint32_t>(VulkanConfig::deviceExtensions.size());
        deviceCreateInfo.ppEnabledExtensionNames = VulkanConfig::deviceExtensions.data();
        deviceCreateInfo.enabledLayerCount = 0;

        // FOR OLDER VULKAN VERSIONS, DEVICE SPECIFIC LAYERS ARE DEPRICATED
        // NEWER VERSION HAVE LAYER COUNT = 0 and ppEnableLayerNames = VK_NULL_HANDLE
        // if(VulkanConfig::enableValidationLayers)
        // {
        //     deviceCreateInfo.enabledLayerCount = static_cast<uint32_t>(VulkanConfig::validationLayers.size());
        //     deviceCreateInfo.ppEnabledLayerNames = VulkanConfig::validationLayers.data();
        // }else{
        //     deviceCreateInfo.enabledLayerCount = 0;
        // }

        if(vkCreateDevice(physicalDevice, &deviceCreateInfo, nullptr, &device) != VK_SUCCESS)
        {
            throw std::runtime_error("failed to create logical device");
        }else{
            std::cout << "Created Logical Device\n";
        }

        vkGetDeviceQueue(device, queueFamilyIndices.graphicsFamily.value(), 0, &graphicsQueue);
        vkGetDeviceQueue(device, queueFamilyIndices.presentFamily.value(), 0, &presetQueue);
    }

    vlk_type::SwapChainSupportDetails Device::QuerySwapChainSupport(VkPhysicalDevice device)
    {
        vlk_type::SwapChainSupportDetails details;
        uint32_t formatCount;
        uint32_t presentCount;

        vkGetPhysicalDeviceSurfaceCapabilitiesKHR(device, surface, &details.capabilities);
        vkGetPhysicalDeviceSurfaceFormatsKHR(device, surface, &formatCount, nullptr);
        vkGetPhysicalDeviceSurfacePresentModesKHR(device, surface, &presentCount, nullptr);
        if(formatCount != 0)
        {
            details.formats.resize(formatCount);
            vkGetPhysicalDeviceSurfaceFormatsKHR(device, surface, &formatCount, details.formats.data());
        }
        if(presentCount != 0)
        {
            details.presents.resize(presentCount);
            vkGetPhysicalDeviceSurfacePresentModesKHR(device, surface, &presentCount, details.presents.data());
        }

        return details;
    }

    bool Device::CheckExtensionSupport(VkPhysicalDevice device)
    {
        uint32_t extensionCount;
        vkEnumerateDeviceExtensionProperties(device, nullptr, &extensionCount, nullptr);

        std::vector<VkExtensionProperties> availableExtensions(extensionCount);
        vkEnumerateDeviceExtensionProperties(device, nullptr, &extensionCount, availableExtensions.data());
        std::set<std::string> requiredExtension = {VulkanConfig::deviceExtensions.begin(), VulkanConfig::deviceExtensions.end()};
        for(const auto& ext : availableExtensions)
        {
            requiredExtension.erase(ext.extensionName);
        }

        return requiredExtension.empty();
    }

    bool Device::IsDeviceSuitable(VkPhysicalDevice device)
    {
        VkPhysicalDeviceFeatures deviceFeatures;
        VkPhysicalDeviceProperties deviceProperties;
        
        vkGetPhysicalDeviceFeatures(device, &deviceFeatures);
        vkGetPhysicalDeviceProperties(device, &deviceProperties);
        //CheckPhysicalDeviceFeatures(deviceFeatures, deviceProperties);

        bool extensionSupport = CheckExtensionSupport(device);
        bool swapChainSupport = false;

        if(!extensionSupport)
        {
            std::cerr << "device does not have swap chain support\n";
        }
        FindQueueFamilies(device);

        if(extensionSupport)
        {
            swapChainDetails = QuerySwapChainSupport(device);
            swapChainSupport = !swapChainDetails.formats.empty() && !swapChainDetails.presents.empty();
        }

        if(!queueFamilyIndices.IsComplete())
        {
            std::cerr << "no family indices found" << std::endl;
            return false;
        }
        return queueFamilyIndices.IsComplete() && extensionSupport && swapChainSupport;
    }

    void Device::FindQueueFamilies(VkPhysicalDevice device)
    {
        queueFamilyIndices = {}; // acts as intialization and a reset to not hold older values
        uint32_t queueFamilyCount;
        vkGetPhysicalDeviceQueueFamilyProperties(device, &queueFamilyCount, nullptr);

        std::vector<VkQueueFamilyProperties> availableQueueFamilies(queueFamilyCount);
        vkGetPhysicalDeviceQueueFamilyProperties(device, &queueFamilyCount, availableQueueFamilies.data()); // grabs GPUs queue family properties

        int i = 0;
        for(const auto& queueFamily : availableQueueFamilies)
        {
            VkBool32 presentSupport = false;
            if(queueFamily.queueFlags & VK_QUEUE_GRAPHICS_BIT)
            {
                queueFamilyIndices.graphicsFamily = i;
            }

            vkGetPhysicalDeviceSurfaceSupportKHR(device, i, surface, &presentSupport);

            if(presentSupport)
            {
                queueFamilyIndices.presentFamily = i;
            }

            if(queueFamilyIndices.IsComplete())
            {
                break;
            }
            ++i;
        }
    }

    void Device::CheckPhysicalDeviceFeatures(VkPhysicalDeviceFeatures deviceFeatures, VkPhysicalDeviceProperties deviceProperties)
    {
        // maybe later do something to where this function will display all the physical devices features
        // VkPhysicalDeviceFeatures and depending on devices features is a vkbool with 1 = true 0 = false
        uint32_t score = 0;
        VkPhysicalDeviceLimits deviceLimits = deviceProperties.limits;
    }
}