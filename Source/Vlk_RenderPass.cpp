#include "Vlk_RenderPass.hpp"

namespace vlk
{
    RenderPass::~RenderPass()
    {
        if(renderPass != VK_NULL_HANDLE)
        {
            std::cout << "Destroyed Render Pass\n";
            vkDestroyRenderPass(device, renderPass, nullptr);
        }
    }

    void RenderPass::InitRenderPass(VkDevice _device, VkFormat format)
    {
        std::cout << "Initialized Render Pass\n";
        device = _device;
        imageFormat = format;

        CreateRenderPass();
    }

    void RenderPass::CreateRenderPass()
    {
        std::cout << "Creating Render Pass\n";
        VkAttachmentDescription colorAttachment{};
        colorAttachment.format = imageFormat;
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
        }else{
            std::cout << "Created Render Pass\n";
        }    
    }
}