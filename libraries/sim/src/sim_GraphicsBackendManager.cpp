#include "simulator/sim_GraphicsBackendManager.hpp"

#include "simulator/sim_OpenGlGraphicsBackend.hpp"

namespace SIM {

static GraphicsBackendManager sGraphicsBackendManager;

GraphicsBackendManager::GraphicsBackendManager() {}

GraphicsBackendManager::~GraphicsBackendManager() {}


void GraphicsBackendManager::Init() {
    // TODO: when there are more graphics backends than opengl, load the configured backend

    SetGraphicsBackendType(GraphicsBackendType::OpenGl);
}

void GraphicsBackendManager::SetGraphicsBackendType(const GraphicsBackendType backendType) {
    mGraphicsBackend = nullptr;
    mGraphicsBackendType = backendType;
    switch(backendType) {
        case GraphicsBackendType::OpenGl:
            mGraphicsBackend = std::make_shared<OpenGlGraphicsBackend>();
            break;
        default:
            // unsupported graphics backend
            break;
    }
}



GraphicsBackendManager& GetGraphicsBackendManager() {
    return sGraphicsBackendManager;
}

}