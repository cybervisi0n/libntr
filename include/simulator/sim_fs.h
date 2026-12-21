#ifndef LIBNTR_SIM_FS_H
#define LIBNTR_SIM_FS_H

#include <nitro/types.h>
#include <nitro/fs/file.h>

#ifdef __cplusplus
extern "C" {
#endif

BOOL SIM_FS_OpenFile(FSFile * file, const char * path);
BOOL SIM_FS_CloseFile(FSFile * file);


#ifdef __cplusplus
}
#endif

#endif