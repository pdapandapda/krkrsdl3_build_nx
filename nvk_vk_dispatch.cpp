#ifdef __SWITCH__
#include <vulkan/vulkan.h>
#include <atomic>
#include <cstdint>

extern "C" {
VKAPI_ATTR PFN_vkVoidFunction VKAPI_CALL vk_icdGetInstanceProcAddr(
    VkInstance instance,
    const char* pName);
}

namespace {

std::atomic<VkInstance> g_last_instance{VK_NULL_HANDLE};
std::atomic<VkDevice> g_last_device{VK_NULL_HANDLE};

PFN_vkGetInstanceProcAddr g_pfn_get_instance_proc_addr = nullptr;
PFN_vkGetDeviceProcAddr g_pfn_get_device_proc_addr = nullptr;

template <typename Fn>
Fn resolve_fn(const char* name, bool is_device_fn = false, VkDevice dev = VK_NULL_HANDLE) {
    VkInstance inst = g_last_instance.load(std::memory_order_acquire);
    VkDevice target_dev = (dev != VK_NULL_HANDLE) ? dev : g_last_device.load(std::memory_order_acquire);

    if (is_device_fn && target_dev != VK_NULL_HANDLE) {
        if (!g_pfn_get_device_proc_addr && inst != VK_NULL_HANDLE) {
            g_pfn_get_device_proc_addr = reinterpret_cast<PFN_vkGetDeviceProcAddr>(
                vk_icdGetInstanceProcAddr(inst, "vkGetDeviceProcAddr"));
        }
        if (g_pfn_get_device_proc_addr) {
            if (auto fn = reinterpret_cast<Fn>(g_pfn_get_device_proc_addr(target_dev, name))) {
                return fn;
            }
        }
    }

    if (inst != VK_NULL_HANDLE) {
        if (!g_pfn_get_instance_proc_addr) {
            g_pfn_get_instance_proc_addr = reinterpret_cast<PFN_vkGetInstanceProcAddr>(
                vk_icdGetInstanceProcAddr(inst, "vkGetInstanceProcAddr"));
        }
        if (g_pfn_get_instance_proc_addr) {
            if (auto fn = reinterpret_cast<Fn>(g_pfn_get_instance_proc_addr(inst, name))) {
                return fn;
            }
        }
    }

    return reinterpret_cast<Fn>(vk_icdGetInstanceProcAddr(inst, name));
}

template <typename Fn>
Fn get_cached(std::atomic<uintptr_t>& slot, const char* name, bool is_device_fn = false, VkDevice dev = VK_NULL_HANDLE) {
    uintptr_t raw = slot.load(std::memory_order_acquire);
    if (!raw) {
        Fn resolved = resolve_fn<Fn>(name, is_device_fn, dev);
        raw = reinterpret_cast<uintptr_t>(resolved);
        slot.store(raw, std::memory_order_release);
    }
    return reinterpret_cast<Fn>(raw);
}

} // namespace

extern "C" VKAPI_ATTR VkResult VKAPI_CALL vkCreateInstance(
    const VkInstanceCreateInfo* pCreateInfo,
    const VkAllocationCallbacks* pAllocator,
    VkInstance* pInstance) {
    static std::atomic<uintptr_t> s_fn{0};
    auto fn = get_cached<PFN_vkCreateInstance>(s_fn, "vkCreateInstance", false);
    VkResult res = fn(pCreateInfo, pAllocator, pInstance);
    if (res == VK_SUCCESS && pInstance && *pInstance != VK_NULL_HANDLE) {
        g_last_instance.store(*pInstance, std::memory_order_release);
    }
    return res;
}

extern "C" VKAPI_ATTR void VKAPI_CALL vkDestroyInstance(
    VkInstance instance,
    const VkAllocationCallbacks* pAllocator) {
    static std::atomic<uintptr_t> s_fn{0};
    auto fn = get_cached<PFN_vkDestroyInstance>(s_fn, "vkDestroyInstance", false);
    if (fn) {
        fn(instance, pAllocator);
    }
    if (g_last_instance.load(std::memory_order_acquire) == instance) {
        g_last_instance.store(VK_NULL_HANDLE, std::memory_order_release);
    }
}

extern "C" VKAPI_ATTR VkResult VKAPI_CALL vkEnumeratePhysicalDevices(
    VkInstance instance,
    uint32_t* pPhysicalDeviceCount,
    VkPhysicalDevice* pPhysicalDevices) {
    if (instance != VK_NULL_HANDLE) {
        g_last_instance.store(instance, std::memory_order_release);
    }
    static std::atomic<uintptr_t> s_fn{0};
    auto fn = get_cached<PFN_vkEnumeratePhysicalDevices>(s_fn, "vkEnumeratePhysicalDevices", false);
    return fn(instance, pPhysicalDeviceCount, pPhysicalDevices);
}

extern "C" VKAPI_ATTR void VKAPI_CALL vkGetPhysicalDeviceProperties(
    VkPhysicalDevice physicalDevice,
    VkPhysicalDeviceProperties* pProperties) {
    static std::atomic<uintptr_t> s_fn{0};
    auto fn = get_cached<PFN_vkGetPhysicalDeviceProperties>(s_fn, "vkGetPhysicalDeviceProperties", false);
    fn(physicalDevice, pProperties);
}

extern "C" VKAPI_ATTR void VKAPI_CALL vkGetPhysicalDeviceMemoryProperties(
    VkPhysicalDevice physicalDevice,
    VkPhysicalDeviceMemoryProperties* pMemoryProperties) {
    static std::atomic<uintptr_t> s_fn{0};
    auto fn = get_cached<PFN_vkGetPhysicalDeviceMemoryProperties>(s_fn, "vkGetPhysicalDeviceMemoryProperties", false);
    fn(physicalDevice, pMemoryProperties);
}

