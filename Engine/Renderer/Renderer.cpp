#include "Maths/Ray.hpp"
#include "Renderer/Vulkan/GraphicPipeline.hpp"
#include <print>
#include <string>
#define GLFW_INCLUDE_VULKAN
#include <GLFW/glfw3.h>
#include <Libraries/stb/stb_image.h>
#include <Macro.hpp>
#include <Renderer/Renderer.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <print>
#include <stdlib.h>
#include <vector>

void Renderer::Create(GLFWwindow *window)
{
    mWindow = window;
    mContext.Create(window);
    mContext.SetAsCurrentContext();

    CreateSwapchain(window);
    CreateRenderPasses();

    CreateDepthAttachments();

    mRenderCommandBuffer = allocateCommandBuffers(getDevice(), getCommandPool());
    mRendereredSemaphore = createSemaphore(getDevice());
    mImageAcquiredSemaphore = createSemaphore(getDevice());

    mUniformBuffer.Create(sizeof(mModelViewProjection), VK_SHADER_STAGE_VERTEX_BIT, 0);

    int imageWidth, imageHeight;
    stbi_uc *data = stbi_load("Textures/stone.png", &imageWidth, &imageHeight, nullptr, 4);

    mTexture.Create(1, imageWidth, imageHeight, VK_FORMAT_R8G8B8A8_SRGB);
    mTexture.SetData(data);

    VkDescriptorSetLayoutBinding albedoBinding = {};
    albedoBinding.binding = 0;
    albedoBinding.descriptorCount = 1;
    albedoBinding.descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
    albedoBinding.stageFlags = VK_SHADER_STAGE_FRAGMENT_BIT;

    VkDescriptorSetLayoutBinding positionBinding = {};
    positionBinding.binding = 1;
    positionBinding.descriptorCount = 1;
    positionBinding.descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
    positionBinding.stageFlags = VK_SHADER_STAGE_FRAGMENT_BIT;

    VkDescriptorSetLayoutBinding normalBinding = {};
    normalBinding.binding = 2;
    normalBinding.descriptorCount = 1;
    normalBinding.descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
    normalBinding.stageFlags = VK_SHADER_STAGE_FRAGMENT_BIT;

    VkDescriptorSetLayoutBinding depthBinding = {};
    depthBinding.binding = 3;
    depthBinding.descriptorCount = 1;
    depthBinding.descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
    depthBinding.stageFlags = VK_SHADER_STAGE_FRAGMENT_BIT;

    mDeferredCombineSetLayout = createDescriptorSetLayout(getDevice(), { albedoBinding, positionBinding, normalBinding, depthBinding });
    mDeferredCombinePipelineLayout = createPipelineLayout(getDevice(), { mDeferredCombineSetLayout }, {});
    mPipelineLayout = createPipelineLayout(getDevice(), { mUniformBuffer.GetSetLayout(), mTexture.GetSetLayout() }, {});

    VkDescriptorPoolSize poolSize = {};
    poolSize.descriptorCount = 4;
    poolSize.type = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
    VkDescriptorPool descriptorPool = createDescriptorPool(getDevice(), { poolSize }, 4);

    mDeferredCombineSet = allocateDescriptorSet(getDevice(), descriptorPool, mDeferredCombineSetLayout);

    mSampler = createSampler(getDevice(), VK_FILTER_NEAREST, VK_FILTER_NEAREST, VK_SAMPLER_ADDRESS_MODE_REPEAT, 0);

    // clang-format off

    std::vector<Vertex> vertices = 
    {
        {{-0.5, -0.5,  0.5}, {0.0, 0.0}, { 0.0, 0.0, 1.0}},
        {{ 0.5, -0.5,  0.5}, {1.0, 0.0}, { 0.0, 0.0, 1.0}},
        {{ 0.5,  0.5,  0.5}, {1.0, 1.0}, { 0.0, 0.0, 1.0}},
        {{-0.5,  0.5,  0.5}, {0.0, 1.0}, { 0.0, 0.0, 1.0}},
        
        {{ 0.5, -0.5, -0.5}, {0.0, 0.0}, { 0.0, 0.0,-1.0}},
        {{-0.5, -0.5, -0.5}, {1.0, 0.0}, { 0.0, 0.0,-1.0}},
        {{-0.5,  0.5, -0.5}, {1.0, 1.0}, { 0.0, 0.0,-1.0}},
        {{ 0.5,  0.5, -0.5}, {0.0, 1.0}, { 0.0, 0.0,-1.0}},
        
        {{ 0.5, -0.5,  0.5}, {0.0, 0.0}, { 1.0, 0.0, 0.0}},
        {{ 0.5, -0.5, -0.5}, {1.0, 0.0}, { 1.0, 0.0, 0.0}},
        {{ 0.5,  0.5, -0.5}, {1.0, 1.0}, { 1.0, 0.0, 0.0}},
        {{ 0.5,  0.5,  0.5}, {0.0, 1.0}, { 1.0, 0.0, 0.0}},
        
        {{-0.5, -0.5, -0.5}, {0.0, 0.0}, {-1.0, 0.0, 0.0}},
        {{-0.5, -0.5,  0.5}, {1.0, 0.0}, {-1.0, 0.0, 0.0}},
        {{-0.5,  0.5,  0.5}, {1.0, 1.0}, {-1.0, 0.0, 0.0}},
        {{-0.5,  0.5, -0.5}, {0.0, 1.0}, {-1.0, 0.0, 0.0}},
        
        {{-0.5,  0.5,  0.5}, {0.0, 0.0}, { 0.0, 1.0, 0.0}},
        {{ 0.5,  0.5,  0.5}, {1.0, 0.0}, { 0.0, 1.0, 0.0}},
        {{ 0.5,  0.5, -0.5}, {1.0, 1.0}, { 0.0, 1.0, 0.0}},
        {{-0.5,  0.5, -0.5}, {0.0, 1.0}, { 0.0, 1.0, 0.0}},
        
        {{-0.5, -0.5, -0.5}, {0.0, 0.0}, { 0.0,-1.0, 0.0}},
        {{ 0.5, -0.5, -0.5}, {1.0, 0.0}, { 0.0,-1.0, 0.0}},
        {{ 0.5, -0.5,  0.5}, {1.0, 1.0}, { 0.0,-1.0, 0.0}},
        {{-0.5, -0.5,  0.5}, {0.0, 1.0}, { 0.0,-1.0, 0.0}},
    };
    
    uint32_t indices[] = 
    {
        0, 1, 2, 2, 3, 0,
        4, 5, 6, 6, 7, 4,
        8, 9,10,10,11, 8,
        12,13,14,14,15,12,
        16,17,18,18,19,16,
        20,21,22,22,23,20
    };

    // clang-format on

    for (int i = 0; i < 16 * 16; i++)
    {
        mPositions.push_back(glm::vec3(-8 + (i / 16), -1.f, -8 + (i % 16)));
    }

    mVertexBuffer.Create(sizeof(Vertex) * vertices.size());
    mVertexBuffer.SetData(sizeof(Vertex) * vertices.size(), vertices.data());

    mInstanceDataBuffer.Create(sizeof(glm::vec3) * 1000);
    mInstanceDataBuffer.SetData(sizeof(glm::vec3) * mPositions.size(), mPositions.data());

    mIndexBuffer.Create(sizeof(indices));
    mIndexBuffer.SetData(sizeof(indices), indices);

    mViewport.width = 1920;
    mViewport.height = 1080;
    mViewport.maxDepth = 1.f;
    mViewport.minDepth = 0.f;

    mScissor.extent = { 1920, 1080 };

    CreatePipelines();

    for (VkImageView imageView : mSwapchain.GetImageViews())
    {
        mDeferredCombineFrameBuffers.push_back(createFramebuffer(getDevice(), mDeferredCombineRenderPass, mSwapchain.GetExtent(), { imageView }));
    }

    CreateRenderPassAttachments();
    mDeferredFramebuffer = createFramebuffer(getDevice(), mDeferredRenderPass, mSwapchain.GetExtent(), { mAlbedoImageView, mPositionImageView, mNormalImageView, mDepthImageView });
}

