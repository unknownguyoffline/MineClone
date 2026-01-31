#pragma once
#include "Renderer/Camera.hpp"
#include "Renderer/Vulkan/GraphicPipeline.hpp"
#include "Renderer/Vulkan/IndexBuffer.hpp"
#include "Renderer/Vulkan/Swapchain.hpp"
#include "Renderer/Vulkan/Texture.hpp"
#include "Renderer/Vulkan/UniformBuffer.hpp"
#include "Renderer/Vulkan/VertexBuffer.hpp"
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>

struct Vertex
{
    glm::vec3 position;
    glm::vec2 uv;
    glm::vec3 normal;
};

struct ModelViewProjection
{
    glm::mat4 model, view, projection;
    ModelViewProjection() : model(1.f), view(1.f), projection(1.f) {}
};

class Renderer
{
  public:
    void Create(GLFWwindow *window);
    void BeginFrame();
    void EndFrame();
    void SetCamera(const Camera &camera) { mCamera = camera; }
    void Resize(uint32_t width, uint32_t height);

  private:
    void CreateDeferredCombinePipeline();
    void CreateDeferredCombineRenderPassAttachments();
    void CreateDeferredCombineRenderPass();
    void CmdDeferredCombineRenderPass(uint32_t imageIndex);

    void CreateDeferredRenderPassAttachments();
    void CreateDeferredRenderPass();
    void CreateDeferredPipeline();
    void CmdDeferredRenderPass(uint32_t imageIndex);

    void CreateRenderPasses();
    void CreateRenderPassAttachments();

    void CreateDepthAttachments();

    void CreatePipelines();

    void CreateSwapchain(GLFWwindow *window);
    void UpdateCameraUniformBuffer();
    void PresentImage(uint32_t imageIndex);
    void ExecuteRenderCommandBuffer();
    void RecordRenderCommandBuffer(uint32_t imageIndex);
    void Intersection();

  private:
    GLFWwindow *mWindow;
    Texture mTexture;

    VkViewport mViewport;
    VkRect2D mScissor;

    VkImage mDepthImage;
    VkDeviceMemory mDepthImageMemory;
    VkImageView mDepthImageView;

    GraphicPipeline mDeferredCombinePipeline;
    Swapchain mSwapchain;

    VulkanContext mContext;

    std::vector<glm::vec3> mPositions;

    VertexBuffer mInstanceDataBuffer;
    VertexBuffer mVertexBuffer;
    IndexBuffer mIndexBuffer;

    ModelViewProjection mModelViewProjection;
    UniformBuffer mUniformBuffer;

    VkCommandBuffer mRenderCommandBuffer;
    VkSemaphore mImageAcquiredSemaphore;
    VkSemaphore mRendereredSemaphore;

    GraphicPipeline mDeferredPipeline;
    VkRenderPass mDeferredRenderPass;

    VkImage mAlbedoImage;
    VkImage mPositionImage;
    VkImage mNormalImage;

    VkDeviceMemory mAlbedoImageMemory;
    VkDeviceMemory mPositionImageMemory;
    VkDeviceMemory mNormalImageMemory;

    VkImageView mAlbedoImageView;
    VkImageView mPositionImageView;
    VkImageView mNormalImageView;

    VkFramebuffer mDeferredFramebuffer;

    VkSampler mSampler;

    VkRenderPass mDeferredCombineRenderPass;
    std::vector<VkFramebuffer> mDeferredCombineFrameBuffers;

    VkPipelineLayout mDeferredCombinePipelineLayout;

    VkDescriptorSetLayout mDeferredCombineSetLayout;
    VkDescriptorSet mDeferredCombineSet;

    VkPipelineLayout mPipelineLayout;

    Camera mCamera;
};