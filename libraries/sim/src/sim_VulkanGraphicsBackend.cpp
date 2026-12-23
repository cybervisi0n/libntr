#include "simulator/sim_VulkanGraphicsBackend.hpp"

#include "simulator/sim_g3_NullTexture.hpp"

namespace SIM {



VulkanGraphicsBackend::VulkanGraphicsBackend() {

}

VulkanGraphicsBackend::~VulkanGraphicsBackend() {
    
}

const char * VulkanGraphicsBackend::GetName() {
  return "Vulkan";
}

void VulkanGraphicsBackend::SwapBuffers() {

}

void VulkanGraphicsBackend::Clear(u8 r, u8 g, u8 b, u8 a) {
  
}

void VulkanGraphicsBackend::SetDepthWriteEnabled(bool enabled) {
  
}

void VulkanGraphicsBackend::InitTouchCursor() {

}

void VulkanGraphicsBackend::DrawTouchCursor(int x, int y) {
}

void VulkanGraphicsBackend::Activate2D() {
}

void VulkanGraphicsBackend::Activate3D() {
}

void VulkanGraphicsBackend::Set2DLayerOrder(const u8 * bgEnabled, const int * bgOrder, const int * bgPriorities) {
}

void VulkanGraphicsBackend::Set2DBlend(u16 bldcnt, u16 bldalpha, u16 bldy) {
}

void VulkanGraphicsBackend::SetBackdropColor(u8 r, u8 g, u8 b) {
}
void VulkanGraphicsBackend::SetMasterBright(float masterBrightFactor, int masterBrightMode) {
}

void VulkanGraphicsBackend::Set2DParameters(int topScreen, u32 dispcnt, u16 winout, u8 bg0as3d) {
}

void VulkanGraphicsBackend::SetBGTextures(
  const u8 * bg0Data,
  const u8 * bg1Data,
  const u8 * bg2Data,
  const u8 * bg3Data
) {
}

void VulkanGraphicsBackend::SetOBJTextures(
  const u8 * obj0Data,
  const u8 * obj1Data,
  const u8 * obj2Data,
  const u8 * obj3Data,
  const u8 * obj4Data
) {
}

void VulkanGraphicsBackend::SetOBJWindowTexture(const u8 * objWindowData) {
}

void VulkanGraphicsBackend::SetViewport(int x, int y, int width, int height) {
}

void VulkanGraphicsBackend::SetInternalResolution(int internalRes) {
}

void VulkanGraphicsBackend::DrawScreenQuad() {
}

void VulkanGraphicsBackend::ProcessG3DrawCall(std::shared_ptr<G3::DrawCall> drawCall) {
}

std::shared_ptr<G3::ITexture> VulkanGraphicsBackend::CreateTexture(u32 width, u32 height, u8 * data) {
  return std::make_shared<G3::NullTexture>();
}

void VulkanGraphicsBackend::SetCull(GXCull cull) {

}

void VulkanGraphicsBackend::LoadG3Shader(const char * shaderName) {
  
}

}

