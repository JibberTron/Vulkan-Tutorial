#pragma once

#include "Vlk_Instance.hpp"

namespace vlk
{
    class Pipeline
    {
        private:
            VkDevice device = VK_NULL_HANDLE;
            
            void CreateGraphicsPipeline();
            VkPipelineShaderStageCreateInfo CreateShaderStage(VkShaderStageFlagBits flags, VkShaderModule module);
            VkShaderModule CreateShaderModule(const std::vector<char> &code);

        public:
            Pipeline() = default;
            Pipeline(const Pipeline &) = delete;
            Pipeline(Pipeline &&) = delete;
            Pipeline &operator=(const Pipeline &) = delete;
            Pipeline &operator=(Pipeline &&) = delete;
            ~Pipeline();

            void InitGraphicsPipeline(VkDevice _device);
    };
}