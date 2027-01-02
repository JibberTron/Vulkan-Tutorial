#pragma once

#include "Vlk_Instance.hpp"

namespace vlk
{
    class Pipeline
    {
        private:
            VkDevice device = VK_NULL_HANDLE;
            VkPipelineLayout pipelineLayout = VK_NULL_HANDLE;
            VkPipeline graphicsPipeline = VK_NULL_HANDLE;
            VkExtent2D swapChainExtent;

            void CreateGraphicsPipeline(VkExtent2D extent, VkRenderPass renderPass);

            //=========================== VK PIPELINE CREATE HELPER FUNCTIONS ===================================
            VkPipelineShaderStageCreateInfo CreateVkShaderStageCreateInfo(VkShaderStageFlagBits stages, VkShaderModule module);
            VkPipelineDynamicStateCreateInfo CreateVkPipelineDynamicStateCreateInfo(const std::vector<VkDynamicState> &dynState);
            VkPipelineVertexInputStateCreateInfo CreateVkPipelineVertexInputStateCreateInfo(
                VkVertexInputBindingDescription *bindingDescriptions, uint32_t bindingCount,
                VkVertexInputAttributeDescription *attributeDescriptions, uint32_t attributeCount);

            VkPipelineInputAssemblyStateCreateInfo CreateVkPipelineInputAssemblyCreateInfo(VkPrimitiveTopology topology, VkBool32 restartEnabled);
            VkViewport CreateViewportFromWindowDimensions(VkExtent2D extent);
            VkRect2D CreateScissorFromWindowDimensions(VkExtent2D extent);
            VkPipelineViewportStateCreateInfo CreateVkPipelineViewportStateCreateInfo(VkViewport *viewport, uint32_t viewportCount,
                VkRect2D *scissor, uint32_t scissorCount);

            VkPipelineRasterizationStateCreateInfo CreateVkPipelineRasterizationStateCreateInfo(VkPolygonMode polyFill, float lineWidth, 
                VkCullModeFlags cullMode, VkFrontFace frontFace);

            VkPipelineMultisampleStateCreateInfo CreateVkPipelineMultisampleStateCreateInfo(VkBool32 sampleEnabled, VkSampleCountFlagBits flag);
            VkPipelineDepthStencilStateCreateInfo CreateVkPipelineDepthStencilStateCreateInfo();
            VkPipelineColorBlendAttachmentState CreateVkPipelineColorBlendAttachmentState();
            VkPipelineColorBlendStateCreateInfo CreateVkPipelineColorBlendStateCreateInfo(VkPipelineColorBlendAttachmentState *attachment,
                uint32_t attachmentCount);

            VkPipelineLayoutCreateInfo CreateVkPipelineLayoutCreateInfo();
            VkGraphicsPipelineCreateInfo CreateVkGraphicsPipelineCreateInfo(vlk_type::PipelineConfigInfo &pipeline);
            VkShaderModule CreateVkShaderModule(const std::vector<char> &code);

        public:
            Pipeline() = default;
            Pipeline(const Pipeline &) = delete;
            Pipeline(Pipeline &&) = delete;
            Pipeline &operator=(const Pipeline &) = delete;
            Pipeline &operator=(Pipeline &&) = delete;
            ~Pipeline();

            void InitGraphicsPipeline(VkDevice _device, VkExtent2D extent, VkRenderPass renderPass);
    };
}