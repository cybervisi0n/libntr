#include "simulator/sim_Ctrdg.hpp"

#include "simulator/sim.h"
#include "simulator/config/sim_config.h"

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
}


CTRDG& GetCtrdg() {
    return sCtrdgInstance;
}

}