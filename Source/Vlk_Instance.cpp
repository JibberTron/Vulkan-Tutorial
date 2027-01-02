#include "Vlk_Instance.hpp"

namespace vlk
{
    // Called by Vulkan when the validation layer generates a debug message.
    // Receives the message information and outputs it to the console.
    static VKAPI_ATTR VkBool32 VKAPI_CALL DebugCallback(
        VkDebugUtilsMessageSeverityFlagBitsEXT messageSevertity,
        VkDebugUtilsMessageTypeFlagsEXT messageType,
        const VkDebugUtilsMessengerCallbackDataEXT* pCallbackData,
        void* pUserData)
    {
        if(messageSevertity >= VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT)
        {
            //std::cout << "Message Severity Warning\n";
        }
        std::cout << "Validation Layer: " << pCallbackData->pMessage << std::endl;
        return VK_FALSE;
    }

    VkResult CreateDebugUtilsMessengerEXT(
        VkInstance _instance,
        const VkDebugUtilsMessengerCreateInfoEXT* pCreateInfo,
        const VkAllocationCallbacks* pAllocator,
        VkDebugUtilsMessengerEXT* pMessenger
    )
    {
        auto func = (PFN_vkCreateDebugUtilsMessengerEXT)vkGetInstanceProcAddr(_instance, "vkCreateDebugUtilsMessengerEXT");
        if(func != nullptr)
        {
            return func(_instance, pCreateInfo, pAllocator, pMessenger);
        }else{
            std::cerr << "failed to find create debug messenger function\n";
            return VK_ERROR_EXTENSION_NOT_PRESENT;
        }
    }

    void DestroyDebugUtilsMessengerEXT(
        VkInstance _instance,
        VkDebugUtilsMessengerEXT messenger,
        const VkAllocationCallbacks* pAllocator
    )
    {
        auto func = (PFN_vkDestroyDebugUtilsMessengerEXT)vkGetInstanceProcAddr(_instance, "vkDestroyDebugUtilsMessengerEXT");
        if(func != nullptr)
        {
            func(_instance, messenger, pAllocator);
        }else{
            std::cerr << "Failed to find destroy debug messenger function!\n";
        }
    }

    Instance::~Instance()
    {
        if(instance != VK_NULL_HANDLE)
        {
            if(VulkanConfig::enableValidationLayers && debugMessenger != VK_NULL_HANDLE)
            {
                std::cout << "Destroyed Debug Messenger\n";
                DestroyDebugUtilsMessengerEXT(instance, debugMessenger, nullptr);
            }
            std::cout << "Destroyed Instance\n";
            vkDestroyInstance(instance, nullptr);
        }
    };

    void Instance::InitInstance()
    {
        std::cout << "Initialize: Instance\n";
        CreateInstance();
        SetupDebugMessenger();
    }

    VkResult Instance::valid_vkCreateInstance(const VkInstanceCreateInfo *pInfo, const VkAllocationCallbacks *pAllocation, VkInstance *pInstance)
    {
        if(pInstance == nullptr || pInfo == nullptr)
        {
            std::cerr << "nullptr passed to required parameter!\n";
            return VK_ERROR_INITIALIZATION_FAILED;
        }
 
        return vkCreateInstance(pInfo, pAllocation, pInstance);
    }

    void Instance::CreateInstance()
    {
        if(VulkanConfig::enableValidationLayers && !CheckValidationLayerSupport())
        {
            throw std::runtime_error("validation layers requested, but not available!");
        }

        std::cout << "Creating Instance\n";
        VkApplicationInfo appInfo{};
        appInfo.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
        appInfo.pApplicationName = "Vulkan Tutorial";
        appInfo.apiVersion = VK_MAKE_VERSION(1, 0, 0);
        appInfo.pEngineName = "No Engine";
        appInfo.engineVersion = VK_MAKE_VERSION(1, 0, 0);
        appInfo.apiVersion = VK_API_VERSION_1_0;

        std::vector<const char*>extensions = GetRequiredInstanceExtensions();

        VkInstanceCreateInfo createInfo{};
        createInfo.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
        createInfo.pApplicationInfo = &appInfo;
        createInfo.enabledExtensionCount = static_cast<uint32_t>(extensions.size());
        createInfo.ppEnabledExtensionNames = extensions.data();

        VkDebugUtilsMessengerCreateInfoEXT debugCreateInfo = {};
        
        if(VulkanConfig::enableValidationLayers)
        {
            createInfo.enabledLayerCount = static_cast<uint32_t>(VulkanConfig::validationLayers.size());
            createInfo.ppEnabledLayerNames = VulkanConfig::validationLayers.data();

            PopulateDebugMessengerCreateInfo(debugCreateInfo);
            createInfo.pNext = (VkDebugUtilsMessengerCreateInfoEXT *)&debugCreateInfo;
        }else{
            createInfo.enabledLayerCount = 0;
        }

        if(valid_vkCreateInstance(&createInfo, nullptr, &instance) != VK_SUCCESS)
        {
            throw std::runtime_error("failed to create vk instance");
        }else{
            std::cout << "Created Instance\n";
        }
    };

