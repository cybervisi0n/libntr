#include "simulator/sim_g3_ShaderPackManager.hpp"

#include <filesystem>

namespace stdfs = std::filesystem;

static constexpr auto ShaderPackDirName = "shaderpacks";

#ifdef SDK_BUILD_WIN64
static constexpr auto Separator = "\\";
#else
static constexpr auto Separator = "/";
#endif

namespace SIM::G3 {

ShaderPackManager::ShaderPackManager() {
    stdfs::path shaderPackPath = stdfs::current_path().string() + Separator + ShaderPackDirName;

    if(!stdfs::exists(shaderPackPath)) {
        stdfs::create_directory(shaderPackPath);
    }
}

ShaderPackManager::~ShaderPackManager() {

}

}