void Renderer::CreateDeferredRenderPassAttachments()
{
    mAlbedoImage = createImage2D(getDevice(), mSwapchain.GetExtent().width, mSwapchain.GetExtent().height, VK_FORMAT_R8G8B8A8_SRGB, VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT | VK_IMAGE_USAGE_SAMPLED_BIT);
    mPositionImage = createImage2D(getDevice(), mSwapchain.GetExtent().width, mSwapchain.GetExtent().height, VK_FORMAT_R32G32B32A32_SFLOAT, VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT | VK_IMAGE_USAGE_SAMPLED_BIT);
    mNormalImage = createImage2D(getDevice(), mSwapchain.GetExtent().width, mSwapchain.GetExtent().height, VK_FORMAT_R32G32B32A32_SFLOAT, VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT | VK_IMAGE_USAGE_SAMPLED_BIT);

    mAlbedoImageMemory = allocateMemoryForImage(getPhysicalDevice(), getDevice(), mAlbedoImage, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);
    mPositionImageMemory = allocateMemoryForImage(getPhysicalDevice(), getDevice(), mPositionImage, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);
    mNormalImageMemory = allocateMemoryForImage(getPhysicalDevice(), getDevice(), mNormalImage, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);

    mAlbedoImageView = createImageView(getDevice(), mAlbedoImage, VK_FORMAT_R8G8B8A8_SRGB, VK_IMAGE_ASPECT_COLOR_BIT);
    mPositionImageView = createImageView(getDevice(), mPositionImage, VK_FORMAT_R32G32B32A32_SFLOAT, VK_IMAGE_ASPECT_COLOR_BIT);
    mNormalImageView = createImageView(getDevice(), mNormalImage, VK_FORMAT_R32G32B32A32_SFLOAT, VK_IMAGE_ASPECT_COLOR_BIT);
}

void Renderer::CreateDeferredCombineRenderPassAttachments() {}