extern "C" VKAPI_ATTR void VKAPI_CALL vkGetPhysicalDeviceQueueFamilyProperties(
    VkPhysicalDevice physicalDevice,
    uint32_t* pQueueFamilyPropertyCount,
    VkQueueFamilyProperties* pQueueFamilyProperties) {
    static std::atomic<uintptr_t> s_fn{0};
    auto fn = get_cached<PFN_vkGetPhysicalDeviceQueueFamilyProperties>(s_fn, "vkGetPhysicalDeviceQueueFamilyProperties", false);
    fn(physicalDevice, pQueueFamilyPropertyCount, pQueueFamilyProperties);
}

extern "C" VKAPI_ATTR VkResult VKAPI_CALL vkGetPhysicalDeviceSurfaceSupportKHR(
    VkPhysicalDevice physicalDevice,
    uint32_t queueFamilyIndex,
    VkSurfaceKHR surface,
    VkBool32* pSupported) {
    static std::atomic<uintptr_t> s_fn{0};
    auto fn = get_cached<PFN_vkGetPhysicalDeviceSurfaceSupportKHR>(s_fn, "vkGetPhysicalDeviceSurfaceSupportKHR", false);
    return fn(physicalDevice, queueFamilyIndex, surface, pSupported);
}

extern "C" VKAPI_ATTR VkResult VKAPI_CALL vkGetPhysicalDeviceSurfaceCapabilitiesKHR(
    VkPhysicalDevice physicalDevice,
    VkSurfaceKHR surface,
    VkSurfaceCapabilitiesKHR* pSurfaceCapabilities) {
    static std::atomic<uintptr_t> s_fn{0};
    auto fn = get_cached<PFN_vkGetPhysicalDeviceSurfaceCapabilitiesKHR>(s_fn, "vkGetPhysicalDeviceSurfaceCapabilitiesKHR", false);
    return fn(physicalDevice, surface, pSurfaceCapabilities);
}

extern "C" VKAPI_ATTR VkResult VKAPI_CALL vkGetPhysicalDeviceSurfaceFormatsKHR(
    VkPhysicalDevice physicalDevice,
    VkSurfaceKHR surface,
    uint32_t* pSurfaceFormatCount,
    VkSurfaceFormatKHR* pSurfaceFormats) {
    static std::atomic<uintptr_t> s_fn{0};
    auto fn = get_cached<PFN_vkGetPhysicalDeviceSurfaceFormatsKHR>(s_fn, "vkGetPhysicalDeviceSurfaceFormatsKHR", false);
    return fn(physicalDevice, surface, pSurfaceFormatCount, pSurfaceFormats);
}

extern "C" VKAPI_ATTR VkResult VKAPI_CALL vkGetPhysicalDeviceSurfacePresentModesKHR(
    VkPhysicalDevice physicalDevice,
    VkSurfaceKHR surface,
    uint32_t* pPresentModeCount,
    VkPresentModeKHR* pPresentModes) {
    static std::atomic<uintptr_t> s_fn{0};
    auto fn = get_cached<PFN_vkGetPhysicalDeviceSurfacePresentModesKHR>(s_fn, "vkGetPhysicalDeviceSurfacePresentModesKHR", false);
    return fn(physicalDevice, surface, pPresentModeCount, pPresentModes);
}

extern "C" VKAPI_ATTR void VKAPI_CALL vkDestroySurfaceKHR(
    VkInstance instance,
    VkSurfaceKHR surface,
    const VkAllocationCallbacks* pAllocator) {
    static std::atomic<uintptr_t> s_fn{0};
    auto fn = get_cached<PFN_vkDestroySurfaceKHR>(s_fn, "vkDestroySurfaceKHR", false);
    if (fn) {
        fn(instance, surface, pAllocator);
    }
}

extern "C" VKAPI_ATTR VkResult VKAPI_CALL vkCreateDevice(
    VkPhysicalDevice physicalDevice,
    const VkDeviceCreateInfo* pCreateInfo,
    const VkAllocationCallbacks* pAllocator,
    VkDevice* pDevice) {
    static std::atomic<uintptr_t> s_fn{0};
    auto fn = get_cached<PFN_vkCreateDevice>(s_fn, "vkCreateDevice", false);
    VkResult res = fn(physicalDevice, pCreateInfo, pAllocator, pDevice);
    if (res == VK_SUCCESS && pDevice && *pDevice != VK_NULL_HANDLE) {
        g_last_device.store(*pDevice, std::memory_order_release);
    }
    return res;
}

extern "C" VKAPI_ATTR void VKAPI_CALL vkDestroyDevice(
    VkDevice device,
    const VkAllocationCallbacks* pAllocator) {
    static std::atomic<uintptr_t> s_fn{0};
    auto fn = get_cached<PFN_vkDestroyDevice>(s_fn, "vkDestroyDevice", true, device);
    if (fn) {
        fn(device, pAllocator);
    }
    if (g_last_device.load(std::memory_order_acquire) == device) {
        g_last_device.store(VK_NULL_HANDLE, std::memory_order_release);
    }
}

extern "C" VKAPI_ATTR void VKAPI_CALL vkGetDeviceQueue(
    VkDevice device,
    uint32_t queueFamilyIndex,
    uint32_t queueIndex,
    VkQueue* pQueue) {
    if (device != VK_NULL_HANDLE) {
        g_last_device.store(device, std::memory_order_release);
    }
    static std::atomic<uintptr_t> s_fn{0};
    auto fn = get_cached<PFN_vkGetDeviceQueue>(s_fn, "vkGetDeviceQueue", true, device);
    fn(device, queueFamilyIndex, queueIndex, pQueue);
}

extern "C" VKAPI_ATTR VkResult VKAPI_CALL vkDeviceWaitIdle(VkDevice device) {
    static std::atomic<uintptr_t> s_fn{0};
    auto fn = get_cached<PFN_vkDeviceWaitIdle>(s_fn, "vkDeviceWaitIdle", true, device);
    return fn(device);
}

