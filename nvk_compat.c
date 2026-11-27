#include <stdio.h>
#define VK_USE_PLATFORM_VI_NN 1
#include <vulkan/vulkan.h>
#include <malloc.h>
#include <errno.h>
#include <stddef.h>

extern VKAPI_ATTR PFN_vkVoidFunction VKAPI_CALL vk_icdGetInstanceProcAddr(VkInstance instance, const char* pName);
static VkInstance g_nvk_compat_instance = VK_NULL_HANDLE;

int posix_memalign(void **memptr, size_t alignment, size_t size) {
    if (!memptr || alignment < sizeof(void*) || (alignment & (alignment - 1)) != 0) return EINVAL;
    void *p = memalign(alignment, size);
    if (!p) return ENOMEM;
    *memptr = p;
    return 0;
}

VKAPI_ATTR PFN_vkVoidFunction VKAPI_CALL vkGetInstanceProcAddr(VkInstance instance, const char* pName) {
    if (instance != VK_NULL_HANDLE) g_nvk_compat_instance = instance;
    return vk_icdGetInstanceProcAddr(instance, pName);
}

VKAPI_ATTR PFN_vkVoidFunction VKAPI_CALL vkGetDeviceProcAddr(VkDevice device, const char* pName) {
    PFN_vkGetDeviceProcAddr fn = (PFN_vkGetDeviceProcAddr)vk_icdGetInstanceProcAddr(g_nvk_compat_instance, "vkGetDeviceProcAddr");
    if (fn) return fn(device, pName);
    return vk_icdGetInstanceProcAddr(g_nvk_compat_instance, pName);
}

VKAPI_ATTR VkResult VKAPI_CALL vkAcquireNextImageKHR(VkDevice device, VkSwapchainKHR swapchain, uint64_t timeout, VkSemaphore semaphore, VkFence fence, uint32_t* pImageIndex) {
    static PFN_vkAcquireNextImageKHR pfn = NULL;
    if (!pfn) pfn = (PFN_vkAcquireNextImageKHR)vk_icdGetInstanceProcAddr(g_nvk_compat_instance, "vkAcquireNextImageKHR");
    if (!pfn) { fprintf(stderr, "[NVK_COMPAT] MISSING SYMBOL: vkAcquireNextImageKHR\n"); fflush(stderr); __builtin_trap(); }
    return pfn(device, swapchain, timeout, semaphore, fence, pImageIndex);
}

VKAPI_ATTR VkResult VKAPI_CALL vkAllocateCommandBuffers(VkDevice device, const VkCommandBufferAllocateInfo* pAllocateInfo, VkCommandBuffer* pCommandBuffers) {
    static PFN_vkAllocateCommandBuffers pfn = NULL;
    if (!pfn) pfn = (PFN_vkAllocateCommandBuffers)vk_icdGetInstanceProcAddr(g_nvk_compat_instance, "vkAllocateCommandBuffers");
    if (!pfn) { fprintf(stderr, "[NVK_COMPAT] MISSING SYMBOL: vkAllocateCommandBuffers\n"); fflush(stderr); __builtin_trap(); }
    return pfn(device, pAllocateInfo, pCommandBuffers);
}

VKAPI_ATTR VkResult VKAPI_CALL vkAllocateDescriptorSets(VkDevice device, const VkDescriptorSetAllocateInfo* pAllocateInfo, VkDescriptorSet* pDescriptorSets) {
    static PFN_vkAllocateDescriptorSets pfn = NULL;
    if (!pfn) pfn = (PFN_vkAllocateDescriptorSets)vk_icdGetInstanceProcAddr(g_nvk_compat_instance, "vkAllocateDescriptorSets");
    if (!pfn) { fprintf(stderr, "[NVK_COMPAT] MISSING SYMBOL: vkAllocateDescriptorSets\n"); fflush(stderr); __builtin_trap(); }
    return pfn(device, pAllocateInfo, pDescriptorSets);
}

VKAPI_ATTR VkResult VKAPI_CALL vkAllocateMemory(VkDevice device, const VkMemoryAllocateInfo* pAllocateInfo, const VkAllocationCallbacks* pAllocator, VkDeviceMemory* pMemory) {
    static PFN_vkAllocateMemory pfn = NULL;
    if (!pfn) pfn = (PFN_vkAllocateMemory)vk_icdGetInstanceProcAddr(g_nvk_compat_instance, "vkAllocateMemory");
    if (!pfn) { fprintf(stderr, "[NVK_COMPAT] MISSING SYMBOL: vkAllocateMemory\n"); fflush(stderr); __builtin_trap(); }
    return pfn(device, pAllocateInfo, pAllocator, pMemory);
}

VKAPI_ATTR VkResult VKAPI_CALL vkBeginCommandBuffer(VkCommandBuffer commandBuffer, const VkCommandBufferBeginInfo* pBeginInfo) {
    static PFN_vkBeginCommandBuffer pfn = NULL;
    if (!pfn) pfn = (PFN_vkBeginCommandBuffer)vk_icdGetInstanceProcAddr(g_nvk_compat_instance, "vkBeginCommandBuffer");
    if (!pfn) { fprintf(stderr, "[NVK_COMPAT] MISSING SYMBOL: vkBeginCommandBuffer\n"); fflush(stderr); __builtin_trap(); }
    return pfn(commandBuffer, pBeginInfo);
}

VKAPI_ATTR VkResult VKAPI_CALL vkBindBufferMemory(VkDevice device, VkBuffer buffer, VkDeviceMemory memory, VkDeviceSize memoryOffset) {
    static PFN_vkBindBufferMemory pfn = NULL;
    if (!pfn) pfn = (PFN_vkBindBufferMemory)vk_icdGetInstanceProcAddr(g_nvk_compat_instance, "vkBindBufferMemory");
    if (!pfn) { fprintf(stderr, "[NVK_COMPAT] MISSING SYMBOL: vkBindBufferMemory\n"); fflush(stderr); __builtin_trap(); }
    return pfn(device, buffer, memory, memoryOffset);
}

VKAPI_ATTR VkResult VKAPI_CALL vkBindImageMemory(VkDevice device, VkImage image, VkDeviceMemory memory, VkDeviceSize memoryOffset) {
    static PFN_vkBindImageMemory pfn = NULL;
    if (!pfn) pfn = (PFN_vkBindImageMemory)vk_icdGetInstanceProcAddr(g_nvk_compat_instance, "vkBindImageMemory");
    if (!pfn) { fprintf(stderr, "[NVK_COMPAT] MISSING SYMBOL: vkBindImageMemory\n"); fflush(stderr); __builtin_trap(); }
    return pfn(device, image, memory, memoryOffset);
}

VKAPI_ATTR void VKAPI_CALL vkCmdBeginRenderPass(VkCommandBuffer commandBuffer, const VkRenderPassBeginInfo* pRenderPassBegin, VkSubpassContents contents) {
    static PFN_vkCmdBeginRenderPass pfn = NULL;
    if (!pfn) pfn = (PFN_vkCmdBeginRenderPass)vk_icdGetInstanceProcAddr(g_nvk_compat_instance, "vkCmdBeginRenderPass");
    if (!pfn) { fprintf(stderr, "[NVK_COMPAT] MISSING SYMBOL: vkCmdBeginRenderPass\n"); fflush(stderr); __builtin_trap(); }
    pfn(commandBuffer, pRenderPassBegin, contents);
}

VKAPI_ATTR void VKAPI_CALL vkCmdBindDescriptorSets(VkCommandBuffer commandBuffer, VkPipelineBindPoint pipelineBindPoint, VkPipelineLayout layout, uint32_t firstSet, uint32_t descriptorSetCount, const VkDescriptorSet* pDescriptorSets, uint32_t dynamicOffsetCount, const uint32_t* pDynamicOffsets) {
    static PFN_vkCmdBindDescriptorSets pfn = NULL;
    if (!pfn) pfn = (PFN_vkCmdBindDescriptorSets)vk_icdGetInstanceProcAddr(g_nvk_compat_instance, "vkCmdBindDescriptorSets");
    if (!pfn) { fprintf(stderr, "[NVK_COMPAT] MISSING SYMBOL: vkCmdBindDescriptorSets\n"); fflush(stderr); __builtin_trap(); }
    pfn(commandBuffer, pipelineBindPoint, layout, firstSet, descriptorSetCount, pDescriptorSets, dynamicOffsetCount, pDynamicOffsets);
}

