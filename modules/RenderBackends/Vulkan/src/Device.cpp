//
// Created by ethan on 10/11/26.
//


#include <RenderBackends/Vulkan/include/Device.hpp>

#include <string>
#include <ranges>
#include <algorithm>

namespace Dexium::Vulkan {

    void DeviceFeatureStructs::linkCumulative(const uint32_t& deviceVersion) {

        // Safely keep track of the pNext pointer and modifications
        void** next = &features.pNext;

        // Vk11
        if (deviceVersion >= VK_MAKE_API_VERSION(0,1, 1, 0)) {
            *next = &features1;
            next = &features1.pNext;
        }

        // Vk12
        if (deviceVersion >= VK_MAKE_API_VERSION(0,1,2,0)) {
            *next = &features2;
            next = &features2.pNext;
        }

        // Vk13
        if (deviceVersion >= VK_API_VERSION_1_3) {
            *next = &features3;
            next = &features3.pNext;
        }

        // Vk14
        if (deviceVersion >= VK_API_VERSION_1_4) {
            *next = &features4;
            next = &features4.pNext;
        }

        // Terminate the chain
        *next = nullptr;
    }


    DeviceQueueFamilies::DeviceQueueFamilies(VkPhysicalDevice pDevice) {

    }

    PhysicalDevice::PhysicalDevice(VkPhysicalDevice pDevice) : properties({}), m_device(pDevice) {
        // Query properties
        properties = VkPhysicalDeviceProperties{};
        vkGetPhysicalDeviceProperties(pDevice, &properties);

        // Query supported device extensions
        uint32_t extCount = 0;
        vkEnumerateDeviceExtensionProperties(pDevice, nullptr, &extCount, nullptr);
        // Resize vec to fit queried extensions
        deviceExtensions.resize(extCount);
        vkEnumerateDeviceExtensionProperties(pDevice, nullptr, &extCount, deviceExtensions.data());

        // Check API version
        deviceVersion = properties.apiVersion;

        // Link supported features & query
        deviceFeatures.linkCumulative(deviceVersion);
        vkGetPhysicalDeviceFeatures2(pDevice, &deviceFeatures.features);
    }

    std::vector<std::string> PhysicalDevice::checkAndEnableExtensions(const std::vector<std::string>& extensions) {
        std::vector<std::string> unsupportedEXT;

        // Iterate over the supplied extensions
        std::ranges::for_each(extensions, [&](const std::string& extensionName)
        {
            const bool unsupported = std::ranges::none_of(deviceExtensions, [&](const VkExtensionProperties& property)
            {
                return extensionName == property.extensionName;
            });

            if (unsupported) {
                unsupportedEXT.emplace_back(extensionName);
            } else {
                // EXT supported, add it to the supported vec for enabling at logical device creation
                supportedDeviceExtensions.emplace_back(extensionName.c_str());
            }
        });

        // Return resultant output(Failed extensions)
        return unsupportedEXT;
    }

    DeviceFeatureStructs PhysicalDevice::checkAndEnableFeatures(const DeviceFeatureStructs& features) {
        // SupportedFeatures (this->deviceFeatures) is linked in qeuried at ctor

        DeviceFeatureStructs unsupportedFeatures;

        // For each struct, compareStructures, each memebr that is NOT supported is recorded
        if (deviceVersion >= VK_API_VERSION_1_0) {
            // Compare Features2(VkPhysicalDeviceFeatures2)

        }
    }
}