extern "C" VKAPI_ATTR VkResult VKAPI_CALL vkCreateBuffer(
    VkDevice device,
    const VkBufferCreateInfo* pCreateInfo,
    const VkAllocationCallbacks* pAllocator,
    VkBuffer* pBuffer) {
    static std::atomic<uintptr_t> s_fn{0};
    auto fn = get_cached<PFN_vkCreateBuffer>(s_fn, "vkCreateBuffer", true, device);
    return fn(device, pCreateInfo, pAllocator, pBuffer);
}

extern "C" VKAPI_ATTR void VKAPI_CALL vkDestroyBuffer(
    VkDevice device,
    VkBuffer buffer,
    const VkAllocationCallbacks* pAllocator) {
    static std::atomic<uintptr_t> s_fn{0};
    auto fn = get_cached<PFN_vkDestroyBuffer>(s_fn, "vkDestroyBuffer", true, device);
    fn(device, buffer, pAllocator);
}

extern "C" VKAPI_ATTR void VKAPI_CALL vkGetBufferMemoryRequirements(
    VkDevice device,
    VkBuffer buffer,
    VkMemoryRequirements* pMemoryRequirements) {
    static std::atomic<uintptr_t> s_fn{0};
    auto fn = get_cached<PFN_vkGetBufferMemoryRequirements>(s_fn, "vkGetBufferMemoryRequirements", true, device);
    fn(device, buffer, pMemoryRequirements);
}

extern "C" VKAPI_ATTR VkResult VKAPI_CALL vkAllocateMemory(
    VkDevice device,
    const VkMemoryAllocateInfo* pAllocateInfo,
    const VkAllocationCallbacks* pAllocator,
    VkDeviceMemory* pMemory) {
    static std::atomic<uintptr_t> s_fn{0};
    auto fn = get_cached<PFN_vkAllocateMemory>(s_fn, "vkAllocateMemory", true, device);
    return fn(device, pAllocateInfo, pAllocator, pMemory);
}

extern "C" VKAPI_ATTR void VKAPI_CALL vkFreeMemory(
    VkDevice device,
    VkDeviceMemory memory,
    const VkAllocationCallbacks* pAllocator) {
    static std::atomic<uintptr_t> s_fn{0};
    auto fn = get_cached<PFN_vkFreeMemory>(s_fn, "vkFreeMemory", true, device);
    fn(device, memory, pAllocator);
}

extern "C" VKAPI_ATTR VkResult VKAPI_CALL vkBindBufferMemory(
    VkDevice device,
    VkBuffer buffer,
    VkDeviceMemory memory,
    VkDeviceSize memoryOffset) {
    static std::atomic<uintptr_t> s_fn{0};
    auto fn = get_cached<PFN_vkBindBufferMemory>(s_fn, "vkBindBufferMemory", true, device);
    return fn(device, buffer, memory, memoryOffset);
}

extern "C" VKAPI_ATTR VkResult VKAPI_CALL vkMapMemory(
    VkDevice device,
    VkDeviceMemory memory,
    VkDeviceSize offset,
    VkDeviceSize size,
    VkMemoryMapFlags flags,
    void** ppData) {
    static std::atomic<uintptr_t> s_fn{0};
    auto fn = get_cached<PFN_vkMapMemory>(s_fn, "vkMapMemory", true, device);
    return fn(device, memory, offset, size, flags, ppData);
}

extern "C" VKAPI_ATTR void VKAPI_CALL vkUnmapMemory(
    VkDevice device,
    VkDeviceMemory memory) {
    static std::atomic<uintptr_t> s_fn{0};
    auto fn = get_cached<PFN_vkUnmapMemory>(s_fn, "vkUnmapMemory", true, device);
    fn(device, memory);
}

extern "C" VKAPI_ATTR VkResult VKAPI_CALL vkCreateImage(
    VkDevice device,
    const VkImageCreateInfo* pCreateInfo,
    const VkAllocationCallbacks* pAllocator,
    VkImage* pImage) {
    static std::atomic<uintptr_t> s_fn{0};
    auto fn = get_cached<PFN_vkCreateImage>(s_fn, "vkCreateImage", true, device);
    return fn(device, pCreateInfo, pAllocator, pImage);
}

extern "C" VKAPI_ATTR void VKAPI_CALL vkDestroyImage(
    VkDevice device,
    VkImage image,
    const VkAllocationCallbacks* pAllocator) {
    static std::atomic<uintptr_t> s_fn{0};
    auto fn = get_cached<PFN_vkDestroyImage>(s_fn, "vkDestroyImage", true, device);
    fn(device, image, pAllocator);
}

extern "C" VKAPI_ATTR void VKAPI_CALL vkGetImageMemoryRequirements(
    VkDevice device,
    VkImage image,
    VkMemoryRequirements* pMemoryRequirements) {
    static std::atomic<uintptr_t> s_fn{0};
    auto fn = get_cached<PFN_vkGetImageMemoryRequirements>(s_fn, "vkGetImageMemoryRequirements", true, device);
    fn(device, image, pMemoryRequirements);
}

extern "C" VKAPI_ATTR VkResult VKAPI_CALL vkBindImageMemory(
    VkDevice device,
    VkImage image,
    VkDeviceMemory memory,
    VkDeviceSize memoryOffset) {
    static std::atomic<uintptr_t> s_fn{0};
    auto fn = get_cached<PFN_vkBindImageMemory>(s_fn, "vkBindImageMemory", true, device);
    return fn(device, image, memory, memoryOffset);
}

extern "C" VKAPI_ATTR void VKAPI_CALL vkGetImageSubresourceLayout(
    VkDevice device,
    VkImage image,
    const VkImageSubresource* pSubresource,
    VkSubresourceLayout* pLayout) {
    static std::atomic<uintptr_t> s_fn{0};
    auto fn = get_cached<PFN_vkGetImageSubresourceLayout>(s_fn, "vkGetImageSubresourceLayout", true, device);
    fn(device, image, pSubresource, pLayout);
}

