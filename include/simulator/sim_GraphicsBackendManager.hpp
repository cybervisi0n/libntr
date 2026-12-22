#ifndef LIBNTR_SIM_GRAPHICS_BACKEND_MANAGER_HPP
#define LIBNTR_SIM_GRAPHICS_BACKEND_MANAGER_HPP

#include "simulator/sim_IGraphicsBackend.hpp"

#include <memory>
#include <SDL2/SDL.h>

namespace SIM {

enum class GraphicsBackendType {
    Null, /* No graphics */
    OpenGl, /* OpenGL 4.2 */

    // Planned
    OpenGles, /* OpenGL ES 2 */
    Vulkan, /* Vulkan TBD */
    Nvn, /* NX NVN */
    FlipperGx, /* GX on the Wii/GC */
    Rsx, /* PS3 RSX */


    Count
};

class GraphicsBackendManager {
 public:
  GraphicsBackendManager();
  ~GraphicsBackendManager();

  // Singleton class
  // Disallow copy, move, assignment
  GraphicsBackendManager(GraphicsBackendManager const&) = delete;
  GraphicsBackendManager(GraphicsBackendManager&&) = delete;
  GraphicsBackendManager& operator=(GraphicsBackendManager&&) = delete;
  GraphicsBackendManager& operator=(const GraphicsBackendManager&) = delete;

  // Create a window with the graphics backend
  SDL_Window * CreateSDLWindow(GraphicsBackendType backendType, const int width, const int height, const std::string& windowTitle);

  // Shuts down current graphics backend if it exists, creates and starts up a graphics backend of the new type
  void SetGraphicsBackendType(const GraphicsBackendType backendType);
  inline std::shared_ptr<IGraphicsBackend> GetBackend() { return mGraphicsBackend; }

  // Returns the render context if the current graphics backend has one, otherwise returns a null pointer
  inline void * GetContext() { return mContext; }

 private:
  GraphicsBackendType mGraphicsBackendType = GraphicsBackendType::Count;
  std::shared_ptr<IGraphicsBackend> mGraphicsBackend = nullptr;

  void * mContext = nullptr;
};

GraphicsBackendManager& GetGraphicsBackendManager();

}


#endif