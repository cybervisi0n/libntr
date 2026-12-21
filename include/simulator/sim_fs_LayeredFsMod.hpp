#ifndef LIBNTR_SIM_FS_LAYEREDFS_MOD_HPP
#define LIBNTR_SIM_FS_LAYEREDFS_MOD_HPP

#include <string>

namespace SIM::FS {

class LayeredFsMod {
 public:
  LayeredFsMod();
  ~LayeredFsMod() = default;

  inline bool GetEnabled() const { return mEnabled; }
  inline const std::string& GetFolderName() const { return mFolderName; }
  std::string GetPath(const std::string& path) const;
  bool HasFile(const std::string& path);


  inline void SetEnabled(bool enabled) { mEnabled = enabled; }
  inline void SetFolderName(const std::string& folderName) { mFolderName = folderName; }

 private:
  std::string mFolderName = "";
  bool mEnabled = false;
};

}


#endif