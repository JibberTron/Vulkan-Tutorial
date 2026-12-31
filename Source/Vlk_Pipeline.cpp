#include "Vlk_Pipeline.hpp"

namespace vlk
{
    Pipeline::~Pipeline()
    {
        std::cout << "Destroyed Graphics Pipeline\n";
        if(graphicsPipeline != VK_NULL_HANDLE)
        {
            std::cout << "Destroyed Pipeline\n";
            vkDestroyPipeline(device, graphicsPipeline, nullptr);
        }
        if(pipelineLayout != VK_NULL_HANDLE)
        {
            std::cout << "Destroyed Pipeline Layout\n";
            vkDestroyPipelineLayout(device, pipelineLayout, nullptr);
        }
        if(renderPass != VK_NULL_HANDLE)
        {
            std::cout << "Destroyed Render Pass\n";
            vkDestroyRenderPass(device, renderPass, nullptr);
        }
    }

    void Pipeline::InitGraphicsPipeline(VkDevice _device, VkExtent2D extent, VkFormat format)
    {
        std::cout << "Initialize Graphics Pipeline\n";
        device = _device;
        swapChainExtent = extent;
        swapChainImageFormat = format;

        CreateRenderPass();
        CreateGraphicsPipeline(extent);
    }

    void Pipeline::CreateGraphicsPipeline(VkExtent2D extent)
    {
        std::cout << "Creating Graphics Pipeline\n";
        std::vector<char> vertShader = VulkanConfig::readFile("Shaders/Shader.vert.spv");
        std::vector<char> fragShader = VulkanConfig::readFile("Shaders/Shader.frag.spv");

        PipelineConfigInfo pipelineCreate{};
        pipelineCreate.device = device;
        pipelineCreate.vertShader = CreateVkShaderModule(vertShader);
        pipelineCreate.fragShader = CreateVkShaderModule(fragShader);

        VkPipelineShaderStageCreateInfo vertexShaderCreate = CreateVkShaderStageCreateInfo(VK_SHADER_STAGE_VERTEX_BIT, pipelineCreate.vertShader);
        VkPipelineShaderStageCreateInfo fragmentShaderCreate = CreateVkShaderStageCreateInfo(VK_SHADER_STAGE_FRAGMENT_BIT, pipelineCreate.fragShader);

        VkPipelineShaderStageCreateInfo shaderStages[] =
        {
            vertexShaderCreate,
            fragmentShaderCreate
        };

        pipelineCreate.dynamicStates = {VK_DYNAMIC_STATE_VIEWPORT, VK_DYNAMIC_STATE_SCISSOR};
        
        VkViewport viewport = CreateViewportFromWindowDimensions(extent);
        VkRect2D scissor = CreateScissorFromWindowDimensions(extent);

        pipelineCreate.shaderStages = shaderStages;
        pipelineCreate.dynamicStateCreate = CreateVkPipelineDynamicStateCreateInfo(pipelineCreate.dynamicStates);
        pipelineCreate.vertexInput = CreateVkPipelineVertexInputStateCreateInfo(VK_NULL_HANDLE, 0, VK_NULL_HANDLE, 0);
        pipelineCreate.inputAssembly = CreateVkPipelineInputAssemblyCreateInfo(VK_PRIMITIVE_TOPOLOGY_LINE_LIST, VK_FALSE);
        pipelineCreate.viewport = CreateVkPipelineViewportStateCreateInfo(&viewport, 1, &scissor, 1);
        pipelineCreate.rasterizer = CreateVkPipelineRasterizationStateCreateInfo
        (
            VK_POLYGON_MODE_FILL,
            1.0f, 
            VK_CULL_MODE_BACK_BIT, 
            VK_FRONT_FACE_CLOCKWISE
        );
        pipelineCreate.multisample = CreateVkPipelineMultisampleStateCreateInfo(VK_FALSE, VK_SAMPLE_COUNT_1_BIT);
        pipelineCreate.depthStencil = CreateVkPipelineDepthStencilStateCreateInfo();
        pipelineCreate.colorBlendAttach = CreateVkPipelineColorBlendAttachmentState();
        pipelineCreate.colorBlendState = CreateVkPipelineColorBlendStateCreateInfo(&pipelineCreate.colorBlendAttach, 1);
        pipelineCreate.layoutCreate = CreateVkPipelineLayoutCreateInfo();
        
        if(vkCreatePipelineLayout(device, &pipelineCreate.layoutCreate, nullptr, &pipelineLayout) != VK_SUCCESS)
        {
            throw std::runtime_error("failed to create pipeline layout");
        }

        pipelineCreate.graphicsPipeline = CreateVkGraphicsPipelineCreateInfo(pipelineCreate);

        if(vkCreateGraphicsPipelines(device, VK_NULL_HANDLE, 1, &pipelineCreate.graphicsPipeline, nullptr, &graphicsPipeline) != VK_SUCCESS)
        {
            throw std::runtime_error("failed to create graphics pipeline");
        }
    }

