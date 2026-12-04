#ifndef LIBNTR_SIM_IGRAPHICSBACKEND_HPP
#define LIBNTR_SIM_IGRAPHICSBACKEND_HPP

#include <nitro/types.h>

namespace SIM {
class IGraphicsBackend {
 public:
  virtual ~IGraphicsBackend() = default;

  // Initialize the 3D renderer
  virtual void Init3DRenderer() = 0;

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
};


}

#endif