    bool Instance::CheckValidationLayerSupport()
    {
        uint32_t layerCount;
        vkEnumerateInstanceLayerProperties(&layerCount, nullptr);

        std::vector<VkLayerProperties> availableLayers(layerCount);
        vkEnumerateInstanceLayerProperties(&layerCount, availableLayers.data()); // returns a list of globally available Vulkan Layers

        for(const char* layers : VulkanConfig::validationLayers)
        {
            bool layerFound = false;
            for(const auto& layerProperties : availableLayers)
            {
                if(strcmp(layers, layerProperties.layerName) == 0)
                {
                    //std::cout << "Layers: " << layers << "\nLayer Properties: " << layerProperties.layerName << "\n";
                    layerFound = true;
                    break;
                }
            }

            if(!layerFound)
            {
                return false;
            }
        }
        return true;
    }

    void Instance::SeeAvailableExtensions()
    {
        uint32_t extensionCount = 0;
        vkEnumerateInstanceExtensionProperties(nullptr, &extensionCount, nullptr);

        std::vector<VkExtensionProperties> extensionProperties(extensionCount);
        vkEnumerateInstanceExtensionProperties(nullptr, &extensionCount, extensionProperties.data()); // returns available instance level extensions

        for(const auto& ext : extensionProperties)
        {
            std::cout << "Available Extensions: " << ext.extensionName << "\n";
        }
    }

    void Instance::SeeAvailableLayers()
    {
        uint32_t layerCount;
        vkEnumerateInstanceLayerProperties(&layerCount, nullptr);

        std::vector<VkLayerProperties> availableLayers(layerCount);
        vkEnumerateInstanceLayerProperties(&layerCount, availableLayers.data());

        for(const auto& layers : availableLayers)
        {
            std::cout << "Available Layers: " << layers.layerName << std::endl;
        }
    }

    void Instance::SetupDebugMessenger()
    {
        if(!VulkanConfig::enableValidationLayers)
        {
            return;
        }

        std::cout << "Creating Debug Messenger\n";
        VkDebugUtilsMessengerCreateInfoEXT createInfo;
        PopulateDebugMessengerCreateInfo(createInfo);

        if(CreateDebugUtilsMessengerEXT(instance, &createInfo, nullptr, &debugMessenger) != VK_SUCCESS)
        {
            throw std::runtime_error("failed to setup debug messenger");
        }else{
            std::cout << "Created Debug Messenger\n";
        }
    }

    void Instance::PopulateDebugMessengerCreateInfo(VkDebugUtilsMessengerCreateInfoEXT &createInfo)
    {
        createInfo = {};
        createInfo.sType = VK_STRUCTURE_TYPE_DEBUG_UTILS_MESSENGER_CREATE_INFO_EXT;
        createInfo.messageSeverity =
            VK_DEBUG_UTILS_MESSAGE_SEVERITY_VERBOSE_BIT_EXT |
            VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT |
            VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT;
        createInfo.messageType =
            VK_DEBUG_UTILS_MESSAGE_TYPE_GENERAL_BIT_EXT |
            VK_DEBUG_UTILS_MESSAGE_TYPE_PERFORMANCE_BIT_EXT |
            VK_DEBUG_UTILS_MESSAGE_TYPE_VALIDATION_BIT_EXT;
        createInfo.pfnUserCallback = DebugCallback;
    }

    std::vector<const char*> Instance::GetRequiredInstanceExtensions()
    {
        uint32_t glfwExtensionCount = 0;
        const char **glfwExtensions;
        glfwExtensions = glfwGetRequiredInstanceExtensions(&glfwExtensionCount);

        std::vector<const char *> extensions(glfwExtensions, glfwExtensions + glfwExtensionCount);

        if(VulkanConfig::enableValidationLayers)
        {
            extensions.push_back(VK_EXT_DEBUG_UTILS_EXTENSION_NAME);
        }

        return extensions;
    }
}