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

static constexpr auto CtrdgDirName = "ctrdg";

static constexpr auto AgbGameCodeOffset = 0xAC;

static CTRDG sCtrdgInstance;

CTRDG::CTRDG() {}
CTRDG::~CTRDG() {}


void CTRDG::Init() {
    auto * simConfig = SIM_GetConfigPtr();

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

    mSlot2Device = static_cast<Slot2Type>(simConfig->slot2Type);
}

int CTRDG::ReadFromAgbRom(u32 offset, void * buffer, u32 length) {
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

u32 CTRDG::GetAgbGameCode() {
    u32 gameCode = 0;

    ReadFromAgbRom(AgbGameCodeOffset, &gameCode, sizeof(u32));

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