void Renderer::CreateRenderPassAttachments()
{
    CreateDeferredCombineRenderPassAttachments();
    CreateDeferredRenderPassAttachments();
}

void Renderer::CreateDeferredPipeline()
{
    VkShaderModule deferredVertexShaderModule = createShaderFromFile(getDevice(), "Shaders/deferred.vert.spv");
    VkShaderModule deferredFragmentShaderModule = createShaderFromFile(getDevice(), "Shaders/deferred.frag.spv");

    mDeferredPipeline.SetVertexShader(deferredVertexShaderModule);
    mDeferredPipeline.SetFragmentShader(deferredFragmentShaderModule);
    mDeferredPipeline.EnableDepthTesting(true);
    mDeferredPipeline.AddVertexBinding(0, sizeof(Vertex), VK_VERTEX_INPUT_RATE_VERTEX);
    mDeferredPipeline.AddVertexAttribute(0, 0, offsetof(Vertex, position), VK_FORMAT_R32G32B32_SFLOAT);
    mDeferredPipeline.AddVertexAttribute(0, 1, offsetof(Vertex, uv), VK_FORMAT_R32G32_SFLOAT);
    mDeferredPipeline.AddVertexAttribute(0, 2, offsetof(Vertex, normal), VK_FORMAT_R32G32B32_SFLOAT);
    mDeferredPipeline.AddVertexBinding(1, sizeof(glm::vec3), VK_VERTEX_INPUT_RATE_INSTANCE);
    mDeferredPipeline.AddVertexAttribute(1, 3, 0, VK_FORMAT_R32G32B32_SFLOAT);
    mDeferredPipeline.AddColorBlendAttachment();
    mDeferredPipeline.AddColorBlendAttachment();
    mDeferredPipeline.AddColorBlendAttachment();

    mDeferredPipeline.Create(mDeferredRenderPass, 0, mPipelineLayout);
}

void Renderer::CreateDeferredCombinePipeline()
{
    VkShaderModule vertexShaderModule = createShaderFromFile(getDevice(), "Shaders/deferredCombine.vert.spv");
    VkShaderModule fragmentShaderModule = createShaderFromFile(getDevice(), "Shaders/deferredCombine.frag.spv");

    mDeferredCombinePipeline.SetVertexShader(vertexShaderModule);
    mDeferredCombinePipeline.SetFragmentShader(fragmentShaderModule);
    mDeferredCombinePipeline.AddColorBlendAttachment();

    mDeferredCombinePipeline.Create(mDeferredCombineRenderPass, 0, mDeferredCombinePipelineLayout);
}

void Renderer::CreatePipelines()
{
    CreateDeferredPipeline();
    CreateDeferredCombinePipeline();
}

void Renderer::UpdateCameraUniformBuffer()
{
    mCamera.CalculateViewProjection();
    mModelViewProjection.model = glm::translate(glm::mat4(1.f), glm::vec3(0));
    mModelViewProjection.view = mCamera.GetViewProjection().view;
    mModelViewProjection.projection = mCamera.GetViewProjection().projection;
    mModelViewProjection.projection[1][1] *= -1.f;
}

void Renderer::PresentImage(uint32_t imageIndex)
{
    VkSwapchainKHR swapchains[] = { mSwapchain.GetHandle() };

    VkPresentInfoKHR presentInfo = { VK_STRUCTURE_TYPE_PRESENT_INFO_KHR };
    presentInfo.pImageIndices = &imageIndex;
    presentInfo.swapchainCount = 1;
    presentInfo.pSwapchains = swapchains;
    presentInfo.waitSemaphoreCount = 1;
    presentInfo.pWaitSemaphores = &mRendereredSemaphore;

    vkQueuePresentKHR(getQueues().present, &presentInfo);
}

void Renderer::ExecuteRenderCommandBuffer()
{
    VkPipelineStageFlags waitStages[] = { VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT };

    VkSubmitInfo submitInfo = { VK_STRUCTURE_TYPE_SUBMIT_INFO };
    submitInfo.commandBufferCount = 1;
    submitInfo.pCommandBuffers = &mRenderCommandBuffer;
    submitInfo.waitSemaphoreCount = 1;
    submitInfo.pWaitSemaphores = &mImageAcquiredSemaphore;
    submitInfo.signalSemaphoreCount = 1;
    submitInfo.pSignalSemaphores = &mRendereredSemaphore;
    submitInfo.pWaitDstStageMask = waitStages;

    vkQueueSubmit(getQueues().graphic, 1, &submitInfo, VK_NULL_HANDLE);
}

void Renderer::BeginFrame()
{
    Intersection();
    UpdateCameraUniformBuffer();
    vkDeviceWaitIdle(getDevice());
    mUniformBuffer.SetData(sizeof(mModelViewProjection), &mModelViewProjection);

    uint32_t imageIndex = mSwapchain.GetImageIndex(mImageAcquiredSemaphore);

    RecordRenderCommandBuffer(imageIndex);
    ExecuteRenderCommandBuffer();
    PresentImage(imageIndex);
}

