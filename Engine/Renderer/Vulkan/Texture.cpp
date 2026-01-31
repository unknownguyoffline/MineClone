#include "Texture.hpp"
#include "Renderer/Vulkan/Functions.hpp"
#include "Renderer/Vulkan/Types.hpp"
#include <cstring>

void Texture::Create(uint32_t binding, uint32_t width, uint32_t height, VkFormat format)
{
    mFormat = format;
    mWidth = width;
    mHeight = height;
    mBinding = binding;

    mStagingBuffer = createBuffer(getDevice(), VK_BUFFER_USAGE_TRANSFER_SRC_BIT, 4 * width * height);
    mStagingBufferMemory = allocateMemoryForBuffer(getPhysicalDevice(), getDevice(), mStagingBuffer, VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT);

    mImage = createImage2D(getDevice(), width, height, mFormat, VK_IMAGE_USAGE_TRANSFER_DST_BIT | VK_IMAGE_USAGE_SAMPLED_BIT);
    mImageMemory = allocateMemoryForImage(getPhysicalDevice(), getDevice(), mImage, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);
    mImageView = createImageView(getDevice(), mImage, mFormat, VK_IMAGE_ASPECT_COLOR_BIT);

    mSampler = createSampler(getDevice(), VK_FILTER_NEAREST, VK_FILTER_NEAREST, VK_SAMPLER_ADDRESS_MODE_REPEAT, 0);

    VkDescriptorPoolSize descriptorPoolSize = {};
    descriptorPoolSize.descriptorCount = 50;
    descriptorPoolSize.type = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
    if (sDescriptorPool == VK_NULL_HANDLE)
        sDescriptorPool = createDescriptorPool(getDevice(), { descriptorPoolSize }, 50);

    VkDescriptorSetLayoutBinding samplerBinding = {};
    samplerBinding.binding = mBinding;
    samplerBinding.descriptorCount = 1;
    samplerBinding.descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
    samplerBinding.stageFlags = VK_SHADER_STAGE_FRAGMENT_BIT;

    mSetLayout = createDescriptorSetLayout(getDevice(), { samplerBinding });
    mSet = allocateDescriptorSet(getDevice(), sDescriptorPool, mSetLayout);
}
void Texture::SetData(void *data)
{
    StageData(data);
    PushData();
}

void Texture::StageData(void *data)
{
    void *map;
    vkMapMemory(getDevice(), mStagingBufferMemory, 0, 4 * mWidth * mHeight, 0, &map);
    memcpy(map, data, 4 * mWidth * mHeight);
    vkUnmapMemory(getDevice(), mStagingBufferMemory);
}

void Texture::PushData()
{
    transitionImageLayout(getDevice(), getCommandPool(), getQueues().transfer, mImage, VK_IMAGE_LAYOUT_UNDEFINED, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);
    copyBufferToImage(getDevice(), getCommandPool(), getQueues().transfer, mWidth, mHeight, mStagingBuffer, mImage);
    transitionImageLayout(getDevice(), getCommandPool(), getQueues().transfer, mImage, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);

    VkDescriptorImageInfo imageInfo = {};
    imageInfo.imageLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
    imageInfo.imageView = mImageView;
    imageInfo.sampler = mSampler;

    VkWriteDescriptorSet write = { VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET };
    write.descriptorCount = 1;
    write.descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
    write.dstArrayElement = 0;
    write.dstBinding = mBinding;
    write.dstSet = mSet;
    write.pImageInfo = &imageInfo;
    vkUpdateDescriptorSets(getDevice(), 1, &write, 0, nullptr);
}

VkDescriptorPool Texture::sDescriptorPool = VK_NULL_HANDLE;