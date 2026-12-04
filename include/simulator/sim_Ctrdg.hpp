#ifndef LIBNTR_SIM_CTRDG_HPP
#define LIBNTR_SIM_CTRDG_HPP

// sim_Ctrdg.hpp : C++ class for SIM::CTRDG ( Slot 2 )

#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include <string>
#include <vector>

namespace SIM {

class CTRDG {
 public:
  enum class Slot2Type {
    Nothing,      /* Nothing inserted in Slot 2 */
    AgbCartridge, /* GBA Game */
  
    // Below types are not currently supported
    RumblePak,
    MemoryExpansionPak,
    GuitarGrip,
  
    Count
  };

  CTRDG();
  ~CTRDG();

  void Init();
  bool Copy(const uPtr src, void * dest, u32 size);
  int ReadAgbRom(u32 offset, void * buffer, u32 length);
  int ReadAgbFlash(u32 offset, void * dest, u32 length);
  bool WriteAgbFlashSector(u16 sector, void * src);

  inline Slot2Type GetSlot2Device() { return mSlot2Device; }
  inline const std::vector<std::string>& GetAvailableAgbRoms() { return mAvailableAgbRoms; }
  inline const std::string& GetCurrentAgbRom() { return mCurrentAgbRom; }
  u32 GetAgbGameCode();
  void SetSlot2Device(Slot2Type device);
  void SetCurrentAgbRom(const std::string& fileName) { mCurrentAgbRom = fileName; }


 private:
  Slot2Type mSlot2Device = Slot2Type::Nothing;
  std::vector<std::string> mAvailableAgbRoms = {};
  std::string mCurrentAgbRom = {};
};

CTRDG& GetCtrdg();

}


#endif