void Renderer::Resize(uint32_t width, uint32_t height)
{
    vkDeviceWaitIdle(getDevice());
    mSwapchain.Destroy();
    mSwapchain.Create({ uint32_t(width), uint32_t(height) });

    mViewport.width = width;
    mViewport.height = height;

    mScissor.extent.width = width;
    mScissor.extent.height = height;

    vkDestroyImageView(getDevice(), mDepthImageView, nullptr);
    vkDestroyImageView(getDevice(), mAlbedoImageView, nullptr);
    vkDestroyImageView(getDevice(), mPositionImageView, nullptr);
    vkDestroyImageView(getDevice(), mNormalImageView, nullptr);

    vkDestroyImage(getDevice(), mDepthImage, nullptr);
    vkDestroyImage(getDevice(), mAlbedoImage, nullptr);
    vkDestroyImage(getDevice(), mPositionImage, nullptr);
    vkDestroyImage(getDevice(), mNormalImage, nullptr);

    vkFreeMemory(getDevice(), mDepthImageMemory, nullptr);
    vkFreeMemory(getDevice(), mAlbedoImageMemory, nullptr);
    vkFreeMemory(getDevice(), mPositionImageMemory, nullptr);
    vkFreeMemory(getDevice(), mNormalImageMemory, nullptr);

    vkDestroyFramebuffer(getDevice(), mDeferredFramebuffer, nullptr);

    for (VkFramebuffer frameBuffer : mDeferredCombineFrameBuffers)
        vkDestroyFramebuffer(getDevice(), frameBuffer, nullptr);

    mDeferredCombineFrameBuffers.clear();
    CreateDepthAttachments();

    // mDepthImage = createImage2D(getDevice(), width, height, VK_FORMAT_D32_SFLOAT, VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT);
    // mDepthImageMemory = allocateMemoryForImage(getPhysicalDevice(), getDevice(), mDepthImage, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);
    // mDepthImageView = createImageView(getDevice(), mDepthImage, VK_FORMAT_D32_SFLOAT, VK_IMAGE_ASPECT_DEPTH_BIT);

    CreateDeferredRenderPassAttachments();

    // mAlbedoImage = createImage2D(getDevice(), mSwapchain.GetExtent().width, mSwapchain.GetExtent().height, VK_FORMAT_R8G8B8A8_SRGB, VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT | VK_IMAGE_USAGE_SAMPLED_BIT);
    // mPositionImage = createImage2D(getDevice(), mSwapchain.GetExtent().width, mSwapchain.GetExtent().height, VK_FORMAT_R8G8B8A8_SRGB, VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT | VK_IMAGE_USAGE_SAMPLED_BIT);
    // mNormalImage = createImage2D(getDevice(), mSwapchain.GetExtent().width, mSwapchain.GetExtent().height, VK_FORMAT_R8G8B8A8_SRGB, VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT | VK_IMAGE_USAGE_SAMPLED_BIT);

    // mAlbedoImageMemory = allocateMemoryForImage(getPhysicalDevice(), getDevice(), mAlbedoImage, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);
    // mPositionImageMemory = allocateMemoryForImage(getPhysicalDevice(), getDevice(), mPositionImage, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);
    // mNormalImageMemory = allocateMemoryForImage(getPhysicalDevice(), getDevice(), mNormalImage, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);

    // mAlbedoImageView = createImageView(getDevice(), mAlbedoImage, VK_FORMAT_R8G8B8A8_SRGB, VK_IMAGE_ASPECT_COLOR_BIT);
    // mPositionImageView = createImageView(getDevice(), mPositionImage, VK_FORMAT_R8G8B8A8_SRGB, VK_IMAGE_ASPECT_COLOR_BIT);
    // mNormalImageView = createImageView(getDevice(), mNormalImage, VK_FORMAT_R8G8B8A8_SRGB, VK_IMAGE_ASPECT_COLOR_BIT);

    mDeferredFramebuffer = createFramebuffer(getDevice(), mDeferredRenderPass, mSwapchain.GetExtent(), { mAlbedoImageView, mPositionImageView, mNormalImageView, mDepthImageView });

    for (VkImageView imageView : mSwapchain.GetImageViews())
    {
        mDeferredCombineFrameBuffers.push_back(createFramebuffer(getDevice(), mDeferredCombineRenderPass, mSwapchain.GetExtent(), { imageView }));
    }

    vkDeviceWaitIdle(getDevice());
}

void Renderer::CreateSwapchain(GLFWwindow *window)
{
    int width, height;
    glfwGetFramebufferSize(window, &width, &height);

    mSwapchain.Create({ uint32_t(width), uint32_t(height) });
}

