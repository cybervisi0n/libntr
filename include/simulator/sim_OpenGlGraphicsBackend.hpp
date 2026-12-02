#ifndef LIBNTR_SIM_OPENGLGRAPHICSBACKEND_HPP
#define LIBNTR_SIM_OPENGLGRAPHICSBACKEND_HPP

#include "simulator/sim_IGraphicsBackend.hpp"

namespace SIM {
class OpenGlGraphicsBackend : public IGraphicsBackend {
 public:
  OpenGlGraphicsBackend();
  virtual ~OpenGlGraphicsBackend() = default;

  void Activate2D() override;
  void Activate3D() override;
  void Set2DParameters() override;
  void DrawScreenQuad() override;
};


}

#endif