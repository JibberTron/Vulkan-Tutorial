#pragma once

#include "Vlk_Instance.hpp"

namespace vlk
{
    class RenderPass
    {
        private:
            VkDevice device = VK_NULL_HANDLE;
            VkRenderPass renderPass = VK_NULL_HANDLE;
            VkFormat imageFormat;

            void CreateRenderPass();

        public:
            RenderPass() = default;
            RenderPass(const RenderPass &) = delete;
            RenderPass(RenderPass &&) = delete;
            RenderPass &operator=(const RenderPass &) = delete;
            RenderPass &operator=(RenderPass &&) = delete;
            ~RenderPass();

            void InitRenderPass(VkDevice _device, VkFormat format);
            VkRenderPass GetRenderPass() const { return renderPass; }
    };
}