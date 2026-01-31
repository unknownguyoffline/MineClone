#pragma once
#include <vulkan/vulkan.h>
#include <stdint.h>
#include "GLFW/glfw3.h"


struct QueueIndices
{
    uint32_t graphic;
    uint32_t transfer;
    uint32_t compute;
    uint32_t present;

    QueueIndices() : graphic(UINT32_MAX), transfer(UINT32_MAX), compute(UINT32_MAX), present(UINT32_MAX) {}
};

struct Queues
{
    VkQueue graphic;
    VkQueue transfer;
    VkQueue compute;
    VkQueue present;

    Queues(): graphic(VK_NULL_HANDLE), transfer(VK_NULL_HANDLE), compute(VK_NULL_HANDLE), present(VK_NULL_HANDLE) {}
};


struct PhysicalDeviceSelectionRequirements
{
    enum class PhysicalDeviceType
    {
        DISCRETE, INTEGRATED, VIRTUAL, CPU
    };

    PhysicalDeviceType type;

    PhysicalDeviceSelectionRequirements(): type(PhysicalDeviceType::DISCRETE) {}


    VkPhysicalDeviceType GetVulkanPhysicalDeviceType() 
    {
        switch (type) 
        {
            case PhysicalDeviceType::DISCRETE:
                return VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU;
                break;
            case PhysicalDeviceType::INTEGRATED:
                return VK_PHYSICAL_DEVICE_TYPE_INTEGRATED_GPU;
                break;
            case PhysicalDeviceType::VIRTUAL:
                return VK_PHYSICAL_DEVICE_TYPE_VIRTUAL_GPU;
                break;
            case PhysicalDeviceType::CPU:
                return VK_PHYSICAL_DEVICE_TYPE_CPU;
                break;
        }

        return VK_PHYSICAL_DEVICE_TYPE_OTHER;
    }

};


class VulkanContext
{
    public:
        void Create(GLFWwindow* window);
        void Destroy();

        VkInstance GetInstance() { return mInstance; }
        VkPhysicalDevice GetPhysicalDevice() { return mPhysicalDevice; }
        VkDevice GetDevice() { return mDevice; }
        const QueueIndices& GetQueueIndices() { return mQueueIndices; }
        const Queues& GetQueues() { return mQueues; }
        VkSurfaceKHR GetSurface() { return mSurface; }
        VkCommandPool GetCommandPool() { return mCommandPool; }

        void SetAsCurrentContext();

        static VulkanContext* sCurrentContext;
    private:
        VkInstance mInstance;
        VkPhysicalDevice mPhysicalDevice;
        VkDevice mDevice;
        QueueIndices mQueueIndices;
        Queues mQueues;
        VkSurfaceKHR mSurface;
        VkCommandPool mCommandPool;
};

VkInstance getInstance();
VkPhysicalDevice getPhysicalDevice();
VkDevice getDevice();
const QueueIndices& getQueueIndices();
const Queues& getQueues();
VkSurfaceKHR getSurface();
VkCommandPool getCommandPool();