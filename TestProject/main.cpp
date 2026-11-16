#ifdef DX_PLATFORM_GLFW
#include <Platforms/GLFW/include/GLFWLoader.hpp>
#include <Platforms/GLFW/include/GLFWindow.hpp>
#endif

#ifdef DX_RM_VULKAN
#include <RenderBackends/Vulkan/include/Instance.hpp>
#include <RenderBackends/Vulkan/include/Device.hpp>
#endif

#include <core/ApplicationInfo.hpp>
#include <core/VersionControl.hpp>

#include <util/Logger.hpp>

#include <fmt/base.h>
#include <fmt/format.h>

#include "RenderBackends/Vulkan/include/StructureChain.hpp"


#include <RenderBackends/Vulkan/include/DynamicStructureChain.hpp>

int main() {
    auto& services = Dexium::Core::serviceLocator;
    services.add<Logger>();
    // Connect a new Stderr sink
    services.get<Logger>().connectSink(std::make_unique<StderrSink>());

    GLFWLoader glfwLoader;
    glfwLoader.load();

    if (!glfwLoader.isLoaded()) {
        // GLFW is a C API!!
        const char* err = nullptr;
        glfwGetError(&err);
        TraceLog(LogLevel::FATAL, "GLFW failed to initialise!\nStatus: {}", err);
        return EXIT_FAILURE; // TODO: Remove Failsafe exit from main fn, TraceLog(FATAL) should handle App shutdown
    }

    Dexium::Platform::GLFW::Window window(glfwLoader, "Dexium Application", 820, 720);

    Dexium::Vulkan::ApplicationInfo appInfo(window, Dexium::Core::VersionControl{0,22,0}.makeVersion());

    // Create a Vk Instance
    Dexium::Vulkan::Instance instance(appInfo);

    // Enable extensions
    const auto& res = instance.enableExtensions(Dexium::Platform::GLFW::QueryVulkanInstanceExtensions());
    if (res.noFailedEXT > 0) {
        for (const auto& ext : res.unsupportedEXT) {
            TraceLog(LogLevel::WARN, "Vk Driver does not support the extension '{}'!", ext);
            // TODO: Ensure that engine required extensions are supported or abort.
            // Since this is directly quering the required WSI instance extensions for the platform,
            // to ensure a Vk surface can be created and rendered using the platform WSI, so if a unsupported extension is present,
            // it should be treated as an application error and execution cannot continue
        }
    }

    // Setup the Vk valdiation layer & debugger
    const auto& uLayers = instance.enableValidationLayers({"VK_LAYER_KHRONOS_validation"});
    if (!uLayers.empty()) {
        TraceLog(LogLevel::WARN, "Failed to enable default KHR validation layer");
        // TODO: Again, failure of valdiation enabliong should be treated as an application error
        // in the case of a debug build, or the explcit enable_validation CMAKE_FLAG is enabled
    }

    // Create instance
    if (!instance.createInstance()) {
        TraceLog(LogLevel::FATAL, "Failed to create a VkInstance!");
        return EXIT_FAILURE;
    }

    uint32_t pDeviceCount = 0;
    std::vector<VkPhysicalDevice> pDevices;
    vkEnumeratePhysicalDevices(instance.get(), &pDeviceCount, nullptr);
    pDevices.resize(pDeviceCount);
    vkEnumeratePhysicalDevices(instance.get(), &pDeviceCount, pDevices.data());

    VkPhysicalDevice physicalDevice = pDevices[0];
    Dexium::Vulkan::PhysicalDevice pDevice(physicalDevice);

    // Check requested extensions are supported:
    const auto& extRes = pDevice.checkAndEnableExtensions({VK_KHR_SWAPCHAIN_EXTENSION_NAME, VK_KHR_SYNCHRONIZATION_2_EXTENSION_NAME});
    if (!extRes.empty()) {
        for (const auto& unsupportedEXT : extRes) {
            TraceLog(LogLevel::WARN, "Device does not support requested extension '{}'", unsupportedEXT);
        }
    }

    using featureStructs = Dexium::Vulkan::DeviceFeatureStructs;

    featureStructs supported;
    featureStructs requested;

    featureStructs unsupportedFeatureSet;

    // Query supported:
    supported.linkCumulative(pDevice.deviceVersion);
    vkGetPhysicalDeviceFeatures2(pDevice.get(), &supported.features);

    // Simulated Test: robustBufferAccess
    supported.features.features.robustBufferAccess = false;
    requested.features.features.robustBufferAccess = true;

    // Check that each link(internal feature structure) supports the requested
    forEachMemberPair(supported.features.features, requested.features.features, [&unsupportedFeatureSet](const auto& member, auto supportedValue, auto requestedValue)
    {
        if (requestedValue && !supportedValue) {
            member.get(unsupportedFeatureSet.features.features) |= requestedValue;
        }
    });

    forEachMember(unsupportedFeatureSet.features.features, [](const char* name, auto& value)
    {
        if (value) {
            fmt::print(stderr, "Requested feature VkPhysicalDeviceFeatures::{} is not supported by the device\n", name);
        }
    });
}

