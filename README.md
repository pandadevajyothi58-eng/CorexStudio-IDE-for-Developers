Corex Studio IDE (Linux)

This branch contains a Linux-focused CMake build and a small improvement to CorexStudio.cpp so the application can create a GLFW window and a Vulkan surface using the bundled volk.h for stable function loading.

Prerequisites (Ubuntu/Debian):

1. Install system packages:

   sudo apt update
   sudo apt install build-essential cmake pkg-config libvulkan-dev libglfw3-dev

2. Optionally install the LunarG Vulkan SDK for vendor tools and validation layers:

   https://vulkan.lunarg.com/

Build and run:

mkdir build
cd build
cmake ..
make -j

./CorexStudio

Notes:
- The project is configured to prefer the volk.h header included in the repository root. Ensure the header remains in the repo root or adjust CMake accordingly.
- This build creates a Vulkan instance and a GLFW surface; it does not create a device, swapchain, or render loop — the app currently prints a program counter to the console while the window is open.
- For development, enable Vulkan validation layers via the Vulkan SDK and create a debug instance if you need deeper diagnostics.