extern "C" VKAPI_ATTR VkResult VKAPI_CALL vkCreateImageView(
    VkDevice device,
    const VkImageViewCreateInfo* pViewCreateInfo,
    const VkAllocationCallbacks* pAllocator,
    VkImageView* pView) {
    static std::atomic<uintptr_t> s_fn{0};
    auto fn = get_cached<PFN_vkCreateImageView>(s_fn, "vkCreateImageView", true, device);
    return fn(device, pViewCreateInfo, pAllocator, pView);
}

extern "C" VKAPI_ATTR void VKAPI_CALL vkDestroyImageView(
    VkDevice device,
    VkImageView imageView,
    const VkAllocationCallbacks* pAllocator) {
    static std::atomic<uintptr_t> s_fn{0};
    auto fn = get_cached<PFN_vkDestroyImageView>(s_fn, "vkDestroyImageView", true, device);
    fn(device, imageView, pAllocator);
}

extern "C" VKAPI_ATTR VkResult VKAPI_CALL vkCreateSampler(
    VkDevice device,
    const VkSamplerCreateInfo* pCreateInfo,
    const VkAllocationCallbacks* pAllocator,
    VkSampler* pSampler) {
    static std::atomic<uintptr_t> s_fn{0};
    auto fn = get_cached<PFN_vkCreateSampler>(s_fn, "vkCreateSampler", true, device);
    return fn(device, pCreateInfo, pAllocator, pSampler);
}

extern "C" VKAPI_ATTR void VKAPI_CALL vkDestroySampler(
    VkDevice device,
    VkSampler sampler,
    const VkAllocationCallbacks* pAllocator) {
    static std::atomic<uintptr_t> s_fn{0};
    auto fn = get_cached<PFN_vkDestroySampler>(s_fn, "vkDestroySampler", true, device);
    fn(device, sampler, pAllocator);
}

extern "C" VKAPI_ATTR VkResult VKAPI_CALL vkCreateFramebuffer(
    VkDevice device,
    const VkFramebufferCreateInfo* pCreateInfo,
    const VkAllocationCallbacks* pAllocator,
    VkFramebuffer* pFramebuffer) {
    static std::atomic<uintptr_t> s_fn{0};
    auto fn = get_cached<PFN_vkCreateFramebuffer>(s_fn, "vkCreateFramebuffer", true, device);
    return fn(device, pCreateInfo, pAllocator, pFramebuffer);
}

extern "C" VKAPI_ATTR void VKAPI_CALL vkDestroyFramebuffer(
    VkDevice device,
    VkFramebuffer framebuffer,
    const VkAllocationCallbacks* pAllocator) {
    static std::atomic<uintptr_t> s_fn{0};
    auto fn = get_cached<PFN_vkDestroyFramebuffer>(s_fn, "vkDestroyFramebuffer", true, device);
    fn(device, framebuffer, pAllocator);
}

extern "C" VKAPI_ATTR VkResult VKAPI_CALL vkCreateRenderPass(
    VkDevice device,
    const VkRenderPassCreateInfo* pCreateInfo,
    const VkAllocationCallbacks* pAllocator,
    VkRenderPass* pRenderPass) {
    static std::atomic<uintptr_t> s_fn{0};
    auto fn = get_cached<PFN_vkCreateRenderPass>(s_fn, "vkCreateRenderPass", true, device);
    return fn(device, pCreateInfo, pAllocator, pRenderPass);
}

extern "C" VKAPI_ATTR void VKAPI_CALL vkDestroyRenderPass(
    VkDevice device,
    VkRenderPass renderPass,
    const VkAllocationCallbacks* pAllocator) {
    static std::atomic<uintptr_t> s_fn{0};
    auto fn = get_cached<PFN_vkDestroyRenderPass>(s_fn, "vkDestroyRenderPass", true, device);
    fn(device, renderPass, pAllocator);
}

extern "C" VKAPI_ATTR VkResult VKAPI_CALL vkCreateDescriptorSetLayout(
    VkDevice device,
    const VkDescriptorSetLayoutCreateInfo* pCreateInfo,
    const VkAllocationCallbacks* pAllocator,
    VkDescriptorSetLayout* pSetLayout) {
    static std::atomic<uintptr_t> s_fn{0};
    auto fn = get_cached<PFN_vkCreateDescriptorSetLayout>(s_fn, "vkCreateDescriptorSetLayout", true, device);
    return fn(device, pCreateInfo, pAllocator, pSetLayout);
}

extern "C" VKAPI_ATTR void VKAPI_CALL vkDestroyDescriptorSetLayout(
    VkDevice device,
    VkDescriptorSetLayout descriptorSetLayout,
    const VkAllocationCallbacks* pAllocator) {
    static std::atomic<uintptr_t> s_fn{0};
    auto fn = get_cached<PFN_vkDestroyDescriptorSetLayout>(s_fn, "vkDestroyDescriptorSetLayout", true, device);
    fn(device, descriptorSetLayout, pAllocator);
}

extern "C" VKAPI_ATTR VkResult VKAPI_CALL vkCreateDescriptorPool(
    VkDevice device,
    const VkDescriptorPoolCreateInfo* pCreateInfo,
    const VkAllocationCallbacks* pAllocator,
    VkDescriptorPool* pDescriptorPool) {
    static std::atomic<uintptr_t> s_fn{0};
    auto fn = get_cached<PFN_vkCreateDescriptorPool>(s_fn, "vkCreateDescriptorPool", true, device);
    return fn(device, pCreateInfo, pAllocator, pDescriptorPool);
}

