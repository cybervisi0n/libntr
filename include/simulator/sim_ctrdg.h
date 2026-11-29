#ifndef LIBNTR_SIM_CTRDG_H
#define LIBNTR_SIM_CTRDG_H

// sim_ctrdg.h : C APIs for SIM_CTRDG ( Slot 2 )

#include <nitro/types.h>

// TODO: Migrate SIM_Config to c++ so there doesnt need to be a C copy of this enum
typedef enum {
    SIM_CTRDG_SLOT2TYPE_NOTHING,
    SIM_CTRDG_SLOT2TYPE_AGBCARTRIDGE,

    // Below types are not currently supported
    SIM_CTRDG_SLOT2TYPE_RUMBLEPAK,
    SIM_CTRDG_SLOT2TYPE_MEMORYEXPANSIONPAK,
    SIM_CTRDG_SLOT2TYPE_GUITARGRIP,
    SIM_CTRDG_SLOT2TYPE_COUNT
} SIM_CTRDG_Slot2Type;

#ifdef __cplusplus
extern "C" {
#endif

SIM_CTRDG_Slot2Type SIM_CTRDG_GetSlot2Device();
u32 SIM_CTRDG_GetAgbGameCode();
BOOL SIM_CTRDG_Copy(const uPtr src, void * dest, u32 size);
void SIM_CTRDG_ReadAgbFlash(u16 sector, u32 offset, void * dest, u32 size);
BOOL SIM_CTRDG_WriteAgbFlashSector(u16 sector, void * src);



#ifdef __cplusplus
}
#endif

#endif