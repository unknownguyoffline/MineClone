#pragma once
#include <vector>
#include <vulkan/vulkan.h>

class Swapchain
{
    public:
        Swapchain();
        void Create(VkExtent2D extent);
        void Destroy();
        uint32_t GetImageIndex(VkSemaphore semaphore);

        VkSwapchainKHR GetHandle() const { return mHandle; }
        const std::vector<VkImage>& GetImages() const { return mImages; }
        const std::vector<VkImageView>& GetImageViews() const { return mImageViews; }
        uint32_t GetImageCount() const { return mImageCount; }
        VkFormat GetFormat() const { return mFormat; }
        VkColorSpaceKHR GetColorSpace() const { return mColorSpace; }
        VkExtent2D GetExtent() const { return mExtent; }

        
    private:
        VkSwapchainKHR mHandle;
        std::vector<VkImage> mImages;
        std::vector<VkImageView> mImageViews;
        uint32_t mImageCount = 0;
        VkFormat mFormat;
        VkColorSpaceKHR mColorSpace;
        VkExtent2D mExtent;
};