void Renderer::CreateDeferredRenderPass()
{
    VkAttachmentDescription colorAttachment1 = populateAttachmentDescription(VK_FORMAT_R8G8B8A8_SRGB, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL, VK_ATTACHMENT_LOAD_OP_CLEAR, VK_ATTACHMENT_STORE_OP_STORE, VK_ATTACHMENT_LOAD_OP_DONT_CARE, VK_ATTACHMENT_STORE_OP_DONT_CARE, VK_SAMPLE_COUNT_1_BIT);
    VkAttachmentReference colorAttachment1Ref = populateAttachmentReference(0, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL);

    VkAttachmentDescription colorAttachment2 = populateAttachmentDescription(VK_FORMAT_R32G32B32A32_SFLOAT, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL, VK_ATTACHMENT_LOAD_OP_CLEAR, VK_ATTACHMENT_STORE_OP_STORE, VK_ATTACHMENT_LOAD_OP_DONT_CARE, VK_ATTACHMENT_STORE_OP_DONT_CARE, VK_SAMPLE_COUNT_1_BIT);
    VkAttachmentReference colorAttachment2Ref = populateAttachmentReference(1, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL);

    VkAttachmentDescription colorAttachment3 = populateAttachmentDescription(VK_FORMAT_R32G32B32A32_SFLOAT, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL, VK_ATTACHMENT_LOAD_OP_CLEAR, VK_ATTACHMENT_STORE_OP_STORE, VK_ATTACHMENT_LOAD_OP_DONT_CARE, VK_ATTACHMENT_STORE_OP_DONT_CARE, VK_SAMPLE_COUNT_1_BIT);
    VkAttachmentReference colorAttachment3Ref = populateAttachmentReference(2, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL);

    VkAttachmentDescription depthAttachment = populateAttachmentDescription(VK_FORMAT_D32_SFLOAT, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL, VK_ATTACHMENT_LOAD_OP_CLEAR, VK_ATTACHMENT_STORE_OP_STORE, VK_ATTACHMENT_LOAD_OP_DONT_CARE, VK_ATTACHMENT_STORE_OP_DONT_CARE, VK_SAMPLE_COUNT_1_BIT);
    VkAttachmentReference depthAttachmentRef = populateAttachmentReference(3, VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL);

    std::vector<VkAttachmentReference> colorAttachmentRefs = { colorAttachment1Ref, colorAttachment2Ref, colorAttachment3Ref };

    VkSubpassDescription meshSubpass = populateSubpassDescription(colorAttachmentRefs, VK_PIPELINE_BIND_POINT_GRAPHICS, depthAttachmentRef);

    VkSubpassDependency meshSubpassDependency = populateSubpassDependency(VK_SUBPASS_EXTERNAL, 0, VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT | VK_PIPELINE_STAGE_LATE_FRAGMENT_TESTS_BIT, VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT | VK_PIPELINE_STAGE_EARLY_FRAGMENT_TESTS_BIT, VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT, VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT | VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT);

    VkAttachmentDescription attachments[] = { colorAttachment1, colorAttachment2, colorAttachment3, depthAttachment };
    VkSubpassDescription subpasses[] = { meshSubpass };
    VkSubpassDependency dependencies[] = { meshSubpassDependency };

    VkRenderPassCreateInfo createInfo = { VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO };
    createInfo.attachmentCount = sizeof(attachments) / sizeof(VkAttachmentDescription);
    createInfo.pAttachments = attachments;
    createInfo.subpassCount = sizeof(subpasses) / sizeof(VkSubpassDescription);
    createInfo.pSubpasses = subpasses;
    createInfo.dependencyCount = sizeof(dependencies) / sizeof(VkSubpassDependency);
    createInfo.pDependencies = dependencies;

    vkCreateRenderPass(getDevice(), &createInfo, nullptr, &mDeferredRenderPass);
}

void Renderer::CreateDeferredCombineRenderPass()
{
    VkAttachmentDescription colorAttachment = populateAttachmentDescription(VK_FORMAT_B8G8R8A8_SRGB, VK_IMAGE_LAYOUT_PRESENT_SRC_KHR, VK_ATTACHMENT_LOAD_OP_CLEAR, VK_ATTACHMENT_STORE_OP_STORE, VK_ATTACHMENT_LOAD_OP_DONT_CARE, VK_ATTACHMENT_STORE_OP_DONT_CARE, VK_SAMPLE_COUNT_1_BIT);
    VkAttachmentReference colorAttachmentRef = populateAttachmentReference(0, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL);

    std::vector<VkAttachmentReference> colorAttachmentRefs = { colorAttachmentRef };

    VkSubpassDescription subpass = populateSubpassDescription(colorAttachmentRefs, VK_PIPELINE_BIND_POINT_GRAPHICS);
    VkSubpassDependency subpassDependency = populateSubpassDependency(VK_SUBPASS_EXTERNAL, 0, VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT, VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT, VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT, VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT);

    VkAttachmentDescription attachments[] = { colorAttachment };
    VkSubpassDescription subpasses[] = { subpass };
    VkSubpassDependency dependencies[] = { subpassDependency };

    VkRenderPassCreateInfo createInfo = { VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO };
    createInfo.attachmentCount = sizeof(attachments) / sizeof(VkAttachmentDescription);
    createInfo.pAttachments = attachments;
    createInfo.subpassCount = sizeof(subpasses) / sizeof(VkSubpassDescription);
    createInfo.pSubpasses = subpasses;
    createInfo.dependencyCount = sizeof(dependencies) / sizeof(VkSubpassDependency);
    createInfo.pDependencies = dependencies;

    vkCreateRenderPass(getDevice(), &createInfo, nullptr, &mDeferredCombineRenderPass);
}

