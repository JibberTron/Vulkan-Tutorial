#pragma once

#include "Vlk_VulkanConfig.hpp"

namespace vlk_type
{
    struct QueueFamilyIndices
    {
        std::optional<uint32_t> graphicsFamily;
        std::optional<uint32_t> presentFamily;
        bool IsComplete() { return graphicsFamily.has_value() && presentFamily.has_value(); }
    };

    struct SwapChainSupportDetails
    {
        VkSurfaceCapabilitiesKHR capabilities;
        std::vector<VkSurfaceFormatKHR> formats;
        std::vector<VkPresentModeKHR> presents;
    };

    struct PipelineConfigInfo
    {
        PipelineConfigInfo() = default;
        PipelineConfigInfo(const PipelineConfigInfo &) = delete;
        PipelineConfigInfo &operator=(const PipelineConfigInfo &) = delete;

        VkDevice device = VK_NULL_HANDLE;
        VkShaderModule vertShader = VK_NULL_HANDLE;
        VkShaderModule fragShader = VK_NULL_HANDLE;
        VkRenderPass renderPass = VK_NULL_HANDLE;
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
                std::cout << "Destroyed Vertex Shader\n";
                vkDestroyShaderModule(device, vertShader, nullptr);
            }
            if(fragShader != VK_NULL_HANDLE)
            {
                std::cout << "Destroyed Fragment Shader\n";
                vkDestroyShaderModule(device, fragShader, nullptr);
            }
        }
    };
}