#include "simulator/sim_GraphicsBackendManager.hpp"
#include <SDL2/SDL_video.h>
#include <string>

#include "simulator/sim.h"
#include "simulator/config/sim_config.h"
#include "simulator/sim_NullGraphicsBackend.hpp"
#ifdef SIM_OPENGL_GRAPHICS_BACKEND_SUPPORT
#include "simulator/sim_OpenGlGraphicsBackend.hpp"
#if !defined(SDK_BUILD_PROSPERO) && !defined(SDK_BUILD_OUNCE) && !defined(SDK_BUILD_ORBIS)
#include "simulator/glad/glad.h"
#endif
#endif
#include "simulator/sim_RenderContextManager.hpp"

#include <SDL2/SDL.h>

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