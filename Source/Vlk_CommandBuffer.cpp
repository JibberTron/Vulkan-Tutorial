#include "Vlk_CommandBuffer.hpp"

namespace vlk
{
    CommandBuffer::~CommandBuffer()
    {
        std::cout << "Destroyed Command Buffer\n";
    }

    void CommandBuffer::InitCommandBuffer()
    {
        std::cout << "Initialized Command Buffer\n";
    }
}