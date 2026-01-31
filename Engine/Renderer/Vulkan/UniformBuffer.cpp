#include "UniformBuffer.hpp"
#include "Renderer/Vulkan/Functions.hpp"
#include <cstring>

UniformBuffer::UniformBuffer()
    : mHandle(VK_NULL_HANDLE),
      mSet(VK_NULL_HANDLE),
      mSetLayout(VK_NULL_HANDLE),
      mMap(nullptr),
      mBinding(UINT32_MAX)
{
}

UniformBuffer::~UniformBuffer()
{
    sUniformBufferCount--;
}

void UniformBuffer::Create(VkDeviceSize capacity, VkShaderStageFlags shaderStage, uint32_t binding) 
{
    if(sDescriptorPool == VK_NULL_HANDLE)
    {
        VkDescriptorPoolSize poolSize = {};
        poolSize.descriptorCount = 50;
        poolSize.type = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
        sDescriptorPool = createDescriptorPool(getDevice(), {poolSize}, 50);
    }
    
    mCapacity = capacity;
    mBinding = binding;
    mHandle = createBuffer(getDevice(), VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT, mCapacity);
    mMemory = allocateMemoryForBuffer(getPhysicalDevice(), getDevice(), mHandle, VK_MEMORY_PROPERTY_HOST_COHERENT_BIT | VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT);

    vkMapMemory(getDevice(), mMemory, 0, mCapacity, 0, &mMap);
    
    VkDescriptorSetLayoutBinding setLayoutBinding = {};
    setLayoutBinding.binding = mBinding;
    setLayoutBinding.descriptorCount = 1;
    setLayoutBinding.descriptorType = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
    setLayoutBinding.stageFlags = shaderStage;
    mSetLayout = createDescriptorSetLayout(getDevice(), {setLayoutBinding});

    mSet = allocateDescriptorSet(getDevice(), sDescriptorPool, mSetLayout);

    sUniformBufferCount++;
}

void UniformBuffer::SetData(VkDeviceSize size, void* data) 
{
    memcpy(mMap, data, size);

    VkDescriptorBufferInfo bufferInfo = {};
    bufferInfo.buffer = mHandle;
    bufferInfo.offset = 0;
    bufferInfo.range = mCapacity;

    VkWriteDescriptorSet descriptorWrite = {VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET};
    descriptorWrite.descriptorCount = 1;
    descriptorWrite.descriptorType = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
    descriptorWrite.dstArrayElement = 0;
    descriptorWrite.dstBinding = mBinding;
    descriptorWrite.dstSet = mSet;
    descriptorWrite.pBufferInfo = &bufferInfo;

    vkUpdateDescriptorSets(getDevice(), 1, &descriptorWrite, 0, nullptr);
}

VkBuffer UniformBuffer::GetHandle() { return mHandle; }
VkDeviceMemory UniformBuffer::GetMemory() { return mMemory; }
VkDescriptorSet UniformBuffer::GetDescriptorSet() { return mSet; }
VkDescriptorSetLayout UniformBuffer::GetSetLayout() { return mSetLayout; }
VkDeviceSize UniformBuffer::GetCapacity() { return mCapacity; }
uint32_t UniformBuffer::GetBinding() { return mBinding; }
void* UniformBuffer::GetMap() { return mMap; }

VkDescriptorPool UniformBuffer::GetDescriptorPool() { return sDescriptorPool; };
uint32_t UniformBuffer::GetUniformBufferCount() { return sUniformBufferCount; };

VkDescriptorPool UniformBuffer::sDescriptorPool = VK_NULL_HANDLE;
uint32_t UniformBuffer::sUniformBufferCount = 0;
