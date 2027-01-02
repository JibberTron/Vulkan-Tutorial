#pragma once

#include "Vlk_Instance.hpp"
#include "Vlk_Device.hpp"

namespace vlk
{
    class CommandBuffer
    {
        private:
            VkDevice device = VK_NULL_HANDLE;
            VkCommandPool commandPool = VK_NULL_HANDLE;
            VkCommandBuffer commandBuffer = VK_NULL_HANDLE;

            void CreateCommandPool(vlk_type::QueueFamilyIndices familyIndices);
            void CreateCommandBuffer();

        public:
            CommandBuffer() = default;
            CommandBuffer(const CommandBuffer &) = delete;
            CommandBuffer(CommandBuffer &&) = delete;
            CommandBuffer &operator=(const CommandBuffer &) = delete;
            CommandBuffer &operator=(CommandBuffer &&) = delete;
            ~CommandBuffer();

            void InitCommandBuffer(Device &_device);
            void RecordCommandBuffer(VkCommandBuffer buffer, uint32_t imageIndex);
    };
}