#include "Vlk_CommandBuffer.hpp"

namespace vlk
{
    CommandBuffer::~CommandBuffer()
    {
        std::cout << "Destroyed Command Buffer\n";
        if(commandPool != VK_NULL_HANDLE)
        {
            vkDestroyCommandPool(device, commandPool, nullptr);
        }
    }

    void CommandBuffer::InitCommandBuffer(Device &_device)
    {
        std::cout << "Initialized Command Buffer\n";
        device = _device.GetDevice();
        CreateCommandPool(_device.GetQueueFamilyIndices());
        CreateCommandBuffer();
    }

    void CommandBuffer::RecordCommandBuffer(VkCommandBuffer buffer, uint32_t imageIndex)
    {
        std::cout << "Creating Recording of Command Buffer\n";
        VkCommandBufferBeginInfo cmdBegin{};
        cmdBegin.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
        cmdBegin.pInheritanceInfo = nullptr;
        cmdBegin.flags = 0;

        if(vkBeginCommandBuffer(buffer, &cmdBegin) != VK_SUCCESS)
        {
            throw std::runtime_error("failed to begin recording command buffer");
        }else{
            std::cout << "Recording Begin for Command Buffer\n";
        }
    }

    void CommandBuffer::CreateCommandPool(vlk_type::QueueFamilyIndices familyIndices)
    {
        vlk_type::QueueFamilyIndices queueFamilyIndices = familyIndices;

        VkCommandPoolCreateInfo poolInfo{};
        poolInfo.sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO;
        poolInfo.flags = VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT;
        poolInfo.queueFamilyIndex = queueFamilyIndices.graphicsFamily.value();

        if(vkCreateCommandPool(device, &poolInfo, nullptr, &commandPool) != VK_SUCCESS)
        {
            throw std::runtime_error("failed to create command pool");
        }else{
            std::cout << "Created Command Pool\n";
        }
    }

    void CommandBuffer::CreateCommandBuffer()
    {
        std::cout << "Creating Command Buffer\n";
        VkCommandBufferAllocateInfo cmdBufferAlloc{};
        cmdBufferAlloc.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
        cmdBufferAlloc.commandBufferCount = 1;
        cmdBufferAlloc.commandPool = commandPool;
        cmdBufferAlloc.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;

        if(vkAllocateCommandBuffers(device, &cmdBufferAlloc, &commandBuffer) != VK_SUCCESS)
        {
            throw std::runtime_error("failed to allocate command buffer");
        }else{
            std::cout << "Allocated Command Buffer\n";
        }
    }
}