VKAPI_ATTR void VKAPI_CALL vkCmdBindIndexBuffer(VkCommandBuffer commandBuffer, VkBuffer buffer, VkDeviceSize offset, VkIndexType indexType) {
    static PFN_vkCmdBindIndexBuffer pfn = NULL;
    if (!pfn) pfn = (PFN_vkCmdBindIndexBuffer)vk_icdGetInstanceProcAddr(g_nvk_compat_instance, "vkCmdBindIndexBuffer");
    if (!pfn) { fprintf(stderr, "[NVK_COMPAT] MISSING SYMBOL: vkCmdBindIndexBuffer\n"); fflush(stderr); __builtin_trap(); }
    pfn(commandBuffer, buffer, offset, indexType);
}

VKAPI_ATTR void VKAPI_CALL vkCmdBindPipeline(VkCommandBuffer commandBuffer, VkPipelineBindPoint pipelineBindPoint, VkPipeline pipeline) {
    static PFN_vkCmdBindPipeline pfn = NULL;
    if (!pfn) pfn = (PFN_vkCmdBindPipeline)vk_icdGetInstanceProcAddr(g_nvk_compat_instance, "vkCmdBindPipeline");
    if (!pfn) { fprintf(stderr, "[NVK_COMPAT] MISSING SYMBOL: vkCmdBindPipeline\n"); fflush(stderr); __builtin_trap(); }
    pfn(commandBuffer, pipelineBindPoint, pipeline);
}

VKAPI_ATTR void VKAPI_CALL vkCmdBindVertexBuffers(VkCommandBuffer commandBuffer, uint32_t firstBinding, uint32_t bindingCount, const VkBuffer* pBuffers, const VkDeviceSize* pOffsets) {
    static PFN_vkCmdBindVertexBuffers pfn = NULL;
    if (!pfn) pfn = (PFN_vkCmdBindVertexBuffers)vk_icdGetInstanceProcAddr(g_nvk_compat_instance, "vkCmdBindVertexBuffers");
    if (!pfn) { fprintf(stderr, "[NVK_COMPAT] MISSING SYMBOL: vkCmdBindVertexBuffers\n"); fflush(stderr); __builtin_trap(); }
    pfn(commandBuffer, firstBinding, bindingCount, pBuffers, pOffsets);
}

VKAPI_ATTR void VKAPI_CALL vkCmdCopyBufferToImage(VkCommandBuffer commandBuffer, VkBuffer srcBuffer, VkImage dstImage, VkImageLayout dstImageLayout, uint32_t regionCount, const VkBufferImageCopy* pRegions) {
    static PFN_vkCmdCopyBufferToImage pfn = NULL;
    if (!pfn) pfn = (PFN_vkCmdCopyBufferToImage)vk_icdGetInstanceProcAddr(g_nvk_compat_instance, "vkCmdCopyBufferToImage");
    if (!pfn) { fprintf(stderr, "[NVK_COMPAT] MISSING SYMBOL: vkCmdCopyBufferToImage\n"); fflush(stderr); __builtin_trap(); }
    pfn(commandBuffer, srcBuffer, dstImage, dstImageLayout, regionCount, pRegions);
}

VKAPI_ATTR void VKAPI_CALL vkCmdCopyImageToBuffer(VkCommandBuffer commandBuffer, VkImage srcImage, VkImageLayout srcImageLayout, VkBuffer dstBuffer, uint32_t regionCount, const VkBufferImageCopy* pRegions) {
    static PFN_vkCmdCopyImageToBuffer pfn = NULL;
    if (!pfn) pfn = (PFN_vkCmdCopyImageToBuffer)vk_icdGetInstanceProcAddr(g_nvk_compat_instance, "vkCmdCopyImageToBuffer");
    if (!pfn) { fprintf(stderr, "[NVK_COMPAT] MISSING SYMBOL: vkCmdCopyImageToBuffer\n"); fflush(stderr); __builtin_trap(); }
    pfn(commandBuffer, srcImage, srcImageLayout, dstBuffer, regionCount, pRegions);
}

VKAPI_ATTR void VKAPI_CALL vkCmdDrawIndexed(VkCommandBuffer commandBuffer, uint32_t indexCount, uint32_t instanceCount, uint32_t firstIndex, int32_t vertexOffset, uint32_t firstInstance) {
    static PFN_vkCmdDrawIndexed pfn = NULL;
    if (!pfn) pfn = (PFN_vkCmdDrawIndexed)vk_icdGetInstanceProcAddr(g_nvk_compat_instance, "vkCmdDrawIndexed");
    if (!pfn) { fprintf(stderr, "[NVK_COMPAT] MISSING SYMBOL: vkCmdDrawIndexed\n"); fflush(stderr); __builtin_trap(); }
    pfn(commandBuffer, indexCount, instanceCount, firstIndex, vertexOffset, firstInstance);
}

VKAPI_ATTR void VKAPI_CALL vkCmdEndRenderPass(VkCommandBuffer commandBuffer) {
    static PFN_vkCmdEndRenderPass pfn = NULL;
    if (!pfn) pfn = (PFN_vkCmdEndRenderPass)vk_icdGetInstanceProcAddr(g_nvk_compat_instance, "vkCmdEndRenderPass");
    if (!pfn) { fprintf(stderr, "[NVK_COMPAT] MISSING SYMBOL: vkCmdEndRenderPass\n"); fflush(stderr); __builtin_trap(); }
    pfn(commandBuffer);
}

VKAPI_ATTR void VKAPI_CALL vkCmdPipelineBarrier(VkCommandBuffer commandBuffer, VkPipelineStageFlags srcStageMask, VkPipelineStageFlags dstStageMask, VkDependencyFlags dependencyFlags, uint32_t memoryBarrierCount, const VkMemoryBarrier* pMemoryBarriers, uint32_t bufferMemoryBarrierCount, const VkBufferMemoryBarrier* pBufferMemoryBarriers, uint32_t imageMemoryBarrierCount, const VkImageMemoryBarrier* pImageMemoryBarriers) {
    static PFN_vkCmdPipelineBarrier pfn = NULL;
    if (!pfn) pfn = (PFN_vkCmdPipelineBarrier)vk_icdGetInstanceProcAddr(g_nvk_compat_instance, "vkCmdPipelineBarrier");
    if (!pfn) { fprintf(stderr, "[NVK_COMPAT] MISSING SYMBOL: vkCmdPipelineBarrier\n"); fflush(stderr); __builtin_trap(); }
    pfn(commandBuffer, srcStageMask, dstStageMask, dependencyFlags, memoryBarrierCount, pMemoryBarriers, bufferMemoryBarrierCount, pBufferMemoryBarriers, imageMemoryBarrierCount, pImageMemoryBarriers);
}

VKAPI_ATTR void VKAPI_CALL vkCmdPushConstants(VkCommandBuffer commandBuffer, VkPipelineLayout layout, VkShaderStageFlags stageFlags, uint32_t offset, uint32_t size, const void* pValues) {
    static PFN_vkCmdPushConstants pfn = NULL;
    if (!pfn) pfn = (PFN_vkCmdPushConstants)vk_icdGetInstanceProcAddr(g_nvk_compat_instance, "vkCmdPushConstants");
    if (!pfn) { fprintf(stderr, "[NVK_COMPAT] MISSING SYMBOL: vkCmdPushConstants\n"); fflush(stderr); __builtin_trap(); }
    pfn(commandBuffer, layout, stageFlags, offset, size, pValues);
}

