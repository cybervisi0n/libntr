#ifndef LIBNTR_SIM_OPENGLGRAPHICSBACKEND_HPP
#define LIBNTR_SIM_OPENGLGRAPHICSBACKEND_HPP

#include "simulator/sim_IGraphicsBackend.hpp"

#include <string>

namespace SIM {
class OpenGlGraphicsBackend : public IGraphicsBackend {
 public:
  OpenGlGraphicsBackend();
  virtual ~OpenGlGraphicsBackend();

  const char * GetName() override;

  void SwapBuffers() override;
  void Clear(u8 r, u8 g, u8 b, u8 a) override;

  void SetDepthWriteEnabled(bool enabled) override;

  void InitTouchCursor() override;
  void DrawTouchCursor(int x, int y) override;

  void Activate2D() override;
  void Activate3D() override;
  void Set2DLayerOrder(const u8 * bgEnabled, const int * bgOrder, const int * bgPriorities) override;
  void Set2DBlend(u16 bldcnt, u16 bldalpha, u16 bldy) override;
  void SetBackdropColor(u8 r, u8 g, u8 b) override;
  void SetMasterBright(float masterBrightFactor, int masterBrightMode) override;
  void Set2DParameters(int topScreen, u32 dispcnt, u16 winout, u8 bg0as3d) override;
  void SetBGTextures(const u8 * bg0Data,
                     const u8 * bg1Data,
                     const u8 * bg2Data,
                     const u8 * bg3Data) override;
  void SetOBJTextures(const u8 * obj0Data,
                      const u8 * obj1Data,
                      const u8 * obj2Data,
                      const u8 * obj3Data,
                      const u8 * obj4Data) override;
  void SetOBJWindowTexture(const u8 * objWindowData) override;
  void SetViewport(int x, int y, int width, int height) override;
  void SetInternalResolution(int internalRes) override;
  void DrawScreenQuad() override;

  // 3D
  void ProcessG3DrawCall(std::shared_ptr<G3::DrawCall> drawCall) override;
  std::shared_ptr<G3::ITexture> CreateTexture(u32 width, u32 height, u8 * data) override;
  void SetCull(GXCull cull) override;
  void LoadG3Shader(const char * shaderName) override;

 private:
  void DrawG3PostProcess();
  
  // GL Objects

  // Shader Program
  unsigned int mG2ShaderProgram = 0;
  unsigned int mG3ShaderProgram = 0;
  unsigned int mG3PostProcessShaderProgram = 0;
  unsigned int mCustomG3ShaderProgram = 0;
  unsigned int mCustomG3PostProcessShaderProgram = 0;
  unsigned int mCurrentG3ShaderProgram = 0;
  unsigned int mCurrentG3PostProcessShaderProgram = 0;
  unsigned int mTouchCursorShaderProgram = 0;

  // Shader
  int mG2VertexShader = 0;
  int mG2FragmentShader = 0;
  int mG3VertexShader = 0;
  int mG3FragmentShader = 0;
  int mG3PostProcessVertexShader = 0;
  int mG3PostProcessFragmentShader = 0;
  int mTouchCursorVertexShader = 0;
  int mTouchCursorFragmentShader = 0;
  int mCustomG3VertexShader = 0;
  int mCustomG3FragmentShader = 0;
  int mCustomG3PostProcessVertexShader = 0;
  int mCustomG3PostProcessFragmentShader = 0;

  // VAOs
  unsigned int mG2VertexArray = 0;
  unsigned int mG3VertexArray = 0;
  unsigned int mG3PostProcessVertexArray = 0;
  unsigned int mTouchCursorVertexArray = 0;

  // VBOs
  unsigned int mG2VertexBuffer = 0;
  unsigned int mG3VertexBuffer = 0;
  unsigned int mG3PostProcessVertexBuffer = 0;
  unsigned int mTouchCursorVertexBuffer = 0;
  
  // FBOs
  unsigned int mG3FrameBuffer = 0;
  unsigned int mG3PostProcessFrameBuffer = 0;
  unsigned int mG3PostProcessDepthFrameBuffer = 0;
  unsigned int mG2FrameBuffer = 0;

  // RBOs
  unsigned int mG3RenderBuffer = 0;

  // Textures
  unsigned int mBgTextures[4] = {0};
  unsigned int mObjTextures[5] = {0};
  unsigned int mG2Texture = 0; // Might not need
  unsigned int mG3RenderTexture = 0;
  unsigned int mG3AttrTexture = 0;
  unsigned int mG3PostProcessDepthTexture = 0;
  unsigned int mG3PostProcessRenderTexture = 0;
  unsigned int mDummyScreenTexture = 0;
  unsigned int mObjWindowTexture = 0;

  // Not GL objects
  unsigned int mInternalResolution = 1;
  bool mBgEnabled[4] = {0};
  bool mBg0As3d = false;
  int mG3VertexBufferCount = 0;

  std::string mCurrentG3ShaderName = "";
  std::string mCurrentG3PostProcessShaderName = "";
  bool mShaderPackDirty = false;
  std::string mCurrentG3ShaderPackPath = "";
};


}

#endif