extern "C" VKAPI_ATTR void VKAPI_CALL vkDestroyDescriptorPool(
    VkDevice device,
    VkDescriptorPool descriptorPool,
    const VkAllocationCallbacks* pAllocator) {
    static std::atomic<uintptr_t> s_fn{0};
    auto fn = get_cached<PFN_vkDestroyDescriptorPool>(s_fn, "vkDestroyDescriptorPool", true, device);
    fn(device, descriptorPool, pAllocator);
}

extern "C" VKAPI_ATTR VkResult VKAPI_CALL vkAllocateDescriptorSets(
    VkDevice device,
    const VkDescriptorSetAllocateInfo* pAllocateInfo,
    VkDescriptorSet* pDescriptorSets) {
    static std::atomic<uintptr_t> s_fn{0};
    auto fn = get_cached<PFN_vkAllocateDescriptorSets>(s_fn, "vkAllocateDescriptorSets", true, device);
    return fn(device, pAllocateInfo, pDescriptorSets);
}

extern "C" VKAPI_ATTR VkResult VKAPI_CALL vkFreeDescriptorSets(
    VkDevice device,
    VkDescriptorPool descriptorPool,
    uint32_t descriptorSetCount,
    const VkDescriptorSet* pDescriptorSets) {
    static std::atomic<uintptr_t> s_fn{0};
    auto fn = get_cached<PFN_vkFreeDescriptorSets>(s_fn, "vkFreeDescriptorSets", true, device);
    return fn(device, descriptorPool, descriptorSetCount, pDescriptorSets);
}

extern "C" VKAPI_ATTR void VKAPI_CALL vkUpdateDescriptorSets(
    VkDevice device,
    uint32_t descriptorWriteCount,
    const VkWriteDescriptorSet* pDescriptorWrites,
    uint32_t descriptorCopyCount,
    const VkCopyDescriptorSet* pDescriptorCopies) {
    static std::atomic<uintptr_t> s_fn{0};
    auto fn = get_cached<PFN_vkUpdateDescriptorSets>(s_fn, "vkUpdateDescriptorSets", true, device);
    fn(device, descriptorWriteCount, pDescriptorWrites, descriptorCopyCount, pDescriptorCopies);
}

extern "C" VKAPI_ATTR VkResult VKAPI_CALL vkCreatePipelineLayout(
    VkDevice device,
    const VkPipelineLayoutCreateInfo* pCreateInfo,
    const VkAllocationCallbacks* pAllocator,
    VkPipelineLayout* pPipelineLayout) {
    static std::atomic<uintptr_t> s_fn{0};
    auto fn = get_cached<PFN_vkCreatePipelineLayout>(s_fn, "vkCreatePipelineLayout", true, device);
    return fn(device, pCreateInfo, pAllocator, pPipelineLayout);
}

extern "C" VKAPI_ATTR void VKAPI_CALL vkDestroyPipelineLayout(
    VkDevice device,
    VkPipelineLayout pipelineLayout,
    const VkAllocationCallbacks* pAllocator) {
    static std::atomic<uintptr_t> s_fn{0};
    auto fn = get_cached<PFN_vkDestroyPipelineLayout>(s_fn, "vkDestroyPipelineLayout", true, device);
    fn(device, pipelineLayout, pAllocator);
}

extern "C" VKAPI_ATTR VkResult VKAPI_CALL vkCreateShaderModule(
    VkDevice device,
    const VkShaderModuleCreateInfo* pCreateInfo,
    const VkAllocationCallbacks* pAllocator,
    VkShaderModule* pShaderModule) {
    static std::atomic<uintptr_t> s_fn{0};
    auto fn = get_cached<PFN_vkCreateShaderModule>(s_fn, "vkCreateShaderModule", true, device);
    return fn(device, pCreateInfo, pAllocator, pShaderModule);
}

extern "C" VKAPI_ATTR void VKAPI_CALL vkDestroyShaderModule(
    VkDevice device,
    VkShaderModule shaderModule,
    const VkAllocationCallbacks* pAllocator) {
    static std::atomic<uintptr_t> s_fn{0};
    auto fn = get_cached<PFN_vkDestroyShaderModule>(s_fn, "vkDestroyShaderModule", true, device);
    fn(device, shaderModule, pAllocator);
}

extern "C" VKAPI_ATTR VkResult VKAPI_CALL vkCreateGraphicsPipelines(
    VkDevice device,
    VkPipelineCache pipelineCache,
    uint32_t createInfoCount,
    const VkGraphicsPipelineCreateInfo* pCreateInfos,
    const VkAllocationCallbacks* pAllocator,
    VkPipeline* pPipelines) {
    static std::atomic<uintptr_t> s_fn{0};
    auto fn = get_cached<PFN_vkCreateGraphicsPipelines>(s_fn, "vkCreateGraphicsPipelines", true, device);
    return fn(device, pipelineCache, createInfoCount, pCreateInfos, pAllocator, pPipelines);
}

extern "C" VKAPI_ATTR void VKAPI_CALL vkDestroyPipeline(
    VkDevice device,
    VkPipeline pipeline,
    const VkAllocationCallbacks* pAllocator) {
    static std::atomic<uintptr_t> s_fn{0};
    auto fn = get_cached<PFN_vkDestroyPipeline>(s_fn, "vkDestroyPipeline", true, device);
    fn(device, pipeline, pAllocator);
}

extern "C" VKAPI_ATTR VkResult VKAPI_CALL vkCreateCommandPool(
    VkDevice device,
    const VkCommandPoolCreateInfo* pCreateInfo,
    const VkAllocationCallbacks* pAllocator,
    VkCommandPool* pCommandPool) {
    static std::atomic<uintptr_t> s_fn{0};
    auto fn = get_cached<PFN_vkCreateCommandPool>(s_fn, "vkCreateCommandPool", true, device);
    return fn(device, pCreateInfo, pAllocator, pCommandPool);
}

