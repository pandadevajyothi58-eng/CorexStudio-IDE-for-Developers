#include <iostream>
#include <vector>
#include <string>
#include <chrono>
#include <thread>
#include <cstdlib>

// 1. Initialize the Volk Meta-Loader (Must be declared BEFORE any other Vulkan files)
#define VOLK_IMPLEMENTATION
#include "volk.h"

// Core explicit hardware headers
#include <vulkan/vulkan_core.h>
#include <vulkan/vk_platform.h>
#include <vk_video/vulkan_video_codecs_common.h> // Native vk_video integration (optional)

// 2. Wire GLFW without its built-in legacy graphics definitions
#include <GLFW/glfw3.h>

struct CorexParserTelemetry {
    std::string active_file = "riscv_core.v";
    bool keep_running = true;
    uint64_t program_counter = 0x80000000;
};

int main() {
    std::cout << "=========================================================================\n";
    std::cout << "     INITIALIZING COREX STUDIO: VOLK META-LOADER BARE-METAL MATRIX       \n";
    std::cout << "=========================================================================\n";

    // STEP A: Initialize the Volk Function Pointer Dispatch Matrix
    if (volkInitialize() != VK_SUCCESS) {
        std::cerr << "[FATAL] Failed to initialize Volk meta-loader system framework!" << std::endl;
        return -1;
    }
    std::cout << "[VOLK] Meta-loader successfully mapped to system dynamic linkage table." << std::endl;

    // STEP B: Spawn the window viewport context
    if (!glfwInit()) {
        std::cerr << "[FATAL] Failed to initialize GLFW!" << std::endl;
        return -1;
    }

    glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API); // Lock out OpenGL creation attempts completely

    GLFWwindow* window = glfwCreateWindow(1400, 800, "Corex Studio | Volk Vulkan Nominal", NULL, NULL);
    if (!window) {
        std::cerr << "[FATAL] Failed to create GLFW window!" << std::endl;
        glfwTerminate();
        return -1;
    }
    std::cout << "[WINDOW] 1400x800 raw hardware surface container open." << std::endl;

    // STEP C: Initialize the Vulkan Application Instance Structures
    VkApplicationInfo appInfo{};
    appInfo.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
    appInfo.pApplicationName = "CorexStudio";
    appInfo.applicationVersion = VK_MAKE_VERSION(1, 0, 0);
    appInfo.pEngineName = "CorexEngine";
    appInfo.engineVersion = VK_MAKE_VERSION(1, 0, 0);
    appInfo.apiVersion = VK_API_VERSION_1_3; // Use Vulkan 1.3

    VkInstanceCreateInfo createInfo{};
    createInfo.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
    createInfo.pApplicationInfo = &appInfo;

    uint32_t glfwExtensionCount = 0;
    const char** glfwExtensions = glfwGetRequiredInstanceExtensions(&glfwExtensionCount);
    if (!glfwExtensions) {
        std::cerr << "[FATAL] GLFW failed to provide Vulkan instance extensions." << std::endl;
        glfwDestroyWindow(window);
        glfwTerminate();
        return -1;
    }

    createInfo.enabledExtensionCount = glfwExtensionCount;
    createInfo.ppEnabledExtensionNames = glfwExtensions;

    // Create the logical instance
    VkInstance instance;
    VkResult res = vkCreateInstance(&createInfo, nullptr, &instance);
    if (res != VK_SUCCESS) {
        std::cerr << "[FATAL] Failed to establish native Vulkan instance context! vkCreateInstance result: " << res << std::endl;
        glfwDestroyWindow(window);
        glfwTerminate();
        return -1;
    }

    // STEP D: Load the instance function pointers directly via Volk
    volkLoadInstance(instance);
    std::cout << "[VOLK] Direct driver function injection complete. Bypass layer nominal." << std::endl;

    // Create a surface using GLFW (validates the selected extensions at runtime)
    VkSurfaceKHR surface = VK_NULL_HANDLE;
    res = glfwCreateWindowSurface(instance, window, nullptr, &surface);
    if (res != VK_SUCCESS) {
        std::cerr << "[FATAL] Failed to create window surface! Result: " << res << std::endl;
        vkDestroyInstance(instance, nullptr);
        glfwDestroyWindow(window);
        glfwTerminate();
        return -1;
    }
    std::cout << "[SURFACE] Vulkan surface created successfully." << std::endl;

    // =========================================================================
    // STEP E: ENUMERATE AND FILTER FOR DISCRETE HIGH-PERFORMANCE HARDWARE
    // =========================================================================
    uint32_t deviceCount = 0;
    vkEnumeratePhysicalDevices(instance, &deviceCount, nullptr);
    if (deviceCount == 0) {
        std::cerr << "[FATAL] Zero hardware GPUs matching Vulkan profiles discovered!" << std::endl;
        vkDestroySurfaceKHR(instance, surface, nullptr);
        vkDestroyInstance(instance, nullptr);
        glfwDestroyWindow(window);
        glfwTerminate();
        return -1;
    }

    std::vector<VkPhysicalDevice> devices(deviceCount);
    vkEnumeratePhysicalDevices(instance, &deviceCount, devices.data());

    VkPhysicalDevice physicalDevice = VK_NULL_HANDLE;
    VkPhysicalDeviceProperties deviceProperties{};

    std::cout << "[VULKAN] Scanning hardware layer for premium accelerators..." << std::endl;

    for (const auto& device : devices) {
        VkPhysicalDeviceProperties properties;
        vkGetPhysicalDeviceProperties(device, &properties);

        std::cout << "  -> Found: " << properties.deviceName
                  << " (Type: " << properties.deviceType << ")" << std::endl;

        if (properties.deviceType == VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU) {
            physicalDevice = device;
            deviceProperties = properties;
            break;
        }
    }

    if (physicalDevice == VK_NULL_HANDLE) {
        std::cout << "[WARNING] Dedicated discrete hardware not found. Defaulting to index 0." << std::endl;
        physicalDevice = devices[0];
        vkGetPhysicalDeviceProperties(physicalDevice, &deviceProperties);
    }

    std::cout << "\n=========================================================================\n";
    std::cout << "[GPU TARGET] MULTI-THREADED MATRIX LOCK ATTAINED:" << std::endl;
    std::cout << "             DEVICE: " << deviceProperties.deviceName << std::endl;
    std::cout << "             DRIVER: Vulkan Core Engine 1.3 | Volk Meta-Bridge" << std::endl;
    std::cout << "=========================================================================\n" << std::endl;

    CorexParserTelemetry telemetry;

    // Main Engine Nominal Execution Viewport Loop
    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();

        // Print real-time streaming metrics instantly to console row edge
        std::cout << "\r[Corex Engine Status]: Matrix Nominal | Active Core: "
                  << deviceProperties.deviceName << " | Execution Address: 0x"
                  << std::hex << telemetry.program_counter << std::flush;

        telemetry.program_counter += 4;
        std::this_thread::sleep_for(std::chrono::milliseconds(16)); // Target locked ~60Hz tracking sync
    }

    // Clean unmapping sequence (Executes perfectly at window death exit vectors)
    std::cout << "\n\n[SHUTDOWN] Freeing hardware allocation contexts..." << std::endl;

    // Destroy created Vulkan objects in the correct order
    if (surface != VK_NULL_HANDLE) {
        vkDestroySurfaceKHR(instance, surface, nullptr);
    }

    vkDestroyInstance(instance, nullptr);
    glfwDestroyWindow(window);
    glfwTerminate();
    std::cout << "[SHUTDOWN] Corex Studio unmapped from memory grid successfully. Exit 0." << std::endl;

    return 0;
}