VKAPI_ATTR void VKAPI_CALL vkCmdSetScissor(VkCommandBuffer commandBuffer, uint32_t firstScissor, uint32_t scissorCount, const VkRect2D* pScissors) {
    static PFN_vkCmdSetScissor pfn = NULL;
    if (!pfn) pfn = (PFN_vkCmdSetScissor)vk_icdGetInstanceProcAddr(g_nvk_compat_instance, "vkCmdSetScissor");
    if (!pfn) { fprintf(stderr, "[NVK_COMPAT] MISSING SYMBOL: vkCmdSetScissor\n"); fflush(stderr); __builtin_trap(); }
    pfn(commandBuffer, firstScissor, scissorCount, pScissors);
}

VKAPI_ATTR void VKAPI_CALL vkCmdSetViewport(VkCommandBuffer commandBuffer, uint32_t firstViewport, uint32_t viewportCount, const VkViewport* pViewports) {
    static PFN_vkCmdSetViewport pfn = NULL;
    if (!pfn) pfn = (PFN_vkCmdSetViewport)vk_icdGetInstanceProcAddr(g_nvk_compat_instance, "vkCmdSetViewport");
    if (!pfn) { fprintf(stderr, "[NVK_COMPAT] MISSING SYMBOL: vkCmdSetViewport\n"); fflush(stderr); __builtin_trap(); }
    pfn(commandBuffer, firstViewport, viewportCount, pViewports);
}

VKAPI_ATTR VkResult VKAPI_CALL vkCreateBuffer(VkDevice device, const VkBufferCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkBuffer* pBuffer) {
    static PFN_vkCreateBuffer pfn = NULL;
    if (!pfn) pfn = (PFN_vkCreateBuffer)vk_icdGetInstanceProcAddr(g_nvk_compat_instance, "vkCreateBuffer");
    if (!pfn) { fprintf(stderr, "[NVK_COMPAT] MISSING SYMBOL: vkCreateBuffer\n"); fflush(stderr); __builtin_trap(); }
    return pfn(device, pCreateInfo, pAllocator, pBuffer);
}

VKAPI_ATTR VkResult VKAPI_CALL vkCreateCommandPool(VkDevice device, const VkCommandPoolCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkCommandPool* pCommandPool) {
    static PFN_vkCreateCommandPool pfn = NULL;
    if (!pfn) pfn = (PFN_vkCreateCommandPool)vk_icdGetInstanceProcAddr(g_nvk_compat_instance, "vkCreateCommandPool");
    if (!pfn) { fprintf(stderr, "[NVK_COMPAT] MISSING SYMBOL: vkCreateCommandPool\n"); fflush(stderr); __builtin_trap(); }
    return pfn(device, pCreateInfo, pAllocator, pCommandPool);
}

VKAPI_ATTR VkResult VKAPI_CALL vkCreateDescriptorPool(VkDevice device, const VkDescriptorPoolCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkDescriptorPool* pDescriptorPool) {
    static PFN_vkCreateDescriptorPool pfn = NULL;
    if (!pfn) pfn = (PFN_vkCreateDescriptorPool)vk_icdGetInstanceProcAddr(g_nvk_compat_instance, "vkCreateDescriptorPool");
    if (!pfn) { fprintf(stderr, "[NVK_COMPAT] MISSING SYMBOL: vkCreateDescriptorPool\n"); fflush(stderr); __builtin_trap(); }
    return pfn(device, pCreateInfo, pAllocator, pDescriptorPool);
}

VKAPI_ATTR VkResult VKAPI_CALL vkCreateDescriptorSetLayout(VkDevice device, const VkDescriptorSetLayoutCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkDescriptorSetLayout* pSetLayout) {
    static PFN_vkCreateDescriptorSetLayout pfn = NULL;
    if (!pfn) pfn = (PFN_vkCreateDescriptorSetLayout)vk_icdGetInstanceProcAddr(g_nvk_compat_instance, "vkCreateDescriptorSetLayout");
    if (!pfn) { fprintf(stderr, "[NVK_COMPAT] MISSING SYMBOL: vkCreateDescriptorSetLayout\n"); fflush(stderr); __builtin_trap(); }
    return pfn(device, pCreateInfo, pAllocator, pSetLayout);
}

VKAPI_ATTR VkResult VKAPI_CALL vkCreateDevice(VkPhysicalDevice physicalDevice, const VkDeviceCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkDevice* pDevice) {
    static PFN_vkCreateDevice pfn = NULL;
    if (!pfn) pfn = (PFN_vkCreateDevice)vk_icdGetInstanceProcAddr(g_nvk_compat_instance, "vkCreateDevice");
    if (!pfn) { fprintf(stderr, "[NVK_COMPAT] MISSING SYMBOL: vkCreateDevice\n"); fflush(stderr); __builtin_trap(); }
    return pfn(physicalDevice, pCreateInfo, pAllocator, pDevice);
}

VKAPI_ATTR VkResult VKAPI_CALL vkCreateFence(VkDevice device, const VkFenceCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkFence* pFence) {
    static PFN_vkCreateFence pfn = NULL;
    if (!pfn) pfn = (PFN_vkCreateFence)vk_icdGetInstanceProcAddr(g_nvk_compat_instance, "vkCreateFence");
    if (!pfn) { fprintf(stderr, "[NVK_COMPAT] MISSING SYMBOL: vkCreateFence\n"); fflush(stderr); __builtin_trap(); }
    return pfn(device, pCreateInfo, pAllocator, pFence);
}

VKAPI_ATTR VkResult VKAPI_CALL vkCreateFramebuffer(VkDevice device, const VkFramebufferCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkFramebuffer* pFramebuffer) {
    static PFN_vkCreateFramebuffer pfn = NULL;
    if (!pfn) pfn = (PFN_vkCreateFramebuffer)vk_icdGetInstanceProcAddr(g_nvk_compat_instance, "vkCreateFramebuffer");
    if (!pfn) { fprintf(stderr, "[NVK_COMPAT] MISSING SYMBOL: vkCreateFramebuffer\n"); fflush(stderr); __builtin_trap(); }
    return pfn(device, pCreateInfo, pAllocator, pFramebuffer);
}

VKAPI_ATTR VkResult VKAPI_CALL vkCreateGraphicsPipelines(VkDevice device, VkPipelineCache pipelineCache, uint32_t createInfoCount, const VkGraphicsPipelineCreateInfo* pCreateInfos, const VkAllocationCallbacks* pAllocator, VkPipeline* pPipelines) {
    static PFN_vkCreateGraphicsPipelines pfn = NULL;
    if (!pfn) pfn = (PFN_vkCreateGraphicsPipelines)vk_icdGetInstanceProcAddr(g_nvk_compat_instance, "vkCreateGraphicsPipelines");
    if (!pfn) { fprintf(stderr, "[NVK_COMPAT] MISSING SYMBOL: vkCreateGraphicsPipelines\n"); fflush(stderr); __builtin_trap(); }
    return pfn(device, pipelineCache, createInfoCount, pCreateInfos, pAllocator, pPipelines);
}

VKAPI_ATTR VkResult VKAPI_CALL vkCreateImage(VkDevice device, const VkImageCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkImage* pImage) {
    static PFN_vkCreateImage pfn = NULL;
    if (!pfn) pfn = (PFN_vkCreateImage)vk_icdGetInstanceProcAddr(g_nvk_compat_instance, "vkCreateImage");
    if (!pfn) { fprintf(stderr, "[NVK_COMPAT] MISSING SYMBOL: vkCreateImage\n"); fflush(stderr); __builtin_trap(); }
    return pfn(device, pCreateInfo, pAllocator, pImage);
}

VKAPI_ATTR VkResult VKAPI_CALL vkCreateImageView(VkDevice device, const VkImageViewCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkImageView* pView) {
    static PFN_vkCreateImageView pfn = NULL;
    if (!pfn) pfn = (PFN_vkCreateImageView)vk_icdGetInstanceProcAddr(g_nvk_compat_instance, "vkCreateImageView");
    if (!pfn) { fprintf(stderr, "[NVK_COMPAT] MISSING SYMBOL: vkCreateImageView\n"); fflush(stderr); __builtin_trap(); }
    return pfn(device, pCreateInfo, pAllocator, pView);
}

