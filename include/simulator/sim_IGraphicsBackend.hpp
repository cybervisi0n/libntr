#ifndef LIBNTR_SIM_IGRAPHICSBACKEND_HPP
#define LIBNTR_SIM_IGRAPHICSBACKEND_HPP

namespace SIM {
class IGraphicsBackend {
 public:
  virtual ~IGraphicsBackend() = default;

  // performs setup necessary to do 2D screen rendering
  virtual void Activate2D() = 0;

  // performs setup necessary to render the G3 geometry engine
  virtual void Activate3D() = 0;

  // setup uniforms for 2d rendering (TODO: parameters)
  virtual void Set2DParameters() = 0;

  // Set internal resolution
  virtual void SetInternalResolution(int internalRes) = 0;

  // draws the screen quad with current screen textures/parameters
  virtual void DrawScreenQuad() = 0;
};


}

#endif