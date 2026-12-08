#include "simulator/sim.h"
#include "simulator/sim_gui.hpp"

#include "simulator/imgui/imgui.hpp"

#include "gui_internal.hpp"

namespace SIM::GUI {

static bool sTextureCacheViewerOpen = false;

void AppDebugMain() {
    //ImGui::Begin("Debug", openState);

    ImGui::TextWrapped("Note: These functions are for debugging purposes and may not be optimized "
         "for the use of a gamepad.");

    AppButton("Texture Cache Viewer", &sTextureCacheViewerOpen, nullptr, DebugTextureCacheViewerMain);

    //ImGui::End();
}

}