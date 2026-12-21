#ifndef LIBNTR_SIM_FS_HPP
#define LIBNTR_SIM_FS_HPP

#include "simulator/sim_fs.h"

namespace SIM::FS {

bool OpenFile(FSFile * file, const char * path);
bool CloseFile(FSFile * file);

}


#endif