    void Pipeline::CreateRenderPass()
    {
        std::cout << "Initialized RenderPass\n";
        VkAttachmentDescription colorAttachment{};
        colorAttachment.format = swapChainImageFormat;
        colorAttachment.samples = VK_SAMPLE_COUNT_1_BIT;
        colorAttachment.loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR;
        colorAttachment.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
        colorAttachment.stencilLoadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE;
        colorAttachment.stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
        colorAttachment.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
        colorAttachment.finalLayout = VK_IMAGE_LAYOUT_PRESENT_SRC_KHR;

        VkAttachmentReference colorAttachmentRef{};
        colorAttachmentRef.attachment = 0;
        colorAttachmentRef.layout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;

        VkSubpassDescription subpassDesc{};
        subpassDesc.pipelineBindPoint = VK_PIPELINE_BIND_POINT_GRAPHICS;
        subpassDesc.colorAttachmentCount = 1;
        subpassDesc.pColorAttachments = &colorAttachmentRef;

        VkRenderPassCreateInfo renderPassCreate{};
        renderPassCreate.sType = VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO;
        renderPassCreate.attachmentCount = 1;
        renderPassCreate.pAttachments = &colorAttachment;
        renderPassCreate.subpassCount = 1;
        renderPassCreate.pSubpasses = &subpassDesc;

        if(vkCreateRenderPass(device, &renderPassCreate, nullptr, &renderPass) != VK_SUCCESS)
        {
            throw std::runtime_error("failed to create render pass");
        }
    }

    VkPipelineShaderStageCreateInfo Pipeline::CreateVkShaderStageCreateInfo(VkShaderStageFlagBits stages, VkShaderModule module)
    {
        VkPipelineShaderStageCreateInfo retval{};
        retval.sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
        retval.stage = stages;
        retval.module = module;
        retval.pName = "main";

        return retval;
    }

    VkPipelineDynamicStateCreateInfo Pipeline::CreateVkPipelineDynamicStateCreateInfo(const std::vector<VkDynamicState> &dynState)
    {
        VkPipelineDynamicStateCreateInfo retval{};
        retval.sType = VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO;
        retval.dynamicStateCount = static_cast<uint32_t>(dynState.size());
        retval.pDynamicStates = dynState.data();

        return retval;
    }

    VkPipelineVertexInputStateCreateInfo Pipeline::CreateVkPipelineVertexInputStateCreateInfo(
        VkVertexInputBindingDescription *bindingDescriptions, uint32_t bindingCount,
        VkVertexInputAttributeDescription *attributeDescriptions, uint32_t attributeCount)
    {
        VkPipelineVertexInputStateCreateInfo retval{};
        retval.sType = VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO;
        retval.vertexBindingDescriptionCount = bindingCount;
        retval.vertexAttributeDescriptionCount = attributeCount;
        retval.pVertexBindingDescriptions = bindingDescriptions;
        retval.pVertexAttributeDescriptions = attributeDescriptions;

        return retval;
    }

    VkPipelineInputAssemblyStateCreateInfo Pipeline::CreateVkPipelineInputAssemblyCreateInfo(VkPrimitiveTopology topology, VkBool32 restartEnabled)
    {
        VkPipelineInputAssemblyStateCreateInfo retval{};
        retval.sType = VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO;
        retval.topology = topology;
        retval.primitiveRestartEnable = restartEnabled;

        return retval;
    }

    VkViewport Pipeline::CreateViewportFromWindowDimensions(VkExtent2D extent)
    {
        VkViewport retval{};
        retval.x = 0;
        retval.y = 0;
        retval.height = static_cast<float>(extent.height);
        retval.width = static_cast<float>(extent.width);
        retval.minDepth = 0;
        retval.maxDepth = 1;

        return retval;
    }

    VkRect2D Pipeline::CreateScissorFromWindowDimensions(VkExtent2D extent)
    {
        VkRect2D retval{};
        retval.offset = {0, 0};
        retval.extent = extent;

        return retval;
    }

    VkPipelineViewportStateCreateInfo Pipeline::CreateVkPipelineViewportStateCreateInfo(VkViewport *viewport, uint32_t viewportCount,
            VkRect2D *scissor, uint32_t scissorCount)
    {
        VkPipelineViewportStateCreateInfo retval{};
        retval.sType = VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO;
        retval.pViewports = viewport;
        retval.viewportCount = viewportCount;
        retval.pScissors = scissor;
        retval.scissorCount = scissorCount;

        return retval;
    }

