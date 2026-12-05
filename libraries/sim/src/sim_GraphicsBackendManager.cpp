#include "simulator/sim_GraphicsBackendManager.hpp"
#include <SDL2/SDL_video.h>
#include <string>
#include <vector>

#include "simulator/sim.h"
#include "simulator/config/sim_config.h"
#include "simulator/sim_NullGraphicsBackend.hpp"
#ifdef SIM_OPENGL_GRAPHICS_BACKEND_SUPPORT
#include "simulator/sim_OpenGlGraphicsBackend.hpp"
#if !defined(SDK_BUILD_PROSPERO) && !defined(SDK_BUILD_OUNCE) && !defined(SDK_BUILD_ORBIS)
#include "simulator/glad/glad.h"
#endif
#endif
#ifdef SIM_VULKAN_GRAPHICS_BACKEND_SUPPORT
#include <SDL2/SDL_vulkan.h>
#include <vulkan/vulkan.hpp>
#include "simulator/sim_VulkanGraphicsBackend.hpp"
#endif
#include "simulator/sim_RenderContextManager.hpp"

#include <SDL2/SDL.h>

#ifdef SIM_VULKAN_GRAPHICS_BACKEND_SUPPORT
static VkInstance instance;
#endif

namespace SIM {

static GraphicsBackendManager sGraphicsBackendManager;

GraphicsBackendManager::GraphicsBackendManager() {}

GraphicsBackendManager::~GraphicsBackendManager() {}


SDL_Window * GraphicsBackendManager::CreateSDLWindow(GraphicsBackendType backendType, const int width, const int height, const std::string& windowTitle) {
    auto simConfig = SIM_GetConfigPtr();

    SDL_Window * windowPtr = nullptr;


    switch(backendType) {
#ifdef SIM_OPENGL_GRAPHICS_BACKEND_SUPPORT
        case GraphicsBackendType::OpenGl:
            {
                SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 4);
                SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 2);
                SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
                SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24);
                SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
                SDL_GL_SetSwapInterval(simConfig->vsyncInterval);
                windowPtr = SDL_CreateWindow(
                    windowTitle.c_str(), 100, 100, width, height,
                    SDL_WINDOW_SHOWN | SDL_WINDOW_OPENGL
                    #if defined(SDK_BUILD_WIN64) || defined(SDK_BUILD_LINUX)
                    | SDL_WINDOW_RESIZABLE
                    #endif
                  );

                mContext = SDL_GL_CreateContext(windowPtr);

                #if !defined(SDK_BUILD_PROSPERO) && !defined(SDK_BUILD_OUNCE) && !defined(SDK_BUILD_ORBIS)
                gladLoadGLLoader(SDL_GL_GetProcAddress);
                #endif

                SIM::InitRenderContextManager(windowPtr, mContext);
            } break;
#endif
#ifdef SIM_VULKAN_GRAPHICS_BACKEND_SUPPORT
        case GraphicsBackendType::Vulkan:
            {
                windowPtr = SDL_CreateWindow(
                    windowTitle.c_str(), 100, 100, width, height,
                    SDL_WINDOW_SHOWN | SDL_WINDOW_VULKAN
                    #if defined(SDK_BUILD_WIN64) || defined(SDK_BUILD_LINUX)
                    | SDL_WINDOW_RESIZABLE
                    #endif
                  );
                
                unsigned int extensionCount = 0;
                SDL_Vulkan_GetInstanceExtensions(windowPtr, &extensionCount, nullptr);
                std::vector<const char *> extensionNames(extensionCount);
                SDL_Vulkan_GetInstanceExtensions(windowPtr, &extensionCount, extensionNames.data());

                VkApplicationInfo appInfo = {};
                appInfo.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
                appInfo.pApplicationName = "libntr";
                appInfo.applicationVersion = VK_MAKE_VERSION(1, 0, 0);
                appInfo.pEngineName = "libntr";
                appInfo.engineVersion = VK_MAKE_VERSION(1, 0, 0);
                appInfo.apiVersion = VK_API_VERSION_1_0;

                VkInstanceCreateInfo instanceCreateInfo = {};
                instanceCreateInfo.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
                instanceCreateInfo.pApplicationInfo = &appInfo;
                instanceCreateInfo.enabledLayerCount = 0;
                instanceCreateInfo.ppEnabledLayerNames = nullptr;
                instanceCreateInfo.enabledExtensionCount = extensionNames.size();
                instanceCreateInfo.ppEnabledExtensionNames = extensionNames.data();

                vkCreateInstance(&instanceCreateInfo, nullptr, &instance);
            } break;

#endif
        default:
        case GraphicsBackendType::Null:
            {
                windowPtr = SDL_CreateWindow(windowTitle.c_str(), 100, 100, width, height, SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE);
            }
    }

    SetGraphicsBackendType(backendType);

    return windowPtr;
}

void GraphicsBackendManager::SetGraphicsBackendType(const GraphicsBackendType backendType) {
    mGraphicsBackend = nullptr;
    mGraphicsBackendType = backendType;
    switch(backendType) {
        #ifdef SIM_OPENGL_GRAPHICS_BACKEND_SUPPORT
        case GraphicsBackendType::OpenGl:
            mGraphicsBackend = std::make_shared<OpenGlGraphicsBackend>();
            break;
        #endif
        #ifdef SIM_VULKAN_GRAPHICS_BACKEND_SUPPORT
        case GraphicsBackendType::Vulkan:
            mGraphicsBackend = std::make_shared<VulkanGraphicsBackend>();
            break;
        #endif
        default:
            // unsupported / null graphics backend
            mGraphicsBackend = std::make_shared<NullGraphicsBackend>();
            break;
    }
}



GraphicsBackendManager& GetGraphicsBackendManager() {
    return sGraphicsBackendManager;
}

}