#include "simulator/sim_fs.hpp"

#include "simulator/sim_fs_LayeredFsManager.hpp"

namespace SIM::FS {

bool OpenFile(FSFile * file, const char * path) {
    if(!file || !path) {
        return false;
    }

    #if (!defined(SDK_BUILD_PROSPERO) && !defined(SDK_BUILD_ORBIS))
    // FS is so jank on ps, I dont even want to try layered fs
    auto layeredFsPath = GetLayeredFsManager().GetLayeredFsPath(std::string(path));

    if(!layeredFsPath.empty()) {
        path = layeredFsPath.c_str();
    }
    #endif

    file->pcFilePtr = fopen(path, "rb");
	if(file->pcFilePtr == NULL) {
		// Try opening with lowercase path
		char * lowercasePath = new char[strlen(path) + 1];
		memset(lowercasePath, 0, sizeof(char) * strlen(path) + 1);
		strcpy(lowercasePath, path);
		for(int i=0; i < strlen(path); i++) {
			lowercasePath[i] = tolower(path[i]);
		}
        #if (!defined(SDK_BUILD_PROSPERO) && !defined(SDK_BUILD_ORBIS))
        auto layeredFsLowercasePath = GetLayeredFsManager().GetLayeredFsPath(std::string(lowercasePath));
        if(!layeredFsLowercasePath.empty()) {
            file->pcFilePtr = fopen(layeredFsLowercasePath.c_str(), "rb");
        } else {
            file->pcFilePtr = fopen(lowercasePath, "rb");
        }
        #else
        file->pcFilePtr = fopen(lowercasePath, "rb");
        #endif
		
		delete[] lowercasePath;
	}

    return (file->pcFilePtr != nullptr);
}

bool CloseFile(FSFile * file) {
    if(!file || !file->pcFilePtr) {
        return false;
    }

    fclose(file->pcFilePtr);
    return true;
}

}

BOOL SIM_FS_OpenFile(FSFile * file, const char * path) {
    return SIM::FS::OpenFile(file, path);
}

BOOL SIM_FS_CloseFile(FSFile * file) {
    return SIM::FS::CloseFile(file);
}