#ifndef LIBNTR_SIM_GRAPHICS_BACKEND_MANAGER_HPP
#define LIBNTR_SIM_GRAPHICS_BACKEND_MANAGER_HPP

#include "simulator/sim_IGraphicsBackend.hpp"

#include <memory>

namespace SIM {

enum class GraphicsBackendType {
    OpenGl,

    Count
};

class GraphicsBackendManager {
 public:
  GraphicsBackendManager();
  ~GraphicsBackendManager();

  // Initialize the graphics backend manager, create and start up the currently configured graphics backend
  void Init();

  // Shuts down current graphics backend if it exists, creates and starts up a graphics backend of the new type
  void SetGraphicsBackendType(const GraphicsBackendType backendType);
  inline std::shared_ptr<IGraphicsBackend> GetBackend() { return mGraphicsBackend; }

 private:
  GraphicsBackendType mGraphicsBackendType = GraphicsBackendType::Count;
  std::shared_ptr<IGraphicsBackend> mGraphicsBackend = nullptr;
};

GraphicsBackendManager& GetGraphicsBackendManager();

}


#endif