void Renderer::CreateRenderPasses()
{
    CreateDeferredRenderPass();
    CreateDeferredCombineRenderPass();
}

void Renderer::CreateDepthAttachments()
{
    mDepthImage = createImage2D(getDevice(), mSwapchain.GetExtent().width, mSwapchain.GetExtent().height, VK_FORMAT_D32_SFLOAT, VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT | VK_IMAGE_USAGE_SAMPLED_BIT);
    mDepthImageMemory = allocateMemoryForImage(getPhysicalDevice(), getDevice(), mDepthImage, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);
    mDepthImageView = createImageView(getDevice(), mDepthImage, VK_FORMAT_D32_SFLOAT, VK_IMAGE_ASPECT_DEPTH_BIT);
}

void Renderer::CmdDeferredRenderPass(uint32_t imageIndex)
{
    VkBuffer vertexBuffers[] = { mVertexBuffer.GetHandle(), mInstanceDataBuffer.GetHandle() };
    VkDeviceSize offsets[] = { 0, 0 };
    VkDescriptorSet descriptorSets[] = { mUniformBuffer.GetDescriptorSet(), mTexture.GetDescriptorSet() };

    VkClearValue depthClearValues;
    depthClearValues.depthStencil = { 1.f, 0 };

    VkClearValue gbufferClearValue = { 0, 0, 0, 0 };

    VkClearValue deferredClearValues[] = { gbufferClearValue, gbufferClearValue, gbufferClearValue, depthClearValues };

    VkRenderPassBeginInfo deferredRenderPassBeginInfo = { VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO };
    deferredRenderPassBeginInfo.renderPass = mDeferredRenderPass;
    deferredRenderPassBeginInfo.renderArea.extent = mSwapchain.GetExtent();
    deferredRenderPassBeginInfo.clearValueCount = sizeof(deferredClearValues) / sizeof(VkClearValue);
    deferredRenderPassBeginInfo.pClearValues = deferredClearValues;
    deferredRenderPassBeginInfo.framebuffer = mDeferredFramebuffer;

    vkCmdBeginRenderPass(mRenderCommandBuffer, &deferredRenderPassBeginInfo, VK_SUBPASS_CONTENTS_INLINE);

    vkCmdBindPipeline(mRenderCommandBuffer, VK_PIPELINE_BIND_POINT_GRAPHICS, mDeferredPipeline.GetHandle());
    vkCmdBindVertexBuffers(mRenderCommandBuffer, 0, 2, vertexBuffers, offsets);
    vkCmdBindIndexBuffer(mRenderCommandBuffer, mIndexBuffer.GetHandle(), 0, VK_INDEX_TYPE_UINT32);
    vkCmdBindDescriptorSets(mRenderCommandBuffer, VK_PIPELINE_BIND_POINT_GRAPHICS, mPipelineLayout, 0, 2, descriptorSets, 0, nullptr);
    vkCmdSetViewport(mRenderCommandBuffer, 0, 1, &mViewport);
    vkCmdSetScissor(mRenderCommandBuffer, 0, 1, &mScissor);
    vkCmdDrawIndexed(mRenderCommandBuffer, 36, mPositions.size(), 0, 0, 0);

    vkCmdEndRenderPass(mRenderCommandBuffer);
}

