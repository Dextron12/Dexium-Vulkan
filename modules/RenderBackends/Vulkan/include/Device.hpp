//
// Created by ethan on 10/11/26.
//

#ifndef DEXIUM_DEVICE_HPP
#define DEXIUM_DEVICE_HPP

#include <string>

#include <RenderBackends/Vulkan/include/StructureChain.hpp>


namespace Dexium::Vulkan {

    struct DeviceFeatureStructs {
        VkPhysicalDeviceFeatures2 features{
            .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2
        };

        VkPhysicalDeviceVulkan11Features features1{
            .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_1_FEATURES
        };

        VkPhysicalDeviceVulkan12Features features2{
            .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_2_FEATURES
        };

        VkPhysicalDeviceVulkan13Features features3{
            .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_3_FEATURES
        };

        VkPhysicalDeviceVulkan14Features features4{
            .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_4_FEATURES
        };

        void linkCumulative(const uint32_t& deviceVersion);

    };

    struct QueueFamilyProperties {
        uint32_t qfIndex = 0;

        bool supportsGraphics = false;
        bool supportsCompute = false;
        bool supportsTransfer = false;
        bool supportsPresentation = false;

        QueueFamilyProperties();
    };

    class DeviceQueueFamilies {
    public:
        DeviceQueueFamilies(VkPhysicalDevice pDevice);

        uint32_t qfCount = 0; // Number of queue families present on the device

        std::vector<VkQueueFamilyProperties> queueFamilies;

        bool qfSupportsGraphics = false; // At least ONE qf supports a graphics queue
    };




    class PhysicalDevice {
    public:
        PhysicalDevice(VkPhysicalDevice pDevice);

        // Device Properties
        VkPhysicalDeviceProperties properties;

        // Vulkan physical device driver versioning
        uint32_t deviceVersion = 0;

        // Returns a vector of UNSUPPORTED, requested extensions. If a extensions IS supported, it will not be returned instead added to the internal extensions vector to be enabled at logical device creation
        std::vector<std::string> checkAndEnableExtensions(const std::vector<std::string>& extensions);

        // Returns a DeviceFeatureStructs(VkPhysicalDeviceFeatures2 -> VkPhysicalDeviceVulkan14Features) of unsupported features
        DeviceFeatureStructs checkAndEnableFeatures(const DeviceFeatureStructs& features);

        // VkPhysicalDevice Getter
        VkPhysicalDevice get() { return m_device; } // Trivally copyable
    private:
        VkPhysicalDevice m_device;

        std::vector<VkExtensionProperties> deviceExtensions; // Available device extensions
        std::vector<const char*> supportedDeviceExtensions; // Requested extensioons that have been verified. This vec is sued at logical device creation

        // Device features
        DeviceFeatureStructs deviceFeatures; // Feateures that are supported by the device
        DeviceFeatureStructs supportedDeviceFeatures; // Requested features that have been validated and ready to be enabled at logical device creation
    };
}

#endif //DEXIUM_DEVICE_HPP