VKAPI_ATTR VkResult VKAPI_CALL vkCreateInstance(const VkInstanceCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkInstance* pInstance) {
    static PFN_vkCreateInstance pfn = NULL;
    if (!pfn) pfn = (PFN_vkCreateInstance)vk_icdGetInstanceProcAddr(g_nvk_compat_instance, "vkCreateInstance");
    if (!pfn) { fprintf(stderr, "[NVK_COMPAT] MISSING SYMBOL: vkCreateInstance\n"); fflush(stderr); __builtin_trap(); }
    VkResult res = pfn(pCreateInfo, pAllocator, pInstance);
    if (res == VK_SUCCESS && pInstance && *pInstance != VK_NULL_HANDLE) g_nvk_compat_instance = *pInstance;
    return res;
}

VKAPI_ATTR VkResult VKAPI_CALL vkCreatePipelineLayout(VkDevice device, const VkPipelineLayoutCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkPipelineLayout* pPipelineLayout) {
    static PFN_vkCreatePipelineLayout pfn = NULL;
    if (!pfn) pfn = (PFN_vkCreatePipelineLayout)vk_icdGetInstanceProcAddr(g_nvk_compat_instance, "vkCreatePipelineLayout");
    if (!pfn) { fprintf(stderr, "[NVK_COMPAT] MISSING SYMBOL: vkCreatePipelineLayout\n"); fflush(stderr); __builtin_trap(); }
    return pfn(device, pCreateInfo, pAllocator, pPipelineLayout);
}

VKAPI_ATTR VkResult VKAPI_CALL vkCreateRenderPass(VkDevice device, const VkRenderPassCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkRenderPass* pRenderPass) {
    static PFN_vkCreateRenderPass pfn = NULL;
    if (!pfn) pfn = (PFN_vkCreateRenderPass)vk_icdGetInstanceProcAddr(g_nvk_compat_instance, "vkCreateRenderPass");
    if (!pfn) { fprintf(stderr, "[NVK_COMPAT] MISSING SYMBOL: vkCreateRenderPass\n"); fflush(stderr); __builtin_trap(); }
    return pfn(device, pCreateInfo, pAllocator, pRenderPass);
}

VKAPI_ATTR VkResult VKAPI_CALL vkCreateSampler(VkDevice device, const VkSamplerCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkSampler* pSampler) {
    static PFN_vkCreateSampler pfn = NULL;
    if (!pfn) pfn = (PFN_vkCreateSampler)vk_icdGetInstanceProcAddr(g_nvk_compat_instance, "vkCreateSampler");
    if (!pfn) { fprintf(stderr, "[NVK_COMPAT] MISSING SYMBOL: vkCreateSampler\n"); fflush(stderr); __builtin_trap(); }
    return pfn(device, pCreateInfo, pAllocator, pSampler);
}

VKAPI_ATTR VkResult VKAPI_CALL vkCreateSemaphore(VkDevice device, const VkSemaphoreCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkSemaphore* pSemaphore) {
    static PFN_vkCreateSemaphore pfn = NULL;
    if (!pfn) pfn = (PFN_vkCreateSemaphore)vk_icdGetInstanceProcAddr(g_nvk_compat_instance, "vkCreateSemaphore");
    if (!pfn) { fprintf(stderr, "[NVK_COMPAT] MISSING SYMBOL: vkCreateSemaphore\n"); fflush(stderr); __builtin_trap(); }
    return pfn(device, pCreateInfo, pAllocator, pSemaphore);
}

VKAPI_ATTR VkResult VKAPI_CALL vkCreateShaderModule(VkDevice device, const VkShaderModuleCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkShaderModule* pShaderModule) {
    static PFN_vkCreateShaderModule pfn = NULL;
    if (!pfn) pfn = (PFN_vkCreateShaderModule)vk_icdGetInstanceProcAddr(g_nvk_compat_instance, "vkCreateShaderModule");
    if (!pfn) { fprintf(stderr, "[NVK_COMPAT] MISSING SYMBOL: vkCreateShaderModule\n"); fflush(stderr); __builtin_trap(); }
    return pfn(device, pCreateInfo, pAllocator, pShaderModule);
}

VKAPI_ATTR VkResult VKAPI_CALL vkCreateSwapchainKHR(VkDevice device, const VkSwapchainCreateInfoKHR* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkSwapchainKHR* pSwapchain) {
    static PFN_vkCreateSwapchainKHR pfn = NULL;
    if (!pfn) pfn = (PFN_vkCreateSwapchainKHR)vk_icdGetInstanceProcAddr(g_nvk_compat_instance, "vkCreateSwapchainKHR");
    if (!pfn) { fprintf(stderr, "[NVK_COMPAT] MISSING SYMBOL: vkCreateSwapchainKHR\n"); fflush(stderr); __builtin_trap(); }
    return pfn(device, pCreateInfo, pAllocator, pSwapchain);
}

VKAPI_ATTR void VKAPI_CALL vkDestroyBuffer(VkDevice device, VkBuffer buffer, const VkAllocationCallbacks* pAllocator) {
    static PFN_vkDestroyBuffer pfn = NULL;
    if (!pfn) pfn = (PFN_vkDestroyBuffer)vk_icdGetInstanceProcAddr(g_nvk_compat_instance, "vkDestroyBuffer");
    if (!pfn) { fprintf(stderr, "[NVK_COMPAT] MISSING SYMBOL: vkDestroyBuffer\n"); fflush(stderr); __builtin_trap(); }
    pfn(device, buffer, pAllocator);
}

VKAPI_ATTR void VKAPI_CALL vkDestroyCommandPool(VkDevice device, VkCommandPool commandPool, const VkAllocationCallbacks* pAllocator) {
    static PFN_vkDestroyCommandPool pfn = NULL;
    if (!pfn) pfn = (PFN_vkDestroyCommandPool)vk_icdGetInstanceProcAddr(g_nvk_compat_instance, "vkDestroyCommandPool");
    if (!pfn) { fprintf(stderr, "[NVK_COMPAT] MISSING SYMBOL: vkDestroyCommandPool\n"); fflush(stderr); __builtin_trap(); }
    pfn(device, commandPool, pAllocator);
}

VKAPI_ATTR void VKAPI_CALL vkDestroyDescriptorPool(VkDevice device, VkDescriptorPool descriptorPool, const VkAllocationCallbacks* pAllocator) {
    static PFN_vkDestroyDescriptorPool pfn = NULL;
    if (!pfn) pfn = (PFN_vkDestroyDescriptorPool)vk_icdGetInstanceProcAddr(g_nvk_compat_instance, "vkDestroyDescriptorPool");
    if (!pfn) { fprintf(stderr, "[NVK_COMPAT] MISSING SYMBOL: vkDestroyDescriptorPool\n"); fflush(stderr); __builtin_trap(); }
    pfn(device, descriptorPool, pAllocator);
}

VKAPI_ATTR void VKAPI_CALL vkDestroyDescriptorSetLayout(VkDevice device, VkDescriptorSetLayout descriptorSetLayout, const VkAllocationCallbacks* pAllocator) {
    static PFN_vkDestroyDescriptorSetLayout pfn = NULL;
    if (!pfn) pfn = (PFN_vkDestroyDescriptorSetLayout)vk_icdGetInstanceProcAddr(g_nvk_compat_instance, "vkDestroyDescriptorSetLayout");
    if (!pfn) { fprintf(stderr, "[NVK_COMPAT] MISSING SYMBOL: vkDestroyDescriptorSetLayout\n"); fflush(stderr); __builtin_trap(); }
    pfn(device, descriptorSetLayout, pAllocator);
}