void Renderer::CmdDeferredCombineRenderPass(uint32_t imageIndex)
{
    VkDescriptorImageInfo albedoImageInfo = {};
    albedoImageInfo.imageLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
    albedoImageInfo.imageView = mAlbedoImageView;
    albedoImageInfo.sampler = mSampler;

    VkDescriptorImageInfo positionImageInfo = {};
    positionImageInfo.imageLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
    positionImageInfo.imageView = mPositionImageView;
    positionImageInfo.sampler = mSampler;

    VkDescriptorImageInfo normalImageInfo = {};
    normalImageInfo.imageLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
    normalImageInfo.imageView = mNormalImageView;
    normalImageInfo.sampler = mSampler;

    VkDescriptorImageInfo depthImageInfo = {};
    depthImageInfo.imageLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
    depthImageInfo.imageView = mDepthImageView;
    depthImageInfo.sampler = mSampler;

    VkDescriptorImageInfo imageInfos[] = { albedoImageInfo, positionImageInfo, normalImageInfo, depthImageInfo };

    VkWriteDescriptorSet albedoDescriptorWrite = {};
    albedoDescriptorWrite.sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
    albedoDescriptorWrite.descriptorCount = 1;
    albedoDescriptorWrite.descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
    albedoDescriptorWrite.dstArrayElement = 0;
    albedoDescriptorWrite.dstSet = mDeferredCombineSet;
    albedoDescriptorWrite.dstBinding = 0;
    albedoDescriptorWrite.pImageInfo = &albedoImageInfo;

    VkWriteDescriptorSet positionDescriptorWrite = {};
    positionDescriptorWrite.sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
    positionDescriptorWrite.descriptorCount = 1;
    positionDescriptorWrite.descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
    positionDescriptorWrite.dstArrayElement = 0;
    positionDescriptorWrite.dstSet = mDeferredCombineSet;
    positionDescriptorWrite.dstBinding = 1;
    positionDescriptorWrite.pImageInfo = &positionImageInfo;

    VkWriteDescriptorSet normalDescriptorWrite = {};
    normalDescriptorWrite.sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
    normalDescriptorWrite.descriptorCount = 1;
    normalDescriptorWrite.descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
    normalDescriptorWrite.dstArrayElement = 0;
    normalDescriptorWrite.dstSet = mDeferredCombineSet;
    normalDescriptorWrite.dstBinding = 2;
    normalDescriptorWrite.pImageInfo = &normalImageInfo;

    VkWriteDescriptorSet depthDescriptorWrite = {};
    depthDescriptorWrite.sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
    depthDescriptorWrite.descriptorCount = 1;
    depthDescriptorWrite.descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
    depthDescriptorWrite.dstArrayElement = 0;
    depthDescriptorWrite.dstSet = mDeferredCombineSet;
    depthDescriptorWrite.dstBinding = 3;
    depthDescriptorWrite.pImageInfo = &depthImageInfo;

    VkWriteDescriptorSet descriptorWrites[] = { albedoDescriptorWrite, positionDescriptorWrite, normalDescriptorWrite, depthDescriptorWrite };

    vkUpdateDescriptorSets(getDevice(), 4, descriptorWrites, 0, nullptr);

    VkClearValue colorClearValue;
    colorClearValue.color = { 1, 1, 1, 1 };

    VkClearValue clearValues[] = { colorClearValue };

    VkRenderPassBeginInfo renderPassBeginInfo = { VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO };
    renderPassBeginInfo.renderPass = mDeferredCombineRenderPass;
    renderPassBeginInfo.renderArea.extent = mSwapchain.GetExtent();
    renderPassBeginInfo.clearValueCount = sizeof(clearValues) / sizeof(VkClearValue);
    renderPassBeginInfo.pClearValues = clearValues;
    renderPassBeginInfo.framebuffer = mDeferredCombineFrameBuffers[imageIndex];

    vkCmdBeginRenderPass(mRenderCommandBuffer, &renderPassBeginInfo, VK_SUBPASS_CONTENTS_INLINE);
    vkCmdBindDescriptorSets(mRenderCommandBuffer, VK_PIPELINE_BIND_POINT_GRAPHICS, mDeferredCombinePipelineLayout, 0, 1, &mDeferredCombineSet, 0, nullptr);
    vkCmdBindPipeline(mRenderCommandBuffer, VK_PIPELINE_BIND_POINT_GRAPHICS, mDeferredCombinePipeline.GetHandle());
    vkCmdSetViewport(mRenderCommandBuffer, 0, 1, &mViewport);
    vkCmdSetScissor(mRenderCommandBuffer, 0, 1, &mScissor);
    vkCmdDraw(mRenderCommandBuffer, 6, 1, 0, 0);

    vkCmdEndRenderPass(mRenderCommandBuffer);
}

void Renderer::RecordRenderCommandBuffer(uint32_t imageIndex)
{
    vkResetCommandBuffer(mRenderCommandBuffer, 0);
    VkCommandBufferBeginInfo beginInfo = { VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO };
    vkBeginCommandBuffer(mRenderCommandBuffer, &beginInfo);
    CmdDeferredRenderPass(imageIndex);
    // CmdMainRenderPass(imageIndex);
    CmdDeferredCombineRenderPass(imageIndex);

    vkEndCommandBuffer(mRenderCommandBuffer);
}

enum class Face
{
    None,
    Front,
    Back,
    Left,
    Right,
    Top,
    Bottom
};

std::string faceString[] = { "None", "Front", "Back", "Left", "Right", "Top", "Bottom" };

