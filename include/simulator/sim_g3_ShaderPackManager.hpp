#ifndef LIBNTR_SIM_G3_SHADER_PACK_MANAGER_HPP
#define LIBNTR_SIM_G3_SHADER_PACK_MANAGER_HPP

#include <nitro/types.h>

#include <vector>
#include <string>

namespace SIM::G3 {

class ShaderPackManager {
 public:
  ShaderPackManager();
  ~ShaderPackManager();

  // Returns true if a custom shader pack is active
  inline bool GetShaderPackActive() { return mShaderPackActive; }

  // Returns a string of the shader pack path, empty string if no shader pack is active
  std::string GetCurrentShaderPackPath();

  inline size_t GetCurrentShaderPackIdx() { return mShaderPackIdx; }

  // Returns the name of a shader pack. Empty string if idx is invalid
  std::string GetShaderPackName(size_t idx);


  inline size_t GetShaderPackCount() { return mShaderPacks.size(); }

  // Sets the current shader pack to idx. Activates if it is a valid index
  void SetShaderPackIdx(size_t idx);

  // Disables all shader packs and uses default shader
  void DisableShaderPack();


  void Refresh();

 private:
  bool mShaderPackActive = false;
  std::vector<std::string> mShaderPacks = {};
  size_t mShaderPackIdx = 0;
};

}



#endif