    VkPipelineRasterizationStateCreateInfo Pipeline::CreateVkPipelineRasterizationStateCreateInfo(VkPolygonMode polyFill,float lineWidth, 
        VkCullModeFlags cullMode, VkFrontFace frontFace)
    {
        VkPipelineRasterizationStateCreateInfo retval{};
        retval.sType = VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO;
        retval.polygonMode = polyFill;
		retval.lineWidth = lineWidth;
		retval.cullMode = cullMode;
		retval.frontFace = frontFace;
		retval.depthClampEnable = VK_FALSE;
		retval.depthBiasEnable = VK_FALSE;
		retval.depthBiasClamp = 0.0f;
		retval.depthBiasConstantFactor = 0.0f;
		retval.depthBiasSlopeFactor = 0.0f;

        return retval;
    }

    VkPipelineMultisampleStateCreateInfo Pipeline::CreateVkPipelineMultisampleStateCreateInfo(VkBool32 sampleEnabled, VkSampleCountFlagBits flag)
    {
        VkPipelineMultisampleStateCreateInfo retval{};
        retval.sType = VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO;
        retval.sampleShadingEnable = sampleEnabled;
        retval.rasterizationSamples = flag;
        retval.minSampleShading = 1.0f;
        retval.pSampleMask = nullptr;
        retval.alphaToCoverageEnable = VK_FALSE;
        retval.alphaToOneEnable = VK_FALSE;

        return retval;
    }

    VkPipelineDepthStencilStateCreateInfo Pipeline::CreateVkPipelineDepthStencilStateCreateInfo()
    {
        VkPipelineDepthStencilStateCreateInfo retval{};
   
        return retval;
    }

    VkPipelineColorBlendAttachmentState Pipeline::CreateVkPipelineColorBlendAttachmentState()
    {
        VkPipelineColorBlendAttachmentState retval{};
        retval.colorWriteMask = VK_COLOR_COMPONENT_R_BIT | VK_COLOR_COMPONENT_G_BIT | VK_COLOR_COMPONENT_B_BIT | 
            VK_COLOR_COMPONENT_A_BIT;
        retval.blendEnable = VK_FALSE;
        retval.srcAlphaBlendFactor = VK_BLEND_FACTOR_ONE;
        retval.dstAlphaBlendFactor = VK_BLEND_FACTOR_ZERO;
        retval.colorBlendOp = VK_BLEND_OP_ADD;
        retval.srcColorBlendFactor = VK_BLEND_FACTOR_ONE;
        retval.dstColorBlendFactor = VK_BLEND_FACTOR_ZERO;
        retval.alphaBlendOp = VK_BLEND_OP_ADD;

        return retval;
    }

    VkPipelineColorBlendStateCreateInfo Pipeline::CreateVkPipelineColorBlendStateCreateInfo(VkPipelineColorBlendAttachmentState *attachment, 
        uint32_t attachmentCount)
    {
        VkPipelineColorBlendStateCreateInfo retval{};
        retval.sType = VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO;
        retval.logicOpEnable = VK_FALSE;
        retval.logicOp = VK_LOGIC_OP_COPY;
        retval.attachmentCount = attachmentCount;
        retval.pAttachments = attachment;
        retval.blendConstants[0] = 0.0f;
        retval.blendConstants[1] = 0.0f;
        retval.blendConstants[2] = 0.0f;
        retval.blendConstants[3] = 0.0f;

        return retval;
    }

    VkPipelineLayoutCreateInfo Pipeline::CreateVkPipelineLayoutCreateInfo()
    {
        VkPipelineLayoutCreateInfo retval{};
        retval.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
        retval.pPushConstantRanges = nullptr;
        retval.pSetLayouts = nullptr;
        retval.pushConstantRangeCount = 0;
        retval.setLayoutCount = 0;

        return retval;
    }

    VkGraphicsPipelineCreateInfo Pipeline::CreateVkGraphicsPipelineCreateInfo(PipelineConfigInfo &pipeline)
    {
        VkGraphicsPipelineCreateInfo retval{};
        retval.sType = VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO;
        retval.stageCount = 2;
        retval.pStages = pipeline.shaderStages;
        retval.pDynamicState = &pipeline.dynamicStateCreate;
        retval.pVertexInputState = &pipeline.vertexInput;
        retval.pInputAssemblyState = &pipeline.inputAssembly;
        retval.pViewportState = &pipeline.viewport;
        retval.pRasterizationState = &pipeline.rasterizer;
        retval.pMultisampleState = &pipeline.multisample;
        retval.pDepthStencilState = &pipeline.depthStencil;
        retval.pColorBlendState = &pipeline.colorBlendState;
        retval.layout = pipelineLayout;
        retval.subpass = pipeline.subpass;
        retval.renderPass = renderPass;
        retval.basePipelineHandle = VK_NULL_HANDLE;
        retval.basePipelineIndex = -1;

        return retval;
    }

    VkShaderModule Pipeline::CreateVkShaderModule(const std::vector<char> &code)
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