#include "simulator/sim_Ctrdg.hpp"

#include "simulator/sim.h"
#include "simulator/config/sim_config.h"

#include <cstdio>
#include <filesystem>

namespace fs = std::filesystem;

namespace SIM {

static constexpr auto Separator = 
#ifdef SDK_BUILD_WIN64
"\\"
#else
"/"
#endif
;

#ifdef SDK_BUILD_PROSPERO
static constexpr auto CtrdgDirName = "/app0/ctrdg";
#else
static constexpr auto CtrdgDirName = "ctrdg";
#endif

static constexpr auto AgbGameCodeOffset = 0xAC;

static constexpr auto AgbRomStartAddress = 0x8000000;
static constexpr auto AgbBackupStartAddress = 0xA000000;
static constexpr auto AgbBackupEndAddress = AgbBackupStartAddress + (64 * 1024);
static constexpr auto AgbFlashSectorSize = 1024 * 4;

static CTRDG sCtrdgInstance;

CTRDG::CTRDG() {}
CTRDG::~CTRDG() {}


void CTRDG::Init() {
    auto * simConfig = SIM_GetConfigPtr();

    // PROSPERO_TODO: std::filesystem is not working well on prospero
    #if !defined(SDK_BUILD_ORBIS) && !defined(SDK_BUILD_PROSPERO)
    fs::path agbRomPath = fs::current_path().string() + Separator + CtrdgDirName;

    if (!fs::exists(agbRomPath)) {
        fs::create_directory(agbRomPath);
    }


    for(const auto& entry : fs::directory_iterator(agbRomPath)) {
        if(entry.is_regular_file() && entry.path().filename().string().ends_with(".gba")) {
            mAvailableAgbRoms.push_back(entry.path().filename().string());
        }
    }

    mCurrentAgbRom = simConfig->agbRomFileName;
    #endif

    mSlot2Device = static_cast<Slot2Type>(simConfig->slot2Type);
}

bool CTRDG::Copy(const uPtr src, void * dest, u32 size) {
    bool result = false;
    switch(mSlot2Device) {
        default:
        case Slot2Type::Nothing:
            break;
        case Slot2Type::AgbCartridge: {
            if(src >= AgbRomStartAddress && src < AgbBackupStartAddress) {
                u32 agbRomOffset = src - AgbRomStartAddress;
                if(ReadAgbRom(agbRomOffset, dest, size)) {
                    result = true;
                }
            } else if(src >= AgbBackupStartAddress && src < AgbBackupEndAddress) {
                u32 agbFlashOffset = src - AgbBackupStartAddress;
                if(ReadAgbFlash(agbFlashOffset, dest, size)) {
                    result = true;
                }
            }
        } break;
        
    }
    return result;
}

int CTRDG::ReadAgbRom(u32 offset, void * buffer, u32 length) {
    std::string agbFilePath = std::string(CtrdgDirName) + std::string(Separator) + mCurrentAgbRom;
    FILE * agbRomFilePtr = fopen(agbFilePath.c_str(), "rb");

    if(agbRomFilePtr == nullptr) {
        return 0;
    }

    fseek(agbRomFilePtr, offset, SEEK_SET);
    int bytesRead = fread(buffer, 1, length, agbRomFilePtr);
    fclose(agbRomFilePtr);
    return bytesRead;
}

int CTRDG::ReadAgbFlash(u32 offset, void * dest, u32 length) {
    std::string agbFlashFilePath = std::string(CtrdgDirName) + std::string(Separator) + mCurrentAgbRom.substr(0, mCurrentAgbRom.size()-3) + "sav";
    FILE * agbFlashFilePtr = fopen(agbFlashFilePath.c_str(), "rb");

    if(agbFlashFilePtr == nullptr) {
        return 0;
    }

    fseek(agbFlashFilePtr, offset, SEEK_SET);
    int bytesRead = fread(dest, 1, length, agbFlashFilePtr);
    fclose(agbFlashFilePtr);
    return bytesRead;
}

bool CTRDG::WriteAgbFlashSector(u16 sector, void * src) {
    std::string agbFlashFilePath = std::string(CtrdgDirName) + std::string(Separator) + mCurrentAgbRom.substr(0, mCurrentAgbRom.size()-3) + "sav";
    FILE * agbFlashFilePtr = fopen(agbFlashFilePath.c_str(), "ab");

    if(agbFlashFilePtr == nullptr) {
        return false;
    }

    u32 offset = sector * AgbFlashSectorSize;
    fseek(agbFlashFilePtr, offset, SEEK_SET);
    int bytesWritten = fwrite(src, AgbFlashSectorSize, 1, agbFlashFilePtr);
    fclose(agbFlashFilePtr);

    return bytesWritten > 0;
}

u32 CTRDG::GetAgbGameCode() {
    u32 gameCode = 0;

    ReadAgbRom(AgbGameCodeOffset, &gameCode, sizeof(u32));

    return gameCode;
}


CTRDG& GetCtrdg() {
    return sCtrdgInstance;
}

}

// C APIs
SIM_CTRDG_Slot2Type SIM_CTRDG_GetSlot2Device() {
    return static_cast<SIM_CTRDG_Slot2Type>(SIM::GetCtrdg().GetSlot2Device());
}

u32 SIM_CTRDG_GetAgbGameCode() {
    return SIM::GetCtrdg().GetAgbGameCode();
}

BOOL SIM_CTRDG_Copy(const uPtr src, void * dest, u32 size) {
    return SIM::GetCtrdg().Copy(src, dest, size);
}

void SIM_CTRDG_ReadAgbFlash(u16 sector, u32 offset, void * dest, u32 size) {
    u32 flashOffset = (sector * 4 * 1024) + offset;
    SIM::GetCtrdg().ReadAgbFlash(flashOffset, dest, size);
}

BOOL SIM_CTRDG_WriteAgbFlashSector(u16 sector, void * src) {
    return SIM::GetCtrdg().WriteAgbFlashSector(sector, src);
}