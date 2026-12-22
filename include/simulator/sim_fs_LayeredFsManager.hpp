#ifndef LIBNTR_SIM_FS_LAYEREDFS_MANAGER_HPP
#define LIBNTR_SIM_FS_LAYEREDFS_MANAGER_HPP

#include "simulator/sim_fs_LayeredFsMod.hpp"

#include <memory>
#include <string>
#include <vector>

namespace SIM::FS {

class LayeredFsManager {
 public:
  LayeredFsManager();
  ~LayeredFsManager() = default;

  // Singleton class
  // Disallow copy, move, assignment
  LayeredFsManager(LayeredFsManager const&) = delete;
  LayeredFsManager(LayeredFsManager&&) = delete;
  LayeredFsManager& operator=(LayeredFsManager&&) = delete;
  LayeredFsManager& operator=(const LayeredFsManager&) = delete;

  void Init();

  inline size_t GetModCount() { return mMods.size(); }
  size_t GetEnabledModCount();
  std::shared_ptr<LayeredFsMod> GetMod(size_t idx);

  // Returns the path in the first enabled layeredfs mod if it exists, otherwise returns an empty string
  std::string GetLayeredFsPath(const std::string& path);

  void SwapModOrder(size_t idx0, size_t idx1);
  void Refresh();

 private:
  void WriteCsvFile();
 
  std::vector<std::shared_ptr<LayeredFsMod>> mMods = {};
  
};


LayeredFsManager& GetLayeredFsManager();

}


#endif