#ifndef LIBNTR_SIM_G3_ITEXTURE_HPP
#define LIBNTR_SIM_G3_ITEXTURE_HPP

#include <nitro/types.h>

namespace SIM::G3 {

class ITexture {
 public:
  virtual ~ITexture() = default;

  virtual void SetData(u32 width, u32 height, u8 * data) = 0;
  virtual unsigned int GetWidth() const = 0;
  virtual unsigned int GetHeight() const = 0;
  virtual unsigned int GetId() const = 0;
  virtual void Activate() const = 0;
};

}


#endif