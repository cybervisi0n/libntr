#ifndef SIM_CONFIG_H
#define SIM_CONFIG_H

#include <nitro.h>

#include "simulator/sim_ctrdg.h"

typedef enum {
    SIM_CONFIG_SCREEN_LAYOUT_VERTICAL, /* Vertical screen layout (like a real DS) */
    SIM_CONFIG_SCREEN_LAYOUT_HORIZONTAL, /* DS screens side by side */
    SIM_CONFIG_SCREEN_LAYOUT_LARGE /* One large screen and one small screen next to it */
} SIM_config_screen_layout_type;

// TODO: migrate sim config to c++ so that we dont have to keep this in sync with GraphicsBackendManager.hpp
typedef enum {
    SIM_CONFIG_GRAPHICS_BACKEND_NULL,
    SIM_CONFIG_GRAPHICS_BACKEND_OPENGL,

    SIM_CONFIG_GRAPHICS_BACKEND_OPENGLES,
    SIM_CONFIG_GRAPHICS_BACKEND_VULKAN,
    SIM_CONFIG_GRAPHICS_BACKEND_NVN,
    SIM_CONFIG_GRAPHICS_BACKEND_FLIPPER_GX,
    SIM_CONFIG_GRAPHICS_BACKEND_RSX,

    SIM_CONFIG_GRAPHICS_BACKEND_COUNT
} SIM_config_graphics_backend_type;

#define SIM_CONFIG_JOY_HAT_MASK (0x10000)
#define SIM_CONFIG_JOY_AXIS_PLUS_MASK (0x20000)
#define SIM_CONFIG_JOY_AXIS_MINUS_MASK (0x40000)
#define SIM_CONFIG_JOY_INVALID_KEY (-1)

#define SIM_CONFIG_AGB_ROM_FILE_NAME_LEN 64
#define SIM_CONFIG_SHADER_PACK_NAME_LEN 64

typedef struct {
    int aKey;
    int bKey;
    int xKey;
    int yKey;
    int upKey;
    int downKey;
    int leftKey;
    int rightKey;
    int lKey;
    int rKey;
    int startKey;
    int selectKey;
    int guiKey;
    int frameCapToggleKey;
    int frameCapKey;
    int swapScreensKey;

    // Joystick keys
    int joyAxisDeadzone;
    int aJoyKey;
    int bJoyKey;
    int xJoyKey;
    int yJoyKey;
    int upJoyKey;
    int downJoyKey;
    int leftJoyKey;
    int rightJoyKey;
    int lJoyKey;
    int rJoyKey;
    int startJoyKey;
    int selectJoyKey;
    int guiJoyKey;
    int touchCursorUpDownAxis;
    int touchCursorLeftRightAxis;
    int touchJoyKey;

    int aJoyKeyAlt;
    int bJoyKeyAlt;
    int xJoyKeyAlt;
    int yJoyKeyAlt;
    int upJoyKeyAlt;
    int downJoyKeyAlt;
    int leftJoyKeyAlt;
    int rightJoyKeyAlt;
    int lJoyKeyAlt;
    int rJoyKeyAlt;
    int startJoyKeyAlt;
    int selectJoyKeyAlt;
    int guiJoyKeyAlt;
} SIM_config_pad_settings_type;

typedef struct {
    char serverIp[16]; /* IP of the last server connected to through Net */
} SIM_config_net_settings_type;

typedef struct {
    u32 internalResolutionScale; /* 3D rendering internal resolution scale factor */
    u32 windowWidth; /* Initial width of the window. If set to 0, will use the default width for the screen layout */
    u32 windowHeight; /* Initial height of the window. If set to 0, will use default height for the screen layout */
    u8 fullScreen; /* TRUE to enable fullscreen */
    u8 masterVolume; /* Master sound volume (0-127) */
    SIM_config_screen_layout_type screenLayout; /* DS screen layout */
    BOOL swapScreens; /* Swap screen positions */
    u8 vsyncInterval; /* Vertical sync interval. Set to 0 to disable vsync, 1 every vblank, 2 every second vblank etc*/
    u8 capFrameRate; /* Should the frame rate be capped to 60 fps? */
    SIM_config_graphics_backend_type graphicsBackend; /* Which graphics backend to use */
    char shaderPackName[SIM_CONFIG_AGB_ROM_FILE_NAME_LEN]; /* name of the currently active shader pack */
    u8 macAddr[6]; /* MAC address */
    SIM_config_pad_settings_type padSettings; /* Input pad settings */
    NVRAMConfig osNvramConfig; /* OS NVRAM config */
    SIM_config_net_settings_type netSettings; /* Net Settings */
    u8 useTouchCursor; /* True to use on-screen touch cursor, false to disable */
    SIM_CTRDG_Slot2Type slot2Type; /* Slot 2 device type */
    char agbRomFileName[SIM_CONFIG_AGB_ROM_FILE_NAME_LEN]; /* Slot 2 GBA ROM file name */
    char primaryDns[16]; /* Primary DNS for the online server */
    char secondaryDns[16]; /* Secondary DNS for the online server */
    s64 rtcOffset; /* Offset in seconds for the hardware rtc */
} SIM_config_type;

#ifdef __cplusplus
extern "C" {
#endif

BOOL SIM_Config_LoadConfigFile(SIM_config_type * aConfig);
void SIM_Config_LoadDefaults(SIM_config_type * aConfig);
void SIM_Config_SaveConfigFile(SIM_config_type * aConfig);
void SIM_Config_SetOSNVRAMConfig(SIM_config_type * aConfig);

#ifdef __cplusplus
}
#endif

#endif