extern "C" VKAPI_ATTR void VKAPI_CALL vkDestroyCommandPool(
    VkDevice device,
    VkCommandPool commandPool,
    const VkAllocationCallbacks* pAllocator) {
    static std::atomic<uintptr_t> s_fn{0};
    auto fn = get_cached<PFN_vkDestroyCommandPool>(s_fn, "vkDestroyCommandPool", true, device);
    fn(device, commandPool, pAllocator);
}

extern "C" VKAPI_ATTR VkResult VKAPI_CALL vkAllocateCommandBuffers(
    VkDevice device,
    const VkCommandBufferAllocateInfo* pAllocateInfo,
    VkCommandBuffer* pCommandBuffers) {
    static std::atomic<uintptr_t> s_fn{0};
    auto fn = get_cached<PFN_vkAllocateCommandBuffers>(s_fn, "vkAllocateCommandBuffers", true, device);
    return fn(device, pAllocateInfo, pCommandBuffers);
}

extern "C" VKAPI_ATTR void VKAPI_CALL vkFreeCommandBuffers(
    VkDevice device,
    VkCommandPool commandPool,
    uint32_t commandBufferCount,
    const VkCommandBuffer* pCommandBuffers) {
    static std::atomic<uintptr_t> s_fn{0};
    auto fn = get_cached<PFN_vkFreeCommandBuffers>(s_fn, "vkFreeCommandBuffers", true, device);
    fn(device, commandPool, commandBufferCount, pCommandBuffers);
}

extern "C" VKAPI_ATTR VkResult VKAPI_CALL vkCreateFence(
    VkDevice device,
    const VkFenceCreateInfo* pCreateInfo,
    const VkAllocationCallbacks* pAllocator,
    VkFence* pFence) {
    static std::atomic<uintptr_t> s_fn{0};
    auto fn = get_cached<PFN_vkCreateFence>(s_fn, "vkCreateFence", true, device);
    return fn(device, pCreateInfo, pAllocator, pFence);
}

extern "C" VKAPI_ATTR void VKAPI_CALL vkDestroyFence(
    VkDevice device,
    VkFence fence,
    const VkAllocationCallbacks* pAllocator) {
    static std::atomic<uintptr_t> s_fn{0};
    auto fn = get_cached<PFN_vkDestroyFence>(s_fn, "vkDestroyFence", true, device);
    fn(device, fence, pAllocator);
}

extern "C" VKAPI_ATTR VkResult VKAPI_CALL vkGetFenceStatus(
    VkDevice device,
    VkFence fence) {
    static std::atomic<uintptr_t> s_fn{0};
    auto fn = get_cached<PFN_vkGetFenceStatus>(s_fn, "vkGetFenceStatus", true, device);
    return fn(device, fence);
}

extern "C" VKAPI_ATTR VkResult VKAPI_CALL vkResetFences(
    VkDevice device,
    uint32_t fenceCount,
    const VkFence* pFences) {
    static std::atomic<uintptr_t> s_fn{0};
    auto fn = get_cached<PFN_vkResetFences>(s_fn, "vkResetFences", true, device);
    return fn(device, fenceCount, pFences);
}

extern "C" VKAPI_ATTR VkResult VKAPI_CALL vkWaitForFences(
    VkDevice device,
    uint32_t fenceCount,
    const VkFence* pFences,
    VkBool32 waitAll,
    uint64_t timeout) {
    static std::atomic<uintptr_t> s_fn{0};
    auto fn = get_cached<PFN_vkWaitForFences>(s_fn, "vkWaitForFences", true, device);
    return fn(device, fenceCount, pFences, waitAll, timeout);
}

extern "C" VKAPI_ATTR VkResult VKAPI_CALL vkCreateSemaphore(
    VkDevice device,
    const VkSemaphoreCreateInfo* pCreateInfo,
    const VkAllocationCallbacks* pAllocator,
    VkSemaphore* pSemaphore) {
    static std::atomic<uintptr_t> s_fn{0};
    auto fn = get_cached<PFN_vkCreateSemaphore>(s_fn, "vkCreateSemaphore", true, device);
    return fn(device, pCreateInfo, pAllocator, pSemaphore);
}

extern "C" VKAPI_ATTR void VKAPI_CALL vkDestroySemaphore(
    VkDevice device,
    VkSemaphore semaphore,
    const VkAllocationCallbacks* pAllocator) {
    static std::atomic<uintptr_t> s_fn{0};
    auto fn = get_cached<PFN_vkDestroySemaphore>(s_fn, "vkDestroySemaphore", true, device);
    fn(device, semaphore, pAllocator);
}

extern "C" VKAPI_ATTR VkResult VKAPI_CALL vkCreateSwapchainKHR(
    VkDevice device,
    const VkSwapchainCreateInfoKHR* pCreateInfo,
    const VkAllocationCallbacks* pAllocator,
    VkSwapchainKHR* pSwapchain) {
    static std::atomic<uintptr_t> s_fn{0};
    auto fn = get_cached<PFN_vkCreateSwapchainKHR>(s_fn, "vkCreateSwapchainKHR", true, device);
    return fn(device, pCreateInfo, pAllocator, pSwapchain);
}

extern "C" VKAPI_ATTR void VKAPI_CALL vkDestroySwapchainKHR(
    VkDevice device,
    VkSwapchainKHR swapchain,
    const VkAllocationCallbacks* pAllocator) {
    static std::atomic<uintptr_t> s_fn{0};
    auto fn = get_cached<PFN_vkDestroySwapchainKHR>(s_fn, "vkDestroySwapchainKHR", true, device);
    fn(device, swapchain, pAllocator);
}