void Renderer::Intersection()
{
    Ray ray;
    ray.origin = mCamera.GetPosition();
    ray.direction = glm::normalize(mCamera.GetFront());

    // clang-format off
    std::vector<glm::vec3> vertices = {
        { -0.5, -0.5, 0.5 },  
        { 0.5, -0.5, 0.5 },   
        { 0.5, 0.5, 0.5 },   
        { -0.5, 0.5, 0.5 },
        { 0.5, -0.5, -0.5 },  
        { -0.5, -0.5, -0.5 }, 
        { -0.5, 0.5, -0.5 }, 
        { 0.5, 0.5, -0.5 },
        { 0.5, -0.5, 0.5 },   
        { 0.5, -0.5, -0.5 },  
        { 0.5, 0.5, -0.5 },  
        { 0.5, 0.5, 0.5 },
        { -0.5, -0.5, -0.5 }, 
        { -0.5, -0.5, 0.5 },  
        { -0.5, 0.5, 0.5 },  
        { -0.5, 0.5, -0.5 },
        { -0.5, 0.5, 0.5 },   
        { 0.5, 0.5, 0.5 },    
        { 0.5, 0.5, -0.5 },  
        { -0.5, 0.5, -0.5 },
        { -0.5, -0.5, -0.5 }, 
        { 0.5, -0.5, -0.5 },  
        { 0.5, -0.5, 0.5 },  
        { -0.5, -0.5, 0.5 },
    };

    uint32_t indices[] = { 0, 1, 2, 2, 3, 0, 4, 5, 6, 6, 7, 4, 8, 9, 10, 10, 11, 8, 12, 13, 14, 14, 15, 12, 16, 17, 18, 18, 19, 16, 20, 21, 22, 22, 23, 20 };

    // clang-format on

    float tmin = 1e10;

    float top, bottom, right, left, front, back;

    Face face = Face::None;

    glm::vec3 blockPos;

    for (const glm::vec3 &position : mPositions)
    {
        float t[12];

        t[0] = ray.GetTriangleIntersection(vertices[indices[0]] + position, vertices[indices[1]] + position, vertices[indices[2]] + position);
        t[1] = ray.GetTriangleIntersection(vertices[indices[3]] + position, vertices[indices[4]] + position, vertices[indices[5]] + position);

        front = t[0] + t[1];

        if (front < tmin && front > 0.f)
        {
            tmin = front;
            face = Face::Front;
            blockPos = position;
        }

        t[2] = ray.GetTriangleIntersection(vertices[indices[6]] + position, vertices[indices[7]] + position, vertices[indices[8]] + position);
        t[3] = ray.GetTriangleIntersection(vertices[indices[9]] + position, vertices[indices[10]] + position, vertices[indices[11]] + position);

        back = t[2] + t[3];

        if (back < tmin && back > 0.f)
        {
            tmin = back;
            face = Face::Back;
            blockPos = position;
        }

        t[4] = ray.GetTriangleIntersection(vertices[indices[12]] + position, vertices[indices[13]] + position, vertices[indices[14]] + position);
        t[5] = ray.GetTriangleIntersection(vertices[indices[15]] + position, vertices[indices[16]] + position, vertices[indices[17]] + position);

        right = t[4] + t[5];
        if (right < tmin && right > 0.f)
        {
            tmin = right;
            face = Face::Right;
            blockPos = position;
        }

        t[6] = ray.GetTriangleIntersection(vertices[indices[18]] + position, vertices[indices[19]] + position, vertices[indices[20]] + position);
        t[7] = ray.GetTriangleIntersection(vertices[indices[21]] + position, vertices[indices[22]] + position, vertices[indices[23]] + position);

        left = t[6] + t[7];
        if (left < tmin && left > 0.f)
        {
            tmin = left;
            face = Face::Left;
            blockPos = position;
        }

        t[8] = ray.GetTriangleIntersection(vertices[indices[24]] + position, vertices[indices[25]] + position, vertices[indices[26]] + position);
        t[9] = ray.GetTriangleIntersection(vertices[indices[27]] + position, vertices[indices[28]] + position, vertices[indices[29]] + position);

        top = t[8] + t[9];
        if (top < tmin && top > 0.f)
        {
            tmin = top;
            face = Face::Top;
            blockPos = position;
        }

        t[10] = ray.GetTriangleIntersection(vertices[indices[30]] + position, vertices[indices[31]] + position, vertices[indices[32]] + position);
        t[11] = ray.GetTriangleIntersection(vertices[indices[33]] + position, vertices[indices[34]] + position, vertices[indices[35]] + position);

        bottom = t[10] + t[11];
        if (bottom < tmin && bottom > 0.f)
        {
            tmin = bottom;
            face = Face::Bottom;
            blockPos = position;
        }
    }
    static bool clicked = false;

    glm::vec3 p = ray.GetHitPosition(tmin);

    static float t = 0;
    static int fps = 0;
    fps++;

    static int displayFps = 0;

    std::print("face: {}, p: {:.2f} {:.2f} {:.2f}, count: {}, fps: {}\r", faceString[uint32_t(face)], p.x, p.y, p.z, mPositions.size(), displayFps);

    if (glfwGetMouseButton(mWindow, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS)
    {
        if (clicked == false)
        {
            switch (face)
            {
            case Face::Top:
                mPositions.push_back(blockPos + glm::vec3(0, 1, 0));
                break;
            case Face::Bottom:
                mPositions.push_back(blockPos + glm::vec3(0, -1, 0));
                break;
            case Face::Left:
                mPositions.push_back(blockPos + glm::vec3(-1, 0, 0));
                break;
            case Face::Right:
                mPositions.push_back(blockPos + glm::vec3(1, 0, 0));
                break;
            case Face::Front:
                mPositions.push_back(blockPos + glm::vec3(0, 0, 1));
                break;
            case Face::Back:
                mPositions.push_back(blockPos + glm::vec3(0, 0, -1));
                break;
            case Face::None:
                break;
            }
            mInstanceDataBuffer.SetData(sizeof(glm::vec3) * mPositions.size(), mPositions.data());
            clicked = true;
        }
    }
    else
    {
        clicked = false;
    }
}
