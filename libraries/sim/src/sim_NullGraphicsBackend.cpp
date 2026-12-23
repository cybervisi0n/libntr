#include "simulator/sim_NullGraphicsBackend.hpp"

#include "simulator/sim_g3_NullTexture.hpp"

namespace SIM {



NullGraphicsBackend::NullGraphicsBackend() {

}

NullGraphicsBackend::~NullGraphicsBackend() {
    
}

const char * NullGraphicsBackend::GetName() {
  return "Null GPU";
}

void NullGraphicsBackend::SwapBuffers() {

}

void NullGraphicsBackend::Clear(u8 r, u8 g, u8 b, u8 a) {
  
}

void NullGraphicsBackend::SetDepthWriteEnabled(bool enabled) {
  
}

void NullGraphicsBackend::InitTouchCursor() {

}

void NullGraphicsBackend::DrawTouchCursor(int x, int y) {
}

void NullGraphicsBackend::Activate2D() {
}

void NullGraphicsBackend::Activate3D() {
}

void NullGraphicsBackend::Set2DLayerOrder(const u8 * bgEnabled, const int * bgOrder, const int * bgPriorities) {
}

void NullGraphicsBackend::Set2DBlend(u16 bldcnt, u16 bldalpha, u16 bldy) {
}

void NullGraphicsBackend::SetBackdropColor(u8 r, u8 g, u8 b) {
}
void NullGraphicsBackend::SetMasterBright(float masterBrightFactor, int masterBrightMode) {
}

void NullGraphicsBackend::Set2DParameters(int topScreen, u32 dispcnt, u16 winout, u8 bg0as3d) {
}

void NullGraphicsBackend::SetBGTextures(
  const u8 * bg0Data,
  const u8 * bg1Data,
  const u8 * bg2Data,
  const u8 * bg3Data
) {
}

void NullGraphicsBackend::SetOBJTextures(
  const u8 * obj0Data,
  const u8 * obj1Data,
  const u8 * obj2Data,
  const u8 * obj3Data,
  const u8 * obj4Data
) {
}

void NullGraphicsBackend::SetOBJWindowTexture(const u8 * objWindowData) {
}

void NullGraphicsBackend::SetViewport(int x, int y, int width, int height) {
}

void NullGraphicsBackend::SetInternalResolution(int internalRes) {
}

void NullGraphicsBackend::DrawScreenQuad() {
}

void NullGraphicsBackend::ProcessG3DrawCall(std::shared_ptr<G3::DrawCall> drawCall) {
}

std::shared_ptr<G3::ITexture> NullGraphicsBackend::CreateTexture(u32 width, u32 height, u8 * data) {
  return std::make_shared<G3::NullTexture>();
}

void NullGraphicsBackend::SetCull(GXCull cull) {

}

void NullGraphicsBackend::LoadG3Shader(const char * shaderName) {
  
}

}

