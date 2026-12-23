#ifndef LIBNTR_SIM_IGRAPHICSBACKEND_HPP
#define LIBNTR_SIM_IGRAPHICSBACKEND_HPP

#include <memory>
#include <nitro/types.h>
#include <nitro/gx/g3.h>

#include "simulator/sim_g3_DrawCall.hpp"
#include "simulator/sim_g3_ITexture.hpp"

namespace SIM {
class IGraphicsBackend {
 public:
  virtual ~IGraphicsBackend() = default;

  // Returns the name of the graphics backend as a string
  virtual const char * GetName() = 0;

  // Swap buffers/present display
  virtual void SwapBuffers() = 0;

  // Clear the display
  virtual void Clear(u8 r, u8 g, u8 b, u8 a) = 0;

  // Set Depth write enabled/disabled
  virtual void SetDepthWriteEnabled(bool enabled) = 0;

  // Initialize the Touch Cursor
  virtual void InitTouchCursor() = 0;
  
  // Draw the touch cursor
  virtual void DrawTouchCursor(int x, int y) = 0;

  // performs setup necessary to do 2D screen rendering
  virtual void Activate2D() = 0;

  // performs setup necessary to render the G3 geometry engine
  virtual void Activate3D() = 0;

  // Setup order and priorities of BG layers
  // bgPriorities int[4]
  // bgOrder int[4]
  virtual void Set2DLayerOrder(const u8 * bgEnabled, const int * bgOrder, const int * bgPriorities) = 0;

  // bldcnt u16
  // bldalpha u16
  // bldy u16
  virtual void Set2DBlend(u16 bldcnt, u16 bldalpha, u16 bldy) = 0;

  // Set the backdrop color
  virtual void SetBackdropColor(u8 r, u8 g, u8 b) = 0;

  // inMasterBrightFactor
  // inMasterBrightMode
  virtual void SetMasterBright(float masterBrightFactor, int masterBrightMode) = 0;

  // Sets additional parameters for 2D rendering
  // objWindowTexture (note this is always set to objWindowTexUnit)
  // topScreen int
  // dispcnt u32
  // winout u16
  // bg0as3d u8
  virtual void Set2DParameters(int topScreen, u32 dispcnt, u16 winout, u8 bg0as3d) = 0;

  // Set pointers to buffers containing the RGBA8 texture data for the BG layers
  virtual void SetBGTextures(const u8 * bg0Data,
                             const u8 * bg1Data,
                             const u8 * bg2Data,
                             const u8 * bg3Data) = 0;
  
  // Set pointers to buffers containing the RGBA8 texture data for the OBJ layers
  virtual void SetOBJTextures(const u8 * obj0Data,
                              const u8 * obj1Data,
                              const u8 * obj2Data,
                              const u8 * obj3Data,
                              const u8 * obj4Data) = 0;
    
  // Set pointer to the RGBA8 texture data for the obj window
  virtual void SetOBJWindowTexture(const u8 * objWindowData) = 0;

  // Set the viewport
  virtual void SetViewport(int x, int y, int width, int height) = 0;

  // Set internal resolution
  virtual void SetInternalResolution(int internalRes) = 0;

  // draws the screen quad with current screen textures/parameters
  virtual void DrawScreenQuad() = 0;


  // 3D Functionality

  // Process a G3 draw call
  virtual void ProcessG3DrawCall(std::shared_ptr<G3::DrawCall> drawCall) = 0;

  // Create a texture object that implements ITexture
  // Texture data shall be RGBA8 format
  virtual std::shared_ptr<G3::ITexture> CreateTexture(u32 width, u32 height, u8 * data) = 0;

  // Set the culling mode
  virtual void SetCull(GXCull cull) = 0;

  // Load a G3 shader "shaderName" from the current shader pack. Falls back to the default G3 shader if it does not exist
  virtual void LoadG3Shader(const char * shaderName) = 0;
};


}

#endif