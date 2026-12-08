#ifndef LIBNTR_SIM_G3_TEXTURE_ACHEHPP
#define LIBNTR_SIM_G3_TEXTURE_ACHEHPP

#include <nitro/types.h>
#include <unordered_map>
#include <vector>
#include <memory>

#include "simulator/sim_g3_ITexture.hpp"

namespace SIM::G3 {

class TextureCache {
 public:
  TextureCache();
  ~TextureCache();

  void AddTexture(u32 textureCRC, u32 paletteCRC, std::shared_ptr<ITexture> texture);
  std::shared_ptr<ITexture> GetTexture(u32 textureCRC, u32 paletteCRC);
  inline size_t GetTextureCount() { return mTextureMap.size(); }
  const std::shared_ptr<ITexture> GetTextureByIndex(size_t idx);
  
 private:
  u64 GetCombinedCRC(u32 textureCRC, u32 paletteCRC);
  std::unordered_map<u64, std::shared_ptr<ITexture>> mTextureMap = {};
  std::vector<std::shared_ptr<ITexture>> mTextures = {};
};

}


#endif