#pragma once
#include <vulkan/vulkan.h>

class Texture
{
  public:
    void Create(uint32_t binding, uint32_t width, uint32_t height, VkFormat format);
    void SetData(void *data);

    void StageData(void *data);
    void PushData();

    VkImage GetImage() { return mImage; }
    VkDeviceMemory GetImageMemory() { return mImageMemory; }
    VkImageView GetImageView() { return mImageView; }

    uint32_t GetWidth() { return mWidth; }

    uint32_t GetHeight() { return mHeight; }

    VkBuffer GetStagingBuffer() { return mStagingBuffer; }
    VkDeviceMemory GetStagingBufferMemory() { return mStagingBufferMemory; }

    VkSampler GetSampler() { return mSampler; }
    VkFormat GetFormat() { return mFormat; }

    static VkDescriptorPool GetDescriptorPool() { return sDescriptorPool; }
    VkDescriptorSetLayout GetSetLayout() { return mSetLayout; }
    VkDescriptorSet GetDescriptorSet() { return mSet; }

    uint32_t GetBinding() { return mBinding; }

  private:
    VkImage mImage;
    VkDeviceMemory mImageMemory;
    VkImageView mImageView;

    uint32_t mWidth, mHeight;

    VkBuffer mStagingBuffer;
    VkDeviceMemory mStagingBufferMemory;

    VkSampler mSampler;
    VkFormat mFormat;

    VkDescriptorSetLayout mSetLayout;
    VkDescriptorSet mSet;

    uint32_t mBinding;

    static VkDescriptorPool sDescriptorPool;
};