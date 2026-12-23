#include "simulator/sim_g3_ShaderPackManager.hpp"

#include <algorithm>
#include <filesystem>

#include "simulator/sim.h"
#include "simulator/config/sim_config.h"

namespace stdfs = std::filesystem;

static constexpr auto ShaderPackDirName = "shaderpacks";

#ifdef SDK_BUILD_WIN64
static constexpr auto Separator = "\\";
#else
static constexpr auto Separator = "/";
#endif

namespace SIM::G3 {

ShaderPackManager::ShaderPackManager() {
    #if !defined(SDK_BUILD_PROSPERO) && !defined(SDK_BUILD_ORBIS)
    stdfs::path shaderPackPath = stdfs::current_path().string() + Separator + ShaderPackDirName;

    if(!stdfs::exists(shaderPackPath)) {
        stdfs::create_directory(shaderPackPath);
    }
    #endif

    Refresh();
}

ShaderPackManager::~ShaderPackManager() {

}

std::string ShaderPackManager::GetCurrentShaderPackPath() {
    if(mShaderPackActive == false || mShaderPackIdx >= mShaderPacks.size()) {
        return "";
    }

    return stdfs::current_path().string() + Separator + ShaderPackDirName + Separator + mShaderPacks[mShaderPackIdx];
}

std::string ShaderPackManager::GetShaderPackName(size_t idx) {
    if(idx >= mShaderPacks.size()) {
        return "";
    }

    return mShaderPacks[idx];
}

void ShaderPackManager::SetShaderPackIdx(size_t idx) {
    if(idx < mShaderPacks.size()) {
        mShaderPackActive = true;
        mShaderPackIdx = idx;
        auto * simConfig = SIM_GetConfigPtr();
        strncpy(simConfig->shaderPackName, mShaderPacks[mShaderPackIdx].c_str(), SIM_CONFIG_SHADER_PACK_NAME_LEN - 1);
        SIM_Config_SaveConfigFile(simConfig);
    } else {
        DisableShaderPack();
    }
}

void ShaderPackManager::DisableShaderPack() {
    mShaderPackActive = false;

    auto * simConfig = SIM_GetConfigPtr();
    memset(simConfig->shaderPackName, 0, SIM_CONFIG_SHADER_PACK_NAME_LEN);

    SIM_Config_SaveConfigFile(simConfig);
}

void ShaderPackManager::Refresh() {
    #if !defined(SDK_BUILD_PROSPERO) && !defined(SDK_BUILD_ORBIS)
    stdfs::path shaderPackPath = stdfs::current_path().string() + Separator + ShaderPackDirName;

    mShaderPacks = {};

    for(const auto& entry : stdfs::directory_iterator(shaderPackPath)) {
        if(entry.is_directory()) {
            auto shaderPackName = entry.path().filename().string();
            mShaderPacks.push_back(shaderPackName);
        }
    }

    auto * simConfig = SIM_GetConfigPtr();

    auto shaderPackIt = std::find(mShaderPacks.begin(), mShaderPacks.end(), std::string(simConfig->shaderPackName));
    if(shaderPackIt != mShaderPacks.end()) {
        size_t index = std::distance(std::begin(mShaderPacks), shaderPackIt);
        mShaderPackActive = true;
        mShaderPackIdx = index; 
    }
    #endif
}

}