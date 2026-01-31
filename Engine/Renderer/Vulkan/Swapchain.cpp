#include "Swapchain.hpp"
#include "Renderer/Vulkan/Functions.hpp"

Swapchain::Swapchain() : mHandle(VK_NULL_HANDLE), mImages(0), mImageViews(0), mImageCount(0), mFormat(VK_FORMAT_B8G8R8A8_SRGB), mColorSpace(VK_COLOR_SPACE_SRGB_NONLINEAR_KHR), mExtent(0, 0) {}

void Swapchain::Create(VkExtent2D extent)
{

    mHandle = VK_NULL_HANDLE;

    VkSurfaceCapabilitiesKHR capabilities;
    vkGetPhysicalDeviceSurfaceCapabilitiesKHR(getPhysicalDevice(), getSurface(), &capabilities);
    mExtent = capabilities.currentExtent;

    mExtent = extent;

    uint32_t formatCount;
    vkGetPhysicalDeviceSurfaceFormatsKHR(getPhysicalDevice(), getSurface(), &formatCount, nullptr);
    std::vector<VkSurfaceFormatKHR> formats(formatCount);
    vkGetPhysicalDeviceSurfaceFormatsKHR(getPhysicalDevice(), getSurface(), &formatCount, formats.data());

    for (VkSurfaceFormatKHR format : formats)
    {
        if (format.format == VK_FORMAT_B8G8R8A8_SRGB && format.colorSpace == VK_COLOR_SPACE_SRGB_NONLINEAR_KHR)
        {
            mFormat = VK_FORMAT_B8G8R8A8_SRGB;
            mColorSpace = VK_COLOR_SPACE_SRGB_NONLINEAR_KHR;
        }
    }

    mImageCount = capabilities.minImageCount + 1 <= capabilities.maxImageCount ? capabilities.minImageCount + 1 : capabilities.minImageCount;

    VkSwapchainCreateInfoKHR createInfo = { VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR };
    createInfo.clipped = VK_TRUE;
    createInfo.compositeAlpha = VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR;
    createInfo.imageArrayLayers = 1;
    createInfo.imageColorSpace = mColorSpace;
    createInfo.imageFormat = mFormat;
    createInfo.imageExtent = mExtent;
    createInfo.imageSharingMode = VK_SHARING_MODE_EXCLUSIVE;
    createInfo.imageUsage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT;
    createInfo.minImageCount = mImageCount;
    createInfo.presentMode = VK_PRESENT_MODE_FIFO_KHR;
    createInfo.preTransform = capabilities.currentTransform;
    createInfo.surface = getSurface();

    vkCreateSwapchainKHR(getDevice(), &createInfo, nullptr, &mHandle);

    vkGetSwapchainImagesKHR(getDevice(), mHandle, &mImageCount, nullptr);
    mImages.resize(mImageCount);
    vkGetSwapchainImagesKHR(getDevice(), mHandle, &mImageCount, mImages.data());

    for (VkImage image : mImages)
    {
        mImageViews.push_back(createImageView(getDevice(), image, mFormat, VK_IMAGE_ASPECT_COLOR_BIT));
    }
}

void Swapchain::Destroy()
{
    for (VkImageView view : mImageViews)
    {
        vkDestroyImageView(getDevice(), view, nullptr);
    }

    mImageViews.clear();
    mImageCount = 0;
    mImages.clear();
    vkDestroySwapchainKHR(getDevice(), mHandle, nullptr);
}

uint32_t Swapchain::GetImageIndex(VkSemaphore semaphore)
{
    uint32_t index;
    vkAcquireNextImageKHR(getDevice(), mHandle, UINT64_MAX, semaphore, VK_NULL_HANDLE, &index);
    return index;
}