VKAPI_ATTR void VKAPI_CALL vkDestroyDevice(VkDevice device, const VkAllocationCallbacks* pAllocator) {
    static PFN_vkDestroyDevice pfn = NULL;
    if (!pfn) pfn = (PFN_vkDestroyDevice)vk_icdGetInstanceProcAddr(g_nvk_compat_instance, "vkDestroyDevice");
    if (!pfn) { fprintf(stderr, "[NVK_COMPAT] MISSING SYMBOL: vkDestroyDevice\n"); fflush(stderr); __builtin_trap(); }
    pfn(device, pAllocator);
}

VKAPI_ATTR void VKAPI_CALL vkDestroyFence(VkDevice device, VkFence fence, const VkAllocationCallbacks* pAllocator) {
    static PFN_vkDestroyFence pfn = NULL;
    if (!pfn) pfn = (PFN_vkDestroyFence)vk_icdGetInstanceProcAddr(g_nvk_compat_instance, "vkDestroyFence");
    if (!pfn) { fprintf(stderr, "[NVK_COMPAT] MISSING SYMBOL: vkDestroyFence\n"); fflush(stderr); __builtin_trap(); }
    pfn(device, fence, pAllocator);
}

VKAPI_ATTR void VKAPI_CALL vkDestroyFramebuffer(VkDevice device, VkFramebuffer framebuffer, const VkAllocationCallbacks* pAllocator) {
    static PFN_vkDestroyFramebuffer pfn = NULL;
    if (!pfn) pfn = (PFN_vkDestroyFramebuffer)vk_icdGetInstanceProcAddr(g_nvk_compat_instance, "vkDestroyFramebuffer");
    if (!pfn) { fprintf(stderr, "[NVK_COMPAT] MISSING SYMBOL: vkDestroyFramebuffer\n"); fflush(stderr); __builtin_trap(); }
    pfn(device, framebuffer, pAllocator);
}

VKAPI_ATTR void VKAPI_CALL vkDestroyImage(VkDevice device, VkImage image, const VkAllocationCallbacks* pAllocator) {
    static PFN_vkDestroyImage pfn = NULL;
    if (!pfn) pfn = (PFN_vkDestroyImage)vk_icdGetInstanceProcAddr(g_nvk_compat_instance, "vkDestroyImage");
    if (!pfn) { fprintf(stderr, "[NVK_COMPAT] MISSING SYMBOL: vkDestroyImage\n"); fflush(stderr); __builtin_trap(); }
    pfn(device, image, pAllocator);
}

VKAPI_ATTR void VKAPI_CALL vkDestroyImageView(VkDevice device, VkImageView imageView, const VkAllocationCallbacks* pAllocator) {
    static PFN_vkDestroyImageView pfn = NULL;
    if (!pfn) pfn = (PFN_vkDestroyImageView)vk_icdGetInstanceProcAddr(g_nvk_compat_instance, "vkDestroyImageView");
    if (!pfn) { fprintf(stderr, "[NVK_COMPAT] MISSING SYMBOL: vkDestroyImageView\n"); fflush(stderr); __builtin_trap(); }
    pfn(device, imageView, pAllocator);
}

VKAPI_ATTR void VKAPI_CALL vkDestroyInstance(VkInstance instance, const VkAllocationCallbacks* pAllocator) {
    static PFN_vkDestroyInstance pfn = NULL;
    if (!pfn) pfn = (PFN_vkDestroyInstance)vk_icdGetInstanceProcAddr(instance, "vkDestroyInstance");
    if (!pfn) { fprintf(stderr, "[NVK_COMPAT] MISSING SYMBOL: vkDestroyInstance\n"); fflush(stderr); __builtin_trap(); }
    pfn(instance, pAllocator);
}

VKAPI_ATTR void VKAPI_CALL vkDestroyPipeline(VkDevice device, VkPipeline pipeline, const VkAllocationCallbacks* pAllocator) {
    static PFN_vkDestroyPipeline pfn = NULL;
    if (!pfn) pfn = (PFN_vkDestroyPipeline)vk_icdGetInstanceProcAddr(g_nvk_compat_instance, "vkDestroyPipeline");
    if (!pfn) { fprintf(stderr, "[NVK_COMPAT] MISSING SYMBOL: vkDestroyPipeline\n"); fflush(stderr); __builtin_trap(); }
    pfn(device, pipeline, pAllocator);
}

VKAPI_ATTR void VKAPI_CALL vkDestroyPipelineLayout(VkDevice device, VkPipelineLayout pipelineLayout, const VkAllocationCallbacks* pAllocator) {
    static PFN_vkDestroyPipelineLayout pfn = NULL;
    if (!pfn) pfn = (PFN_vkDestroyPipelineLayout)vk_icdGetInstanceProcAddr(g_nvk_compat_instance, "vkDestroyPipelineLayout");
    if (!pfn) { fprintf(stderr, "[NVK_COMPAT] MISSING SYMBOL: vkDestroyPipelineLayout\n"); fflush(stderr); __builtin_trap(); }
    pfn(device, pipelineLayout, pAllocator);
}

VKAPI_ATTR void VKAPI_CALL vkDestroyRenderPass(VkDevice device, VkRenderPass renderPass, const VkAllocationCallbacks* pAllocator) {
    static PFN_vkDestroyRenderPass pfn = NULL;
    if (!pfn) pfn = (PFN_vkDestroyRenderPass)vk_icdGetInstanceProcAddr(g_nvk_compat_instance, "vkDestroyRenderPass");
    if (!pfn) { fprintf(stderr, "[NVK_COMPAT] MISSING SYMBOL: vkDestroyRenderPass\n"); fflush(stderr); __builtin_trap(); }
    pfn(device, renderPass, pAllocator);
}

VKAPI_ATTR void VKAPI_CALL vkDestroySampler(VkDevice device, VkSampler sampler, const VkAllocationCallbacks* pAllocator) {
    static PFN_vkDestroySampler pfn = NULL;
    if (!pfn) pfn = (PFN_vkDestroySampler)vk_icdGetInstanceProcAddr(g_nvk_compat_instance, "vkDestroySampler");
    if (!pfn) { fprintf(stderr, "[NVK_COMPAT] MISSING SYMBOL: vkDestroySampler\n"); fflush(stderr); __builtin_trap(); }
    pfn(device, sampler, pAllocator);
}

VKAPI_ATTR void VKAPI_CALL vkDestroySemaphore(VkDevice device, VkSemaphore semaphore, const VkAllocationCallbacks* pAllocator) {
    static PFN_vkDestroySemaphore pfn = NULL;
    if (!pfn) pfn = (PFN_vkDestroySemaphore)vk_icdGetInstanceProcAddr(g_nvk_compat_instance, "vkDestroySemaphore");
    if (!pfn) { fprintf(stderr, "[NVK_COMPAT] MISSING SYMBOL: vkDestroySemaphore\n"); fflush(stderr); __builtin_trap(); }
    pfn(device, semaphore, pAllocator);
}

VKAPI_ATTR void VKAPI_CALL vkDestroyShaderModule(VkDevice device, VkShaderModule shaderModule, const VkAllocationCallbacks* pAllocator) {
    static PFN_vkDestroyShaderModule pfn = NULL;
    if (!pfn) pfn = (PFN_vkDestroyShaderModule)vk_icdGetInstanceProcAddr(g_nvk_compat_instance, "vkDestroyShaderModule");
    if (!pfn) { fprintf(stderr, "[NVK_COMPAT] MISSING SYMBOL: vkDestroyShaderModule\n"); fflush(stderr); __builtin_trap(); }
    pfn(device, shaderModule, pAllocator);
}

VKAPI_ATTR void VKAPI_CALL vkDestroySurfaceKHR(VkInstance instance, VkSurfaceKHR surface, const VkAllocationCallbacks* pAllocator) {
    static PFN_vkDestroySurfaceKHR pfn = NULL;
    if (!pfn) pfn = (PFN_vkDestroySurfaceKHR)vk_icdGetInstanceProcAddr(instance, "vkDestroySurfaceKHR");
    if (!pfn) { fprintf(stderr, "[NVK_COMPAT] MISSING SYMBOL: vkDestroySurfaceKHR\n"); fflush(stderr); __builtin_trap(); }
    pfn(instance, surface, pAllocator);
}

