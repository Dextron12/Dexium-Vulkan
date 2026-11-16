//
// Created by ethan on 31/10/26.
//

#ifndef DEXIUM_ENGINEREQUIREMENTS_HPP
#define DEXIUM_ENGINEREQUIREMENTS_HPP

// This header provides hard-coded minimum enigne requirements that MUST be supported
// for the engine to be able to operate as intended.

// A future plan of this file, is to intergate some sort of meta-data parser that
// would interpret these requirements from a JSON/XML/YAML file at startup.
// This would reduce the need to re-compile the runtime when the engine requirements change

// This also, while nto encouraged, allows the end-user to directly modify the minimum engine requirements, if needed.
// However, this should almsot never be needed, except for edge-case testing.

#include <RenderBackends/Vulkan/include/StructureChain.hpp>

namespace Dexium::Vulkan::Requirements {

    struct VkDeviceFeatureStructures {
        VkPhysicalDeviceFeatures2 features
        {.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2};                 // Vulkan 1.0 Feature set
        VkPhysicalDeviceVulkan11Features features1
        {.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_1_FEATURES};         // Vulkan 1.1 Feature set
        VkPhysicalDeviceVulkan12Features features2
        {.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_2_FEATURES};         // Vulkan 1.2 Feature set
        VkPhysicalDeviceVulkan13Features features3
        {.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_3_FEATURES};         // Vulkan 1.3 Feature set
        VkPhysicalDeviceVulkan14Features features4
        {.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_4_FEATURES};         // Vulkan 1.4 Feature set

        VkDeviceFeatureStructures()
            : features({}), features1({}), features2({}), features3({}), features4({}) {}
    };

    inline const VkDeviceFeatureStructures Engine_DeviceFeatureRequirements = []
    {
        VkDeviceFeatureStructures req{};

        // Enable Vk11 shaderDrawParameters: Allowing:
        // - # critical GPU-side variables to help identify properties of the current draw command:
        // https://docs.vulkan.org/refpages/latest/refpages/source/VkPhysicalDeviceShaderDrawParametersFeatures.html

        req.features1.shaderDrawParameters = true;

        // Enable Vk13 DynamicRendering (Supported in Vk12, using the extension)
        req.features3.dynamicRendering = true;

        return req;
    }();


    /*
    using VkDeviceFeatureSet = StructureChain<
        VkPhysicalDeviceFeatures2,
        VkPhysicalDeviceVulkan11Features,
        VkPhysicalDeviceVulkan12Features,
        VkPhysicalDeviceVulkan13Features,
        VkPhysicalDeviceVulkan14Features
    >;

    inline constexpr VkDeviceFeatureSet DeviceFeatures = []
    {
        VkDeviceFeatureSet featureSet;

        // Enable Vk11::shaderDrawParameters
        featureSet.get<VkPhysicalDeviceVulkan11Features>()->shaderDrawParameters = true;

        // Allows three critical GPU-side variables to help identify properties of the current draw command:
        // https://docs.vulkan.org/refpages/latest/refpages/source/VkPhysicalDeviceShaderDrawParametersFeatures.html

        // Enable Vk13 DynamicRendering
        featureSet.get<VkPhysicalDeviceVulkan13Features>()->dynamicRendering = true;

        // return the completed structure
        return featureSet;
    }();

    inline const std::vector<const char*> DeviceExtensions = {
        VK_KHR_SWAPCHAIN_EXTENSION_NAME
        VK_KHR_SYNCHRONIZATION_2_EXTENSION_NAME
    };

    */

}

#endif //DEXIUM_ENGINEREQUIREMENTS_HPP
