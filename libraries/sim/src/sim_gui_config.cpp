#include "simulator/sim.h"
#include "simulator/sim_Ctrdg.hpp"
#include "simulator/sim_gui.hpp"

#include "simulator/imgui/imgui.hpp"
#include "simulator/config/sim_config.h"
#include "simulator/sim_ctrdg.h"

#include "gui_internal.hpp"
#include "gui_utils.hpp"

#include <algorithm>
#include <SDL2/SDL.h>

namespace SIM::GUI {

static constexpr ImVec2 s_btnSize = {50, 20};
static constexpr u8 MinMasterVolume = 0;
static constexpr u8 MaxMasterVolume = 127;
static constexpr u8 MinInternalRes = 1;
static constexpr u8 MaxInternalRes = 20;

static int agbRomIndex = 0;

static bool sInitialized = false;

static SIM_config_type * sConfig;

static constexpr const char * ScreenLayoutStrings[] = {
    "Vertical",
    "Horizontal",
    "Large Screen"
};

static constexpr const char * VblankStrings[] = {
    "Off",
    "Every V-Blank",
    "Every second V-Blank"
};

static constexpr const char * Slot2Strings[] = {
    "Nothing",
    "GBA Game"
};

static bool sPauseGameLogic = false;

void AppConfigInit() {
    sConfig = SIM_GetConfigPtr();
    sInitialized = true;
}

void AppConfigMain() {
    if(!sInitialized) {
        AppConfigInit();
    }
    bool configChanged = false;
    int screenLayout = sConfig->screenLayout;
    bool swapScreens = sConfig->swapScreens;
    int vSyncInterval = sConfig->vsyncInterval;
    bool frameLimit = sConfig->capFrameRate;
    bool fullScreen = sConfig->fullScreen;
    bool touchCursor = sConfig->useTouchCursor;
    int slot2Type = sConfig->slot2Type;

    ImGui::Text("Internal Resolution");
    if(ImGui::SliderScalar(" ", ImGuiDataType_U8, &sConfig->internalResolutionScale, &MinInternalRes, &MaxInternalRes, "%dx NDS")) {
        configChanged = true;
        SIM_SetInternalResolutionAfterRender(sConfig->internalResolutionScale);
    }

    #if defined(SDK_BUILD_LINUX) || defined(SDK_BUILD_WIN64)
    if(ImGui::Checkbox("Fullscreen", &fullScreen)) {
        configChanged = true;
    }
    #endif

    if(ImGui::Combo("Layout", &screenLayout, ScreenLayoutStrings, 3, 3)) {
        configChanged = true;
    }
    if(ImGui::Checkbox("Swap Screens", &swapScreens)) {
        configChanged = true;
    }
    if(ImGui::Combo("VSync", &vSyncInterval, VblankStrings, 3, 3)) {
        configChanged = true;
    }
    if(ImGui::Checkbox("Cap framerate", &frameLimit)) {
        configChanged = true;
    }

    ImGui::Text("Master Volume");
    if(ImGui::SliderScalar("  ", ImGuiDataType_U8, &sConfig->masterVolume, &MinMasterVolume, &MaxMasterVolume)) {
        configChanged = true;
    }

    if(ImGui::Checkbox("Use touch cursor", &touchCursor)) {
        configChanged = true;
    }

    if(ImGui::Combo("Slot 2", &slot2Type, Slot2Strings, 2, 2)) {
        configChanged = true;
    }

    if(slot2Type == SIM_CTRDG_SLOT2TYPE_AGBCARTRIDGE) {
        auto& ctrdg = SIM::GetCtrdg();
        const auto& agbRoms = ctrdg.GetAvailableAgbRoms();

        if(agbRoms.size() > 0) {

            if(ImGui::BeginCombo("GBA ROM", ctrdg.GetCurrentAgbRom().c_str())) {
                for(size_t i=0; i < agbRoms.size(); i++) {
                    if (ImGui::Selectable(agbRoms[i].c_str(), agbRoms[i] == ctrdg.GetCurrentAgbRom())) {
                        configChanged = true;
                        ctrdg.SetCurrentAgbRom(agbRoms[i]);
                    }
                }

                ImGui::EndCombo();
            }
        } else {
            ImGui::Text("No GBA ROMs found.\nPlace ROMs (.gba) with their saves (.sav) \nin the ctrdg/ folder.");
        }
    }

    ImGui::Checkbox("Pause Game Logic", &sPauseGameLogic);
    SetGameLogicPaused(sPauseGameLogic);

    //ImGui::End();

    if(configChanged) {
        sConfig->screenLayout = static_cast<SIM_config_screen_layout_type>(screenLayout);
        sConfig->swapScreens = swapScreens;
        sConfig->fullScreen = fullScreen;
        #if defined(SDK_BUILD_LINUX) || defined(SDK_BUILD_WIN64)
        if(sConfig->fullScreen) {
            SDL_SetWindowFullscreen(SIM_GetSDLWindow(), SDL_WINDOW_FULLSCREEN_DESKTOP);
        } else {
            SDL_SetWindowFullscreen(SIM_GetSDLWindow(), 0);
        }
        #endif
        sConfig->vsyncInterval = vSyncInterval;
        if(vSyncInterval != SDL_GL_GetSwapInterval()) {
            SDL_GL_SetSwapInterval(vSyncInterval);
        }
        sConfig->capFrameRate = frameLimit;
        sConfig->useTouchCursor = touchCursor;
        sConfig->slot2Type = static_cast<SIM_CTRDG_Slot2Type>(slot2Type);
        strncpy(sConfig->agbRomFileName, SIM::GetCtrdg().GetCurrentAgbRom().c_str(), SIM_CONFIG_AGB_ROM_FILE_NAME_LEN - 1);

        SIM_Config_SaveConfigFile(sConfig);
    }
}

}