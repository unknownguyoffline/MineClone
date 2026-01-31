#pragma once
#include <vector>
#include <vulkan/vulkan.h>

class RenderPass
{
    public:
        void Create();
        void SetColorAttachment(uint32_t index, VkFormat format, VkImageLayout finalLayout, VkAttachmentLoadOp loadOp, VkAttachmentStoreOp storeOp, VkSampleCountFlagBits sampleCount = VK_SAMPLE_COUNT_1_BIT);
        void EnableDepthAttachment(VkFormat format, VkAttachmentLoadOp loadOp, VkAttachmentStoreOp storeOp);
        void DisableDepthAttachment();

        void AddSubpassDescription();
    private:
        VkRenderPass mHandle;
        std::vector<VkFramebuffer> mFramebuffers;

        VkAttachmentDescription mColorAttachmentDescriptions[8];
        VkAttachmentDescription mDepthAttachment;
        VkBool32 mDepthEnabled;
};