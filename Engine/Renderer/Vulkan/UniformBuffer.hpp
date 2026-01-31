#pragma once
#include <vulkan/vulkan.h>

class UniformBuffer
{
    public:
        UniformBuffer();
        ~UniformBuffer();
        void Create(VkDeviceSize capacity, VkShaderStageFlags shaderStage, uint32_t binding);
        void SetData(VkDeviceSize size, void* data);
        
        void* GetMap();
        VkBuffer GetHandle();
        uint32_t GetBinding();
        VkDescriptorSet GetDescriptorSet();
        VkDeviceMemory GetMemory();
        VkDeviceSize GetCapacity();
        VkDescriptorSetLayout GetSetLayout();
        static uint32_t GetUniformBufferCount();
        static VkDescriptorPool GetDescriptorPool();
        


    private:
        VkBuffer mHandle;
        VkDeviceMemory mMemory;

        VkDescriptorSet mSet;
        VkDescriptorSetLayout mSetLayout;
        VkDeviceSize mCapacity;

        uint32_t mBinding;

        void* mMap;

        static VkDescriptorPool sDescriptorPool;
        static uint32_t sUniformBufferCount;
};