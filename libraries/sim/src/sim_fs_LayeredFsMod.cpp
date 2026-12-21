#include "simulator/sim_fs_LayeredFsMod.hpp"


#include <filesystem>

namespace stdfs = std::filesystem;

#ifdef SDK_BUILD_WIN64
static constexpr auto Separator = "\\";
#else
static constexpr auto Separator = "/";
#endif

static constexpr auto ModsDirName = "mods";

namespace SIM::FS {

LayeredFsMod::LayeredFsMod() {
}

std::string LayeredFsMod::GetPath(const std::string& path) const {
    return stdfs::current_path().string() + Separator + ModsDirName + Separator + mFolderName + Separator + path;
}

bool LayeredFsMod::HasFile(const std::string& path) {
    stdfs::path testPath = stdfs::current_path().string() + Separator + ModsDirName + Separator + mFolderName + Separator + path;

    return mEnabled && stdfs::exists(testPath);
}

}
