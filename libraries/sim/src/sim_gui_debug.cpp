#include "simulator/sim.h"
#include "simulator/sim_gui.hpp"

#include "simulator/imgui/imgui.hpp"

#include "gui_internal.hpp"

namespace SIM::GUI {

static bool sGraphicsStatsOpen = false;
static bool sTextureCacheViewerOpen = false;
static bool sPinDebugWindows = false;

bool GetDebugWindowsPinned() {
    return sPinDebugWindows;
}

void AppDebugMain() {
    ImGui::TextWrapped("Note: These functions are for debugging purposes and may not be optimized "
         "for the use of a gamepad.");
    
    ImGui::Checkbox("Pin debug windows", &sPinDebugWindows);

    AppButton("Graphics Stats", &sGraphicsStatsOpen, nullptr, DebugGraphicsStatsMain);
    AppButton("Texture Cache Viewer", &sTextureCacheViewerOpen, nullptr, DebugTextureCacheViewerMain);
}

void ShowPinnedDebugWindows() {
    if(sGraphicsStatsOpen) {
        DebugGraphicsStatsMain(&sGraphicsStatsOpen);
    }

    if(sTextureCacheViewerOpen) {
        DebugTextureCacheViewerMain(&sTextureCacheViewerOpen);
    }
}

}