VKAPI_ATTR void VKAPI_CALL vkDestroySwapchainKHR(VkDevice device, VkSwapchainKHR swapchain, const VkAllocationCallbacks* pAllocator) {
    static PFN_vkDestroySwapchainKHR pfn = NULL;
    if (!pfn) pfn = (PFN_vkDestroySwapchainKHR)vk_icdGetInstanceProcAddr(g_nvk_compat_instance, "vkDestroySwapchainKHR");
    if (!pfn) { fprintf(stderr, "[NVK_COMPAT] MISSING SYMBOL: vkDestroySwapchainKHR\n"); fflush(stderr); __builtin_trap(); }
    pfn(device, swapchain, pAllocator);
}

VKAPI_ATTR VkResult VKAPI_CALL vkDeviceWaitIdle(VkDevice device) {
    static PFN_vkDeviceWaitIdle pfn = NULL;
    if (!pfn) pfn = (PFN_vkDeviceWaitIdle)vk_icdGetInstanceProcAddr(g_nvk_compat_instance, "vkDeviceWaitIdle");
    if (!pfn) { fprintf(stderr, "[NVK_COMPAT] MISSING SYMBOL: vkDeviceWaitIdle\n"); fflush(stderr); __builtin_trap(); }
    return pfn(device);
}

VKAPI_ATTR VkResult VKAPI_CALL vkEndCommandBuffer(VkCommandBuffer commandBuffer) {
    static PFN_vkEndCommandBuffer pfn = NULL;
    if (!pfn) pfn = (PFN_vkEndCommandBuffer)vk_icdGetInstanceProcAddr(g_nvk_compat_instance, "vkEndCommandBuffer");
    if (!pfn) { fprintf(stderr, "[NVK_COMPAT] MISSING SYMBOL: vkEndCommandBuffer\n"); fflush(stderr); __builtin_trap(); }
    return pfn(commandBuffer);
}

VKAPI_ATTR VkResult VKAPI_CALL vkEnumeratePhysicalDevices(VkInstance instance, uint32_t* pPhysicalDeviceCount, VkPhysicalDevice* pPhysicalDevices) {
    fprintf(stderr, "[NVK_COMPAT] vkEnumeratePhysicalDevices enter inst=%p\n", (void*)instance);
    fflush(stderr);
    static PFN_vkEnumeratePhysicalDevices pfn = NULL;
    if (!pfn) pfn = (PFN_vkEnumeratePhysicalDevices)vk_icdGetInstanceProcAddr(instance, "vkEnumeratePhysicalDevices");
    fprintf(stderr, "[NVK_COMPAT] vkEnumeratePhysicalDevices pfn=%p\n", (void*)pfn);
    fflush(stderr);
    if (!pfn) { fprintf(stderr, "[NVK_COMPAT] MISSING SYMBOL: vkEnumeratePhysicalDevices\n"); fflush(stderr); __builtin_trap(); }
    VkResult r = pfn(instance, pPhysicalDeviceCount, pPhysicalDevices);
    fprintf(stderr, "[NVK_COMPAT] vkEnumeratePhysicalDevices ret=%d cnt=%u\n", (int)r, pPhysicalDeviceCount ? *pPhysicalDeviceCount : 999999u);
    fflush(stderr);
    return r;
}
VKAPI_ATTR void VKAPI_CALL vkFreeCommandBuffers(VkDevice device, VkCommandPool commandPool, uint32_t commandBufferCount, const VkCommandBuffer* pCommandBuffers) {
    static PFN_vkFreeCommandBuffers pfn = NULL;
    if (!pfn) pfn = (PFN_vkFreeCommandBuffers)vk_icdGetInstanceProcAddr(g_nvk_compat_instance, "vkFreeCommandBuffers");
    if (!pfn) { fprintf(stderr, "[NVK_COMPAT] MISSING SYMBOL: vkFreeCommandBuffers\n"); fflush(stderr); __builtin_trap(); }
    pfn(device, commandPool, commandBufferCount, pCommandBuffers);
}

VKAPI_ATTR VkResult VKAPI_CALL vkFreeDescriptorSets(VkDevice device, VkDescriptorPool descriptorPool, uint32_t descriptorSetCount, const VkDescriptorSet* pDescriptorSets) {
    static PFN_vkFreeDescriptorSets pfn = NULL;
    if (!pfn) pfn = (PFN_vkFreeDescriptorSets)vk_icdGetInstanceProcAddr(g_nvk_compat_instance, "vkFreeDescriptorSets");
    if (!pfn) { fprintf(stderr, "[NVK_COMPAT] MISSING SYMBOL: vkFreeDescriptorSets\n"); fflush(stderr); __builtin_trap(); }
    return pfn(device, descriptorPool, descriptorSetCount, pDescriptorSets);
}


VKAPI_ATTR void VKAPI_CALL vkFreeMemory(VkDevice device, VkDeviceMemory memory, const VkAllocationCallbacks* pAllocator) {
    static PFN_vkFreeMemory pfn = NULL;
    if (!pfn) pfn = (PFN_vkFreeMemory)vk_icdGetInstanceProcAddr(g_nvk_compat_instance, "vkFreeMemory");
    if (!pfn) { fprintf(stderr, "[NVK_COMPAT] MISSING SYMBOL: vkFreeMemory\n"); fflush(stderr); __builtin_trap(); }
    pfn(device, memory, pAllocator);
}

VKAPI_ATTR void VKAPI_CALL vkGetBufferMemoryRequirements(VkDevice device, VkBuffer buffer, VkMemoryRequirements* pMemoryRequirements) {
    static PFN_vkGetBufferMemoryRequirements pfn = NULL;
    if (!pfn) pfn = (PFN_vkGetBufferMemoryRequirements)vk_icdGetInstanceProcAddr(g_nvk_compat_instance, "vkGetBufferMemoryRequirements");
    if (!pfn) { fprintf(stderr, "[NVK_COMPAT] MISSING SYMBOL: vkGetBufferMemoryRequirements\n"); fflush(stderr); __builtin_trap(); }
    pfn(device, buffer, pMemoryRequirements);
}

VKAPI_ATTR void VKAPI_CALL vkGetDeviceQueue(VkDevice device, uint32_t queueFamilyIndex, uint32_t queueIndex, VkQueue* pQueue) {
    static PFN_vkGetDeviceQueue pfn = NULL;
    if (!pfn) pfn = (PFN_vkGetDeviceQueue)vk_icdGetInstanceProcAddr(g_nvk_compat_instance, "vkGetDeviceQueue");
    if (!pfn) { fprintf(stderr, "[NVK_COMPAT] MISSING SYMBOL: vkGetDeviceQueue\n"); fflush(stderr); __builtin_trap(); }
    pfn(device, queueFamilyIndex, queueIndex, pQueue);
}

VKAPI_ATTR VkResult VKAPI_CALL vkGetFenceStatus(VkDevice device, VkFence fence) {
    static PFN_vkGetFenceStatus pfn = NULL;
    if (!pfn) pfn = (PFN_vkGetFenceStatus)vk_icdGetInstanceProcAddr(g_nvk_compat_instance, "vkGetFenceStatus");
    if (!pfn) { fprintf(stderr, "[NVK_COMPAT] MISSING SYMBOL: vkGetFenceStatus\n"); fflush(stderr); __builtin_trap(); }
    return pfn(device, fence);
}

VKAPI_ATTR void VKAPI_CALL vkGetImageMemoryRequirements(VkDevice device, VkImage image, VkMemoryRequirements* pMemoryRequirements) {
    static PFN_vkGetImageMemoryRequirements pfn = NULL;
    if (!pfn) pfn = (PFN_vkGetImageMemoryRequirements)vk_icdGetInstanceProcAddr(g_nvk_compat_instance, "vkGetImageMemoryRequirements");
    if (!pfn) { fprintf(stderr, "[NVK_COMPAT] MISSING SYMBOL: vkGetImageMemoryRequirements\n"); fflush(stderr); __builtin_trap(); }
    pfn(device, image, pMemoryRequirements);
}

