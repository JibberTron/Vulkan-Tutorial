#pragma once

#include "Vlk_Instance.hpp"

namespace vlk
{
    struct PipelineConfigInfo
    {
        PipelineConfigInfo() = default;
        PipelineConfigInfo(const PipelineConfigInfo &) = delete;
        PipelineConfigInfo &operator=(const PipelineConfigInfo &) = delete;

        VkDevice device = VK_NULL_HANDLE;
        VkShaderModule vertShader = VK_NULL_HANDLE;
        VkShaderModule fragShader = VK_NULL_HANDLE;
        VkPipelineShaderStageCreateInfo* shaderStages = nullptr;
        std::vector<VkDynamicState> dynamicStates;
        VkPipelineDynamicStateCreateInfo dynamicStateCreate{};
        VkPipelineVertexInputStateCreateInfo vertexInput{};
        VkPipelineInputAssemblyStateCreateInfo inputAssembly{};
        VkPipelineViewportStateCreateInfo viewport{};
        VkPipelineRasterizationStateCreateInfo rasterizer{};
        VkPipelineMultisampleStateCreateInfo multisample{};
        VkPipelineDepthStencilStateCreateInfo depthStencil{};
        VkPipelineColorBlendAttachmentState colorBlendAttach{};
        VkPipelineColorBlendStateCreateInfo colorBlendState{};
        VkPipelineLayoutCreateInfo layoutCreate{};
        VkGraphicsPipelineCreateInfo graphicsPipeline{};
        uint32_t subpass = 0;

        ~PipelineConfigInfo()
        {
            if(vertShader != VK_NULL_HANDLE)
            {
                vkDestroyShaderModule(device, vertShader, nullptr);
            }
            if(fragShader != VK_NULL_HANDLE)
            {
                vkDestroyShaderModule(device, fragShader, nullptr);
            }
        }
    };

    class Pipeline
    {
        private:
            VkDevice device = VK_NULL_HANDLE;
            VkPipelineLayout pipelineLayout = VK_NULL_HANDLE;
            VkRenderPass renderPass = VK_NULL_HANDLE;
            VkPipeline graphicsPipeline = VK_NULL_HANDLE;
            VkExtent2D swapChainExtent;
            VkFormat swapChainImageFormat;

            void CreateGraphicsPipeline(VkExtent2D extent);
            void CreateRenderPass();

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
            VkGraphicsPipelineCreateInfo CreateVkGraphicsPipelineCreateInfo(PipelineConfigInfo &pipeline);
            VkShaderModule CreateVkShaderModule(const std::vector<char> &code);

        public:
            Pipeline() = default;
            Pipeline(const Pipeline &) = delete;
            Pipeline(Pipeline &&) = delete;
            Pipeline &operator=(const Pipeline &) = delete;
            Pipeline &operator=(Pipeline &&) = delete;
            ~Pipeline();

            void InitGraphicsPipeline(VkDevice _device, VkExtent2D extent, VkFormat format);
            VkRenderPass GetRenderPass() const { return renderPass; }
    };
}