extern "C" VKAPI_ATTR VkResult VKAPI_CALL vkGetSwapchainImagesKHR(
    VkDevice device,
    VkSwapchainKHR swapchain,
    uint32_t* pSwapchainImageCount,
    VkImage* pSwapchainImages) {
    static std::atomic<uintptr_t> s_fn{0};
    auto fn = get_cached<PFN_vkGetSwapchainImagesKHR>(s_fn, "vkGetSwapchainImagesKHR", true, device);
    return fn(device, swapchain, pSwapchainImageCount, pSwapchainImages);
}

extern "C" VKAPI_ATTR VkResult VKAPI_CALL vkAcquireNextImageKHR(
    VkDevice device,
    VkSwapchainKHR swapchain,
    uint64_t timeout,
    VkSemaphore semaphore,
    VkFence fence,
    uint32_t* pImageIndex) {
    static std::atomic<uintptr_t> s_fn{0};
    auto fn = get_cached<PFN_vkAcquireNextImageKHR>(s_fn, "vkAcquireNextImageKHR", true, device);
    return fn(device, swapchain, timeout, semaphore, fence, pImageIndex);
}

extern "C" VKAPI_ATTR VkResult VKAPI_CALL vkQueueSubmit(
    VkQueue queue,
    uint32_t submitCount,
    const VkSubmitInfo* pSubmits,
    VkFence fence) {
    static std::atomic<uintptr_t> s_fn{0};
    auto fn = get_cached<PFN_vkQueueSubmit>(s_fn, "vkQueueSubmit", true);
    return fn(queue, submitCount, pSubmits, fence);
}

extern "C" VKAPI_ATTR VkResult VKAPI_CALL vkQueueWaitIdle(VkQueue queue) {
    static std::atomic<uintptr_t> s_fn{0};
    auto fn = get_cached<PFN_vkQueueWaitIdle>(s_fn, "vkQueueWaitIdle", true);
    return fn(queue);
}

extern "C" VKAPI_ATTR VkResult VKAPI_CALL vkQueuePresentKHR(
    VkQueue queue,
    const VkPresentInfoKHR* pPresentInfo) {
    static std::atomic<uintptr_t> s_fn{0};
    auto fn = get_cached<PFN_vkQueuePresentKHR>(s_fn, "vkQueuePresentKHR", true);
    return fn(queue, pPresentInfo);
}

extern "C" VKAPI_ATTR VkResult VKAPI_CALL vkBeginCommandBuffer(
    VkCommandBuffer commandBuffer,
    const VkCommandBufferBeginInfo* pBeginInfo) {
    static std::atomic<uintptr_t> s_fn{0};
    auto fn = get_cached<PFN_vkBeginCommandBuffer>(s_fn, "vkBeginCommandBuffer", true);
    return fn(commandBuffer, pBeginInfo);
}

extern "C" VKAPI_ATTR VkResult VKAPI_CALL vkEndCommandBuffer(VkCommandBuffer commandBuffer) {
    static std::atomic<uintptr_t> s_fn{0};
    auto fn = get_cached<PFN_vkEndCommandBuffer>(s_fn, "vkEndCommandBuffer", true);
    return fn(commandBuffer);
}

extern "C" VKAPI_ATTR VkResult VKAPI_CALL vkResetCommandBuffer(
    VkCommandBuffer commandBuffer,
    VkCommandBufferResetFlags flags) {
    static std::atomic<uintptr_t> s_fn{0};
    auto fn = get_cached<PFN_vkResetCommandBuffer>(s_fn, "vkResetCommandBuffer", true);
    return fn(commandBuffer, flags);
}

extern "C" VKAPI_ATTR void VKAPI_CALL vkCmdBeginRenderPass(
    VkCommandBuffer commandBuffer,
    const VkRenderPassBeginInfo* pRenderPassBegin,
    VkSubpassContents contents) {
    static std::atomic<uintptr_t> s_fn{0};
    auto fn = get_cached<PFN_vkCmdBeginRenderPass>(s_fn, "vkCmdBeginRenderPass", true);
    fn(commandBuffer, pRenderPassBegin, contents);
}

extern "C" VKAPI_ATTR void VKAPI_CALL vkCmdEndRenderPass(VkCommandBuffer commandBuffer) {
    static std::atomic<uintptr_t> s_fn{0};
    auto fn = get_cached<PFN_vkCmdEndRenderPass>(s_fn, "vkCmdEndRenderPass", true);
    fn(commandBuffer);
}

extern "C" VKAPI_ATTR void VKAPI_CALL vkCmdBindPipeline(
    VkCommandBuffer commandBuffer,
    VkPipelineBindPoint pipelineBindPoint,
    VkPipeline pipeline) {
    static std::atomic<uintptr_t> s_fn{0};
    auto fn = get_cached<PFN_vkCmdBindPipeline>(s_fn, "vkCmdBindPipeline", true);
    fn(commandBuffer, pipelineBindPoint, pipeline);
}

extern "C" VKAPI_ATTR void VKAPI_CALL vkCmdBindVertexBuffers(
    VkCommandBuffer commandBuffer,
    uint32_t firstBinding,
    uint32_t bindingCount,
    const VkBuffer* pBuffers,
    const VkDeviceSize* pOffsets) {
    static std::atomic<uintptr_t> s_fn{0};
    auto fn = get_cached<PFN_vkCmdBindVertexBuffers>(s_fn, "vkCmdBindVertexBuffers", true);
    fn(commandBuffer, firstBinding, bindingCount, pBuffers, pOffsets);
}

extern "C" VKAPI_ATTR void VKAPI_CALL vkCmdBindIndexBuffer(
    VkCommandBuffer commandBuffer,
    VkBuffer buffer,
    VkDeviceSize offset,
    VkIndexType indexType) {
    static std::atomic<uintptr_t> s_fn{0};
    auto fn = get_cached<PFN_vkCmdBindIndexBuffer>(s_fn, "vkCmdBindIndexBuffer", true);
    fn(commandBuffer, buffer, offset, indexType);
}