VKAPI_ATTR void VKAPI_CALL vkGetImageSubresourceLayout(VkDevice device, VkImage image, const VkImageSubresource* pSubresource, VkSubresourceLayout* pLayout) {
    static PFN_vkGetImageSubresourceLayout pfn = NULL;
    if (!pfn) pfn = (PFN_vkGetImageSubresourceLayout)vk_icdGetInstanceProcAddr(g_nvk_compat_instance, "vkGetImageSubresourceLayout");
    if (!pfn) { fprintf(stderr, "[NVK_COMPAT] MISSING SYMBOL: vkGetImageSubresourceLayout\n"); fflush(stderr); __builtin_trap(); }
    pfn(device, image, pSubresource, pLayout);
}

VKAPI_ATTR void VKAPI_CALL vkGetPhysicalDeviceMemoryProperties(VkPhysicalDevice physicalDevice, VkPhysicalDeviceMemoryProperties* pMemoryProperties) {
    static PFN_vkGetPhysicalDeviceMemoryProperties pfn = NULL;
    if (!pfn) pfn = (PFN_vkGetPhysicalDeviceMemoryProperties)vk_icdGetInstanceProcAddr(g_nvk_compat_instance, "vkGetPhysicalDeviceMemoryProperties");
    if (!pfn) { fprintf(stderr, "[NVK_COMPAT] MISSING SYMBOL: vkGetPhysicalDeviceMemoryProperties\n"); fflush(stderr); __builtin_trap(); }
    pfn(physicalDevice, pMemoryProperties);
}

VKAPI_ATTR void VKAPI_CALL vkGetPhysicalDeviceProperties(VkPhysicalDevice physicalDevice, VkPhysicalDeviceProperties* pProperties) {
    static PFN_vkGetPhysicalDeviceProperties pfn = NULL;
    if (!pfn) pfn = (PFN_vkGetPhysicalDeviceProperties)vk_icdGetInstanceProcAddr(g_nvk_compat_instance, "vkGetPhysicalDeviceProperties");
    if (!pfn) { fprintf(stderr, "[NVK_COMPAT] MISSING SYMBOL: vkGetPhysicalDeviceProperties\n"); fflush(stderr); __builtin_trap(); }
    pfn(physicalDevice, pProperties);
}

VKAPI_ATTR void VKAPI_CALL vkGetPhysicalDeviceQueueFamilyProperties(VkPhysicalDevice physicalDevice, uint32_t* pQueueFamilyPropertyCount, VkQueueFamilyProperties* pQueueFamilyProperties) {
    static PFN_vkGetPhysicalDeviceQueueFamilyProperties pfn = NULL;
    if (!pfn) pfn = (PFN_vkGetPhysicalDeviceQueueFamilyProperties)vk_icdGetInstanceProcAddr(g_nvk_compat_instance, "vkGetPhysicalDeviceQueueFamilyProperties");
    if (!pfn) { fprintf(stderr, "[NVK_COMPAT] MISSING SYMBOL: vkGetPhysicalDeviceQueueFamilyProperties\n"); fflush(stderr); __builtin_trap(); }
    pfn(physicalDevice, pQueueFamilyPropertyCount, pQueueFamilyProperties);
}

VKAPI_ATTR VkResult VKAPI_CALL vkGetPhysicalDeviceSurfaceCapabilitiesKHR(VkPhysicalDevice physicalDevice, VkSurfaceKHR surface, VkSurfaceCapabilitiesKHR* pSurfaceCapabilities) {
    static PFN_vkGetPhysicalDeviceSurfaceCapabilitiesKHR pfn = NULL;
    if (!pfn) pfn = (PFN_vkGetPhysicalDeviceSurfaceCapabilitiesKHR)vk_icdGetInstanceProcAddr(g_nvk_compat_instance, "vkGetPhysicalDeviceSurfaceCapabilitiesKHR");
    if (!pfn) { fprintf(stderr, "[NVK_COMPAT] MISSING SYMBOL: vkGetPhysicalDeviceSurfaceCapabilitiesKHR\n"); fflush(stderr); __builtin_trap(); }
    return pfn(physicalDevice, surface, pSurfaceCapabilities);
}

VKAPI_ATTR VkResult VKAPI_CALL vkGetPhysicalDeviceSurfaceFormatsKHR(VkPhysicalDevice physicalDevice, VkSurfaceKHR surface, uint32_t* pSurfaceFormatCount, VkSurfaceFormatKHR* pSurfaceFormats) {
    static PFN_vkGetPhysicalDeviceSurfaceFormatsKHR pfn = NULL;
    if (!pfn) pfn = (PFN_vkGetPhysicalDeviceSurfaceFormatsKHR)vk_icdGetInstanceProcAddr(g_nvk_compat_instance, "vkGetPhysicalDeviceSurfaceFormatsKHR");
    if (!pfn) { fprintf(stderr, "[NVK_COMPAT] MISSING SYMBOL: vkGetPhysicalDeviceSurfaceFormatsKHR\n"); fflush(stderr); __builtin_trap(); }
    return pfn(physicalDevice, surface, pSurfaceFormatCount, pSurfaceFormats);
}

VKAPI_ATTR VkResult VKAPI_CALL vkGetPhysicalDeviceSurfacePresentModesKHR(VkPhysicalDevice physicalDevice, VkSurfaceKHR surface, uint32_t* pPresentModeCount, VkPresentModeKHR* pPresentModes) {
    static PFN_vkGetPhysicalDeviceSurfacePresentModesKHR pfn = NULL;
    if (!pfn) pfn = (PFN_vkGetPhysicalDeviceSurfacePresentModesKHR)vk_icdGetInstanceProcAddr(g_nvk_compat_instance, "vkGetPhysicalDeviceSurfacePresentModesKHR");
    if (!pfn) { fprintf(stderr, "[NVK_COMPAT] MISSING SYMBOL: vkGetPhysicalDeviceSurfacePresentModesKHR\n"); fflush(stderr); __builtin_trap(); }
    return pfn(physicalDevice, surface, pPresentModeCount, pPresentModes);
}

VKAPI_ATTR VkResult VKAPI_CALL vkGetPhysicalDeviceSurfaceSupportKHR(VkPhysicalDevice physicalDevice, uint32_t queueFamilyIndex, VkSurfaceKHR surface, VkBool32* pSupported) {
    static PFN_vkGetPhysicalDeviceSurfaceSupportKHR pfn = NULL;
    if (!pfn) pfn = (PFN_vkGetPhysicalDeviceSurfaceSupportKHR)vk_icdGetInstanceProcAddr(g_nvk_compat_instance, "vkGetPhysicalDeviceSurfaceSupportKHR");
    if (!pfn) { fprintf(stderr, "[NVK_COMPAT] MISSING SYMBOL: vkGetPhysicalDeviceSurfaceSupportKHR\n"); fflush(stderr); __builtin_trap(); }
    return pfn(physicalDevice, queueFamilyIndex, surface, pSupported);
}

VKAPI_ATTR VkResult VKAPI_CALL vkGetSwapchainImagesKHR(VkDevice device, VkSwapchainKHR swapchain, uint32_t* pSwapchainImageCount, VkImage* pSwapchainImages) {
    static PFN_vkGetSwapchainImagesKHR pfn = NULL;
    if (!pfn) pfn = (PFN_vkGetSwapchainImagesKHR)vk_icdGetInstanceProcAddr(g_nvk_compat_instance, "vkGetSwapchainImagesKHR");
    if (!pfn) { fprintf(stderr, "[NVK_COMPAT] MISSING SYMBOL: vkGetSwapchainImagesKHR\n"); fflush(stderr); __builtin_trap(); }
    return pfn(device, swapchain, pSwapchainImageCount, pSwapchainImages);
}

