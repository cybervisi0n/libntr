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
  void Activate() override;

 private:
  unsigned int mGlTextureId;
};

}


#endif