extern "C" VKAPI_ATTR void VKAPI_CALL vkCmdBindDescriptorSets(
    VkCommandBuffer commandBuffer,
    VkPipelineBindPoint pipelineBindPoint,
    VkPipelineLayout layout,
    uint32_t firstSet,
    uint32_t descriptorSetCount,
    const VkDescriptorSet* pDescriptorSets,
    uint32_t dynamicOffsetCount,
    const uint32_t* pDynamicOffsets) {
    static std::atomic<uintptr_t> s_fn{0};
    auto fn = get_cached<PFN_vkCmdBindDescriptorSets>(s_fn, "vkCmdBindDescriptorSets", true);
    fn(commandBuffer, pipelineBindPoint, layout, firstSet, descriptorSetCount, pDescriptorSets, dynamicOffsetCount, pDynamicOffsets);
}

extern "C" VKAPI_ATTR void VKAPI_CALL vkCmdPushConstants(
    VkCommandBuffer commandBuffer,
    VkPipelineLayout layout,
    VkShaderStageFlags stageFlags,
    uint32_t offset,
    uint32_t size,
    const void* pValues) {
    static std::atomic<uintptr_t> s_fn{0};
    auto fn = get_cached<PFN_vkCmdPushConstants>(s_fn, "vkCmdPushConstants", true);
    fn(commandBuffer, layout, stageFlags, offset, size, pValues);
}

extern "C" VKAPI_ATTR void VKAPI_CALL vkCmdSetViewport(
    VkCommandBuffer commandBuffer,
    uint32_t firstViewport,
    uint32_t viewportCount,
    const VkViewport* pViewports) {
    static std::atomic<uintptr_t> s_fn{0};
    auto fn = get_cached<PFN_vkCmdSetViewport>(s_fn, "vkCmdSetViewport", true);
    fn(commandBuffer, firstViewport, viewportCount, pViewports);
}

extern "C" VKAPI_ATTR void VKAPI_CALL vkCmdSetScissor(
    VkCommandBuffer commandBuffer,
    uint32_t firstScissor,
    uint32_t scissorCount,
    const VkRect2D* pScissors) {
    static std::atomic<uintptr_t> s_fn{0};
    auto fn = get_cached<PFN_vkCmdSetScissor>(s_fn, "vkCmdSetScissor", true);
    fn(commandBuffer, firstScissor, scissorCount, pScissors);
}

extern "C" VKAPI_ATTR void VKAPI_CALL vkCmdDraw(
    VkCommandBuffer commandBuffer,
    uint32_t vertexCount,
    uint32_t instanceCount,
    uint32_t firstVertex,
    uint32_t firstInstance) {
    static std::atomic<uintptr_t> s_fn{0};
    auto fn = get_cached<PFN_vkCmdDraw>(s_fn, "vkCmdDraw", true);
    fn(commandBuffer, vertexCount, instanceCount, firstVertex, firstInstance);
}

extern "C" VKAPI_ATTR void VKAPI_CALL vkCmdDrawIndexed(
    VkCommandBuffer commandBuffer,
    uint32_t indexCount,
    uint32_t instanceCount,
    uint32_t firstIndex,
    int32_t vertexOffset,
    uint32_t firstInstance) {
    static std::atomic<uintptr_t> s_fn{0};
    auto fn = get_cached<PFN_vkCmdDrawIndexed>(s_fn, "vkCmdDrawIndexed", true);
    fn(commandBuffer, indexCount, instanceCount, firstIndex, vertexOffset, firstInstance);
}

extern "C" VKAPI_ATTR void VKAPI_CALL vkCmdCopyBufferToImage(
    VkCommandBuffer commandBuffer,
    VkBuffer srcBuffer,
    VkImage dstImage,
    VkImageLayout dstImageLayout,
    uint32_t regionCount,
    const VkBufferImageCopy* pRegions) {
    static std::atomic<uintptr_t> s_fn{0};
    auto fn = get_cached<PFN_vkCmdCopyBufferToImage>(s_fn, "vkCmdCopyBufferToImage", true);
    fn(commandBuffer, srcBuffer, dstImage, dstImageLayout, regionCount, pRegions);
}

extern "C" VKAPI_ATTR void VKAPI_CALL vkCmdCopyImageToBuffer(
    VkCommandBuffer commandBuffer,
    VkImage srcImage,
    VkImageLayout srcImageLayout,
    VkBuffer dstBuffer,
    uint32_t regionCount,
    const VkBufferImageCopy* pRegions) {
    static std::atomic<uintptr_t> s_fn{0};
    auto fn = get_cached<PFN_vkCmdCopyImageToBuffer>(s_fn, "vkCmdCopyImageToBuffer", true);
    fn(commandBuffer, srcImage, srcImageLayout, dstBuffer, regionCount, pRegions);
}

extern "C" VKAPI_ATTR void VKAPI_CALL vkCmdPipelineBarrier(
    VkCommandBuffer commandBuffer,
    VkPipelineStageFlags srcStageMask,
    VkPipelineStageFlags dstStageMask,
    VkDependencyFlags dependencyFlags,
    uint32_t memoryBarrierCount,
    const VkMemoryBarrier* pMemoryBarriers,
    uint32_t bufferMemoryBarrierCount,
    const VkBufferMemoryBarrier* pBufferMemoryBarriers,
    uint32_t imageMemoryBarrierCount,
    const VkImageMemoryBarrier* pImageMemoryBarriers) {
    static std::atomic<uintptr_t> s_fn{0};
    auto fn = get_cached<PFN_vkCmdPipelineBarrier>(s_fn, "vkCmdPipelineBarrier", true);
    fn(commandBuffer, srcStageMask, dstStageMask, dependencyFlags,
       memoryBarrierCount, pMemoryBarriers,
       bufferMemoryBarrierCount, pBufferMemoryBarriers,
       imageMemoryBarrierCount, pImageMemoryBarriers);
}

#endif
