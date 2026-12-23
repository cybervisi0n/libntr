#ifndef LIBNTR_SIM_NULLGRAPHICSBACKEND_HPP
#define LIBNTR_SIM_NULLGRAPHICSBACKEND_HPP

/*
 * Null graphics backend
 * No-op graphics backend that should work on every platform
 * Will not display any graphics
*/

#include "simulator/sim_IGraphicsBackend.hpp"

namespace SIM {
class NullGraphicsBackend : public IGraphicsBackend {
 public:
  NullGraphicsBackend();
  virtual ~NullGraphicsBackend();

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
};


}

#endif