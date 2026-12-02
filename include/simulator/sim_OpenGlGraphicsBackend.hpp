#ifndef LIBNTR_SIM_OPENGLGRAPHICSBACKEND_HPP
#define LIBNTR_SIM_OPENGLGRAPHICSBACKEND_HPP

#include "simulator/sim_IGraphicsBackend.hpp"

namespace SIM {
class OpenGlGraphicsBackend : public IGraphicsBackend {
 public:
  OpenGlGraphicsBackend();
  virtual ~OpenGlGraphicsBackend();

  void Activate2D() override;
  void Activate3D() override;
  void Set2DParameters() override;
  void SetInternalResolution(int internalRes) override;
  void DrawScreenQuad() override;

 private:
  // GL Objects

  // Shader Program
  unsigned int mG2ShaderProgram = 0;
  unsigned int mG3ShaderProgram = 0;

  // Shader
  int mG2VertexShader = 0;
  int mG2FragmentShader = 0;
  int mG3VertexShader = 0;
  int mG3FragmentShader = 0;

  // VAOs
  unsigned int mG2VertexArray = 0;

  // VBOs
  unsigned int mG2VertexBuffer = 0;
  
  // FBOs
  unsigned int mG3FrameBuffer = 0;
  unsigned int mG2FrameBuffer = 0;

  // RBOs
  unsigned int mG3RenderBuffer = 0;

  // Textures
  unsigned int mBgTextures[4] = {0};
  unsigned int mObjTextures[5] = {0};
  unsigned int mG2Texture = 0; // Might not need
  unsigned int mG3RenderTexture = 0;
  unsigned int mDummyScreenTexture = 0;
  unsigned int mObjWindowTexture = 0;

  // Not GL objects
  unsigned int mInternalResolution = 1;
};


}

#endif