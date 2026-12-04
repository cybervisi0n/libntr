#include "simulator/sim_GraphicsBackendManager.hpp"

#include "simulator/sim.h"
#include "simulator/config/sim_config.h"
#include "simulator/sim_NullGraphicsBackend.hpp"
#ifdef SIM_OPENGL_GRAPHICS_BACKEND_SUPPORT
#include "simulator/sim_OpenGlGraphicsBackend.hpp"
#endif

namespace SIM {

static GraphicsBackendManager sGraphicsBackendManager;

GraphicsBackendManager::GraphicsBackendManager() {}

GraphicsBackendManager::~GraphicsBackendManager() {}


void GraphicsBackendManager::Init() {
    // TODO: when there are more graphics backends than opengl, load the configured backend
    auto simConfig = SIM_GetConfigPtr();
    auto backendType = static_cast<GraphicsBackendType>(simConfig->graphicsBackend);

    SetGraphicsBackendType(backendType);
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