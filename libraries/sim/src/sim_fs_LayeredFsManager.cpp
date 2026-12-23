#include "simulator/sim_fs_LayeredFsManager.hpp"

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <map>

#include <stdio.h>

namespace stdfs = std::filesystem;

static constexpr auto LayeredFsDirName = "mods";
static constexpr auto LayeredFsCsvName = "mods.csv";

#ifdef SDK_BUILD_WIN64
static constexpr auto Separator = "\\";
#else
static constexpr auto Separator = "/";
#endif

namespace SIM::FS {

LayeredFsManager::LayeredFsManager() {}

void LayeredFsManager::Init() {
    stdfs::path layeredFsPath = stdfs::current_path().string() + Separator + LayeredFsDirName;
    stdfs::path layeredFsCsvPath = stdfs::current_path().string() + Separator + LayeredFsCsvName;
    
    std::map<std::string, bool> modCsvMap = {};

    if(!stdfs::exists(layeredFsPath)) {
        stdfs::create_directory(layeredFsPath);
    }

    if(!stdfs::exists(layeredFsCsvPath)) {
        FILE * temp = fopen(layeredFsCsvPath.string().c_str(), "w");
        fclose(temp);
    }

    // read all mod names from csv
    std::ifstream file(LayeredFsCsvName);
    if (file.is_open()) {
        std::string line;
        std::getline(file, line);

        while (std::getline(file, line)) {
            std::stringstream ss(line);
            std::string cell;
            std::vector<std::string> row;

            // Split the line by commas
            while (std::getline(ss, cell, ',')) {
                 // mod folder name, mod enabled (1 or 0)
                 row.push_back(cell);
            }

            if(row.size() >= 2) {
                modCsvMap[row[0]] = (row[1] == "1");

                auto mod = std::make_shared<LayeredFsMod>();
                mod->SetFolderName(row[0]);
                mod->SetEnabled(row[1] == "1");
                mMods.push_back(std::move(mod));
            }
        }

        file.close();
    }

    for(const auto& entry : stdfs::directory_iterator(layeredFsPath)) {
        if(entry.is_directory()) {
            auto modName = entry.path().filename().string();

            if(modCsvMap.count(modName) == 0) {
                auto mod = std::make_shared<LayeredFsMod>();
                mod->SetFolderName(modName);
                mod->SetEnabled(true);
                mMods.push_back(std::move(mod));
            }
        }
    }

    WriteCsvFile();
}

size_t LayeredFsManager
::GetEnabledModCount() {
    size_t count = 0;

    for(auto mod : mMods) {
        if(mod->GetEnabled()) {
            count++;
        }
    }

    return count;
}

std::string LayeredFsManager::GetLayeredFsPath(const std::string& path) {
    std::string layeredFsPath = "";
    for(auto mod : mMods) {
        if(mod->HasFile(path)) {
            layeredFsPath = mod->GetPath(path);
            break;
        }
    }

    return layeredFsPath;
}

void LayeredFsManager::WriteCsvFile() {
    std::ofstream file(LayeredFsCsvName);

    if(file.is_open()) {
        file << "#folder name,enabled\n";
        for(auto mod : mMods) {
            file << mod->GetFolderName() << "," << static_cast<int>(mod->GetEnabled()) << "\n";
        }
    }
}

std::shared_ptr<LayeredFsMod> LayeredFsManager::GetMod(size_t idx) {
    if(idx < mMods.size()) {
        return mMods[idx];
    }

    return nullptr;
}

void LayeredFsManager::SwapModOrder(size_t idx0, size_t idx1) {
    if(idx0 >= mMods.size() || idx1 >= mMods.size()) {
        return;
    }

    std::swap(mMods[idx0], mMods[idx1]);
    WriteCsvFile();
}

void LayeredFsManager::Refresh() {
    WriteCsvFile();
}


static LayeredFsManager sLayeredFsManager;

LayeredFsManager& GetLayeredFsManager() {
    return sLayeredFsManager;
}

}
