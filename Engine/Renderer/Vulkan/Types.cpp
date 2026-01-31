#include "Types.hpp"
#include "Renderer/Vulkan/Functions.hpp"


void VulkanContext::Create(GLFWwindow* window) 
{
    mInstance = createInstance(window);
    PhysicalDeviceSelectionRequirements physicalDeviceRequirements;
    physicalDeviceRequirements.type = PhysicalDeviceSelectionRequirements::PhysicalDeviceType::DISCRETE;
    mPhysicalDevice = getPhysicalDevice(mInstance, physicalDeviceRequirements.GetVulkanPhysicalDeviceType());
    mSurface = createWindowSurface(mInstance, window);
    mQueueIndices = getQueueIndices(mPhysicalDevice, mSurface);
    mDevice = createLogicalDevice(mPhysicalDevice, mQueueIndices);
    mQueues = createQueues(mDevice, mQueueIndices);
    mCommandPool = createCommandPool(mDevice);    
}

void VulkanContext::Destroy() 
{
    vkDestroySurfaceKHR(mInstance, mSurface, nullptr);
    vkDestroyCommandPool(mDevice, mCommandPool, nullptr);
    vkDestroyDevice(mDevice, nullptr);
    vkDestroyInstance(mInstance, nullptr);    
}

void VulkanContext::SetAsCurrentContext() { sCurrentContext = this; }

VulkanContext* VulkanContext::sCurrentContext = nullptr;

VkInstance getInstance() { return VulkanContext::sCurrentContext->GetInstance(); }
VkPhysicalDevice getPhysicalDevice() { return VulkanContext::sCurrentContext->GetPhysicalDevice(); }
VkDevice getDevice() { return VulkanContext::sCurrentContext->GetDevice(); }
const QueueIndices& getQueueIndices() { return VulkanContext::sCurrentContext->GetQueueIndices(); }
const Queues& getQueues() { return VulkanContext::sCurrentContext->GetQueues(); }
VkSurfaceKHR getSurface() { return VulkanContext::sCurrentContext->GetSurface(); }
VkCommandPool getCommandPool() { return VulkanContext::sCurrentContext->GetCommandPool(); }