/*
int main() {

    auto& services = Dexium::Core::serviceLocator;
    services.add<Logger>();
    services.get<Logger>().connectSink((std::make_unique<StderrSink>()));

    GLFWLoader glfwLoader;
    glfwLoader.load();

    if (!glfwLoader.isLoaded()) {
        const char* err = nullptr;
        glfwGetError(&err);
        TraceLog(LogLevel::FATAL, "GLFW failed to initialise!\nStatus: {}", err);
        return EXIT_FAILURE;
    }

    Dexium::Platform::GLFW::Window window(glfwLoader, "Dx Test Project", 1080, 720);

    Dexium::Vulkan::ApplicationInfo appInfo(window, Dexium::Core::VersionControl{0,0,0}.makeVersion());

    Dexium::Vulkan::Instance instance(appInfo);

    const auto& res = instance.enableExtensions(Dexium::Platform::GLFW::QueryVulkanInstanceExtensions());
    if (res.noFailedEXT > 0) {
        for (const auto& ext : res.unsupportedEXT) {
            TraceLog(LogLevel::ERROR, "No support for extension '{}'", ext);
        }
    }

    // Setup the VK validation layer & debugger
    const auto& uLayers = instance.enableValidationLayers({"VK_LAYER_KHRONOS_validation"});
    if (!uLayers.empty()) {
        for (const auto& layer : uLayers) {
            TraceLog(LogLevel::FATAL, "Vk driver does not support the requested validation layer: '{}'", layer);
        }
        return EXIT_FAILURE;
    }

    // Create instance
    if (!instance.createInstance()) {
        TraceLog(LogLevel::FATAL, "Failed to create a VkInstance. Aborting...)");
        return EXIT_FAILURE;
    }

    // Set up a VkSurface for the window
    auto surface = instance.createWindowSurface(window.getWindow());
    if (surface == nullptr) {
        TraceLog(LogLevel::FATAL, "Failed to create a window surface!");
        return EXIT_FAILURE;
    }

    const auto& deviceList = instance.enumeratePhysicalDevices();

    // Skip device selection criteria, if ONLY one device found, must still pass engine min requirements
    auto pDev = Dexium::Vulkan::PhysicalDevice(nullptr);
    if (deviceList.size() > 1) {
        TraceLog(LogLevel::WARN, "No device selection process implemented yet. Cannot automatically deduce device selection");
        return EXIT_FAILURE;
    } else if (deviceList.size() == 1) {
        pDev = Dexium::Vulkan::PhysicalDevice(deviceList[0]);
    }

    // Check device extension support:
    std::vector<const char*> deviceEXT = {VK_KHR_SWAPCHAIN_EXTENSION_NAME, VK_KHR_SYNCHRONIZATION_2_EXTENSION_NAME};

    const auto& deviceEXTSupport = pDev.checkExtensionSupport(deviceEXT);
    if (deviceEXTSupport.noFailedEXT > 0) {
        for (const auto& ext : deviceEXTSupport.unsupportedEXT) {
            TraceLog(LogLevel::ERROR, "Selected device does not support the extension '{}'", ext);
        }
    }

    auto qf = pDev.getDefaultQueueFamily(surface);
    auto queueInfo = qf.createQueueInfo();

    Dexium::Vulkan::StructureChain<VkPhysicalDeviceFeatures2, VkPhysicalDeviceVulkan11Features, VkPhysicalDeviceVulkan12Features, VkPhysicalDeviceVulkan13Features, VkPhysicalDeviceVulkan14Features, VkPhysicalDeviceExtendedDynamicStateFeaturesEXT> requiredFeatures;
    Dexium::Vulkan::StructureChain<VkPhysicalDeviceFeatures2, VkPhysicalDeviceVulkan11Features, VkPhysicalDeviceVulkan12Features, VkPhysicalDeviceVulkan13Features, VkPhysicalDeviceVulkan14Features, VkPhysicalDeviceExtendedDynamicStateFeaturesEXT> supportedFeatures;

    // Query supported device features
    vkGetPhysicalDeviceFeatures2(pDev.get(), supportedFeatures.head());

    // Set required features:
    requiredFeatures.get<VkPhysicalDeviceVulkan11Features>()->shaderDrawParameters = true;
    requiredFeatures.get<VkPhysicalDeviceVulkan13Features>()->dynamicRendering = true;
    requiredFeatures.get<VkPhysicalDeviceExtendedDynamicStateFeaturesEXT>()->extendedDynamicState = true;

    // Ensure required features are supported:
    std::vector<const char*> unsupportedEXT;
    supportedFeatures.compareStructure(requiredFeatures, [&unsupportedEXT](const char* name, const auto& supported, const auto& required)
    {
        if (required && !supported) {
            unsupportedEXT.emplace_back(name);
        }
    });
    if (!unsupportedEXT.empty()) {
        for (const auto& ext : unsupportedEXT) {
            TraceLog(LogLevel::FATAL, "Selected device does not support the feature '{}'", ext);
        }
    }

    // Logical device creation
    VkDeviceCreateInfo deviceCreateInfo = {
        .sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO,
        .pNext = requiredFeatures.head(),
        .queueCreateInfoCount = qf.createQueues,
        .pQueueCreateInfos = &queueInfo,
        .enabledExtensionCount = static_cast<uint32_t>(deviceEXTSupport.noEnabledEXT),
        .ppEnabledExtensionNames = deviceEXTSupport.enabledEXT.data()
    };

    VkDevice device;
    if (vkCreateDevice(pDev.get(), &deviceCreateInfo, nullptr, &device) != VK_SUCCESS) {
        TraceLog(LogLevel::FATAL, "Failed to create logical device!");
    }




}

*/
