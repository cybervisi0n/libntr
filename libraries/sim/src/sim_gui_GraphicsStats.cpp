#include "simulator/sim.h"
#include "simulator/sim_gui.hpp"

#include <algorithm>

#include "simulator/imgui/imgui.hpp"

#include "simulator/sim_g3_GlobalState.hpp"

#include "gui_internal.hpp"

namespace SIM::GUI {

void DebugGraphicsStatsMain(bool * openState) {
    auto& g3State = SIM::G3::GetGlobalState();
    ImGui::Begin("Graphics Stats", openState);

    float renderTimeMs = static_cast<float>(SIM_GetRenderFrameTime()) / 1000000.0f;
    ImGui::Text("Render time: %.3fms", renderTimeMs);

    float frameTimeMs = static_cast<float>(SIM_GetFullFrameTime()) / 1000000.0f;
    ImGui::Text("%.0ffps", 1000.0f / frameTimeMs);

    ImGui::Text("Draws this frame: %d", g3State.GetDrawCallCountThisFrame());

    ImGui::End();
}

}