VKAPI_ATTR VkResult VKAPI_CALL vkMapMemory(VkDevice device, VkDeviceMemory memory, VkDeviceSize offset, VkDeviceSize size, VkMemoryMapFlags flags, void** ppData) {
    static PFN_vkMapMemory pfn = NULL;
    if (!pfn) pfn = (PFN_vkMapMemory)vk_icdGetInstanceProcAddr(g_nvk_compat_instance, "vkMapMemory");
    if (!pfn) { fprintf(stderr, "[NVK_COMPAT] MISSING SYMBOL: vkMapMemory\n"); fflush(stderr); __builtin_trap(); }
    return pfn(device, memory, offset, size, flags, ppData);
}

VKAPI_ATTR VkResult VKAPI_CALL vkQueuePresentKHR(VkQueue queue, const VkPresentInfoKHR* pPresentInfo) {
    static PFN_vkQueuePresentKHR pfn = NULL;
    if (!pfn) pfn = (PFN_vkQueuePresentKHR)vk_icdGetInstanceProcAddr(g_nvk_compat_instance, "vkQueuePresentKHR");
    if (!pfn) { fprintf(stderr, "[NVK_COMPAT] MISSING SYMBOL: vkQueuePresentKHR\n"); fflush(stderr); __builtin_trap(); }
    return pfn(queue, pPresentInfo);
}

VKAPI_ATTR VkResult VKAPI_CALL vkQueueSubmit(VkQueue queue, uint32_t submitCount, const VkSubmitInfo* pSubmits, VkFence fence) {
    static PFN_vkQueueSubmit pfn = NULL;
    if (!pfn) pfn = (PFN_vkQueueSubmit)vk_icdGetInstanceProcAddr(g_nvk_compat_instance, "vkQueueSubmit");
    if (!pfn) { fprintf(stderr, "[NVK_COMPAT] MISSING SYMBOL: vkQueueSubmit\n"); fflush(stderr); __builtin_trap(); }
    return pfn(queue, submitCount, pSubmits, fence);
}

VKAPI_ATTR VkResult VKAPI_CALL vkQueueWaitIdle(VkQueue queue) {
    static PFN_vkQueueWaitIdle pfn = NULL;
    if (!pfn) pfn = (PFN_vkQueueWaitIdle)vk_icdGetInstanceProcAddr(g_nvk_compat_instance, "vkQueueWaitIdle");
    if (!pfn) { fprintf(stderr, "[NVK_COMPAT] MISSING SYMBOL: vkQueueWaitIdle\n"); fflush(stderr); __builtin_trap(); }
    return pfn(queue);
}

VKAPI_ATTR VkResult VKAPI_CALL vkResetCommandBuffer(VkCommandBuffer commandBuffer, VkCommandBufferResetFlags flags) {
    static PFN_vkResetCommandBuffer pfn = NULL;
    if (!pfn) pfn = (PFN_vkResetCommandBuffer)vk_icdGetInstanceProcAddr(g_nvk_compat_instance, "vkResetCommandBuffer");
    if (!pfn) { fprintf(stderr, "[NVK_COMPAT] MISSING SYMBOL: vkResetCommandBuffer\n"); fflush(stderr); __builtin_trap(); }
    return pfn(commandBuffer, flags);
}

VKAPI_ATTR VkResult VKAPI_CALL vkResetFences(VkDevice device, uint32_t fenceCount, const VkFence* pFences) {
    static PFN_vkResetFences pfn = NULL;
    if (!pfn) pfn = (PFN_vkResetFences)vk_icdGetInstanceProcAddr(g_nvk_compat_instance, "vkResetFences");
    if (!pfn) { fprintf(stderr, "[NVK_COMPAT] MISSING SYMBOL: vkResetFences\n"); fflush(stderr); __builtin_trap(); }
    return pfn(device, fenceCount, pFences);
}

VKAPI_ATTR void VKAPI_CALL vkUnmapMemory(VkDevice device, VkDeviceMemory memory) {
    static PFN_vkUnmapMemory pfn = NULL;
    if (!pfn) pfn = (PFN_vkUnmapMemory)vk_icdGetInstanceProcAddr(g_nvk_compat_instance, "vkUnmapMemory");
    if (!pfn) { fprintf(stderr, "[NVK_COMPAT] MISSING SYMBOL: vkUnmapMemory\n"); fflush(stderr); __builtin_trap(); }
    pfn(device, memory);
}

VKAPI_ATTR void VKAPI_CALL vkUpdateDescriptorSets(VkDevice device, uint32_t descriptorWriteCount, const VkWriteDescriptorSet* pDescriptorWrites, uint32_t descriptorCopyCount, const VkCopyDescriptorSet* pDescriptorCopies) {
    static PFN_vkUpdateDescriptorSets pfn = NULL;
    if (!pfn) pfn = (PFN_vkUpdateDescriptorSets)vk_icdGetInstanceProcAddr(g_nvk_compat_instance, "vkUpdateDescriptorSets");
    if (!pfn) { fprintf(stderr, "[NVK_COMPAT] MISSING SYMBOL: vkUpdateDescriptorSets\n"); fflush(stderr); __builtin_trap(); }
    pfn(device, descriptorWriteCount, pDescriptorWrites, descriptorCopyCount, pDescriptorCopies);
}

VKAPI_ATTR VkResult VKAPI_CALL vkWaitForFences(VkDevice device, uint32_t fenceCount, const VkFence* pFences, VkBool32 waitAll, uint64_t timeout) {
    static PFN_vkWaitForFences pfn = NULL;
    if (!pfn) pfn = (PFN_vkWaitForFences)vk_icdGetInstanceProcAddr(g_nvk_compat_instance, "vkWaitForFences");
    if (!pfn) { fprintf(stderr, "[NVK_COMPAT] MISSING SYMBOL: vkWaitForFences\n"); fflush(stderr); __builtin_trap(); }
    return pfn(device, fenceCount, pFences, waitAll, timeout);
}

#ifdef __SWITCH__
#define _GNU_SOURCE
#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <pthread.h>
#include <pwd.h>
#include <signal.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

long sysconf(int name) {
    switch (name) {
#if defined(_SC_PAGESIZE)
        case _SC_PAGESIZE:
#elif defined(_SC_PAGE_SIZE)
        case _SC_PAGE_SIZE:
#endif
            return 4096;
#ifdef _SC_NPROCESSORS_CONF
        case _SC_NPROCESSORS_CONF:
#endif
#ifdef _SC_NPROCESSORS_ONLN
        case _SC_NPROCESSORS_ONLN:
#endif
            return 4;
#ifdef _SC_PHYS_PAGES
        case _SC_PHYS_PAGES:
            return (1024L * 1024L * 1024L) / 4096L;
#endif
#ifdef _SC_AVPHYS_PAGES
        case _SC_AVPHYS_PAGES:
            return (512L * 1024L * 1024L) / 4096L;
#endif
        default:
            errno = EINVAL;
            return -1;
    }
}

int flock(int fd, int operation) {
    (void)fd;
    (void)operation;
    return 0;
}

int dirfd(DIR *dirp) {
    (void)dirp;
    errno = ENOSYS;
    return -1;
}

int fstatat(int dirfd_val, const char *pathname, struct stat *statbuf, int flags) {
    (void)dirfd_val;
    (void)pathname;
    (void)statbuf;
    (void)flags;
    errno = ENOSYS;
    return -1;
}

int getpwuid_r(uid_t uid, struct passwd *pwd, char *buf, size_t buflen, struct passwd **result) {
    (void)uid;
    (void)pwd;
    (void)buf;
    (void)buflen;
    if (result) {
        *result = NULL;
    }
    return 0;
}

int pthread_sigmask(int how, const sigset_t *set, sigset_t *oldset) {
    (void)how;
    (void)set;
    if (oldset) {
        sigemptyset(oldset);
    }
    return 0;
}

uid_t getuid(void) { return 0; }
uid_t geteuid(void) { return 0; }
gid_t getgid(void) { return 0; }
gid_t getegid(void) { return 0; }
#endif
