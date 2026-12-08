#ifndef LIBNTR_SIM_G3_OPENGL_TEXTURE_HPP
#define LIBNTR_SIM_G3_OPENGL_TEXTURE_HPP

#include <nitro/types.h>

#include "simulator/sim_g3_ITexture.hpp"

namespace SIM::G3 {

class OpenGlTexture : public ITexture {
 public:
  OpenGlTexture();
  ~OpenGlTexture();

  void SetData(u32 width, u32 height, u8 * data) override;
  unsigned int GetWidth() const override;
  unsigned int GetHeight() const override;
  unsigned int GetId() const override;
  void Activate() const override;

 private:
  unsigned int mGlTextureId = 0;
  unsigned int mWidth = 0;
  unsigned int mHeight = 0;
};

}


#endif