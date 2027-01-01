#pragma once

#include "Vlk_Instance.hpp"

namespace vlk
{
    class CommandBuffer
    {
        private:

        public:
            CommandBuffer() = default;
            CommandBuffer(const CommandBuffer &) = delete;
            CommandBuffer(CommandBuffer &&) = delete;
            CommandBuffer &operator=(const CommandBuffer &) = delete;
            CommandBuffer &operator=(CommandBuffer &&) = delete;
            ~CommandBuffer();

            void InitCommandBuffer();
    };
}