#include "Vlk_Pipeline.hpp"

namespace vlk
{
    Pipeline::~Pipeline()
    {
        std::cout << "Destroyed Graphics Pipeline\n";
    }

    void Pipeline::InitGraphicsPipeline(VkDevice _device)
    {
        std::cout << "Initialize Graphics Pipeline\n";
        device = _device;
        CreateGraphicsPipeline();
    }

    void Pipeline::CreateGraphicsPipeline()
    {
        std::cout << "Creating Graphics Pipeline\n";
        std::vector<char> vertShader = VulkanConfig::readFile("Shaders/Shader.vert.spv");
        std::vector<char> fragShader = VulkanConfig::readFile("Shaders/Shader.frag.spv");

        VkShaderModule vertexShader = CreateShaderModule(vertShader);
        VkShaderModule fragmentShader = CreateShaderModule(fragShader);

        VkPipelineShaderStageCreateInfo vertexCreateInfo = CreateShaderStage(VK_SHADER_STAGE_VERTEX_BIT, vertexShader);
        VkPipelineShaderStageCreateInfo fragmentCreateInfo = CreateShaderStage(VK_SHADER_STAGE_FRAGMENT_BIT, fragmentShader);

        VkPipelineShaderStageCreateInfo shaderStages[] =
        {
            vertexCreateInfo,
            fragmentCreateInfo
        };

        vkDestroyShaderModule(device, vertexShader, nullptr);
        vkDestroyShaderModule(device, fragmentShader, nullptr);
    }

    VkPipelineShaderStageCreateInfo Pipeline::CreateShaderStage(VkShaderStageFlagBits flags, VkShaderModule module)
    {
        VkPipelineShaderStageCreateInfo retval{};
        retval.sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
        retval.flags = flags;
        retval.module = module;
        retval.pName = "main";

        return retval;
    }

    VkShaderModule Pipeline::CreateShaderModule(const std::vector<char> &code)
    {
        VkShaderModuleCreateInfo shaderInfo{};
        shaderInfo.sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO;
        shaderInfo.codeSize = code.size();
        shaderInfo.pCode = reinterpret_cast<const uint32_t *>(code.data());

        VkShaderModule shader{};

        if(vkCreateShaderModule(device, &shaderInfo, VK_NULL_HANDLE, &shader) != VK_SUCCESS)
        {
            throw std::runtime_error("failed to create shader module");
        }

        return shader;
    }
}