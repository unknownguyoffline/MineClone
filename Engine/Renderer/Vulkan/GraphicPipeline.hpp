#pragma once
#include <vector>
#include <vulkan/vulkan.h>

class GraphicPipeline
{
  public:
    GraphicPipeline();
    void SetVertexShader(VkShaderModule shaderModule);
    void SetFragmentShader(VkShaderModule shaderModule);

    VkPipeline GetHandle();

    void EnableWireFrame(VkBool32 enable);
    void EnableDepthTesting(VkBool32 enable);

    void Create(VkRenderPass renderPass, uint32_t subpass, VkPipelineLayout pipelineLayout);
    void AddVertexAttribute(uint32_t binding, uint32_t location, uint32_t offset, VkFormat format);
    void AddVertexBinding(uint32_t binding, uint32_t stride, VkVertexInputRate inputRate);

    void AddColorBlendAttachment();

  private:
    std::vector<VkPipelineColorBlendAttachmentState> mColorBlendAttachments;
    std::vector<VkVertexInputAttributeDescription> mAttributes;
    std::vector<VkVertexInputBindingDescription> mBindings;
    VkShaderModule mVertexShaderModule;
    VkShaderModule mFragmentShaderModule;
    VkPipeline mHandle;
    VkBool32 mDepthTestingEnabled;
    VkBool32 mWireFrameEnabled;
};