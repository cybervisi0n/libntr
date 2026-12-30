#include "simulator/sim.h"
#include "simulator/sim_gui.hpp"

#include <algorithm>
#include <vector>

#include "simulator/imgui/imgui.hpp"

#include "simulator/sim_g3_GlobalState.hpp"

#include "gui_internal.hpp"

namespace SIM::GUI {

static constexpr auto FpsGraphFrames = 240;

static std::vector<float> sFpsValues = {};
static std::vector<float> sRenderTimeValues = {};
static std::vector<float> sDrawCountValues = {};

static void LogValue(std::vector<float>& vec, float value) {
    vec.push_back(value);
    if(vec.size() > FpsGraphFrames) {
        vec.erase(vec.begin());
    }
}

static void PlotGraph(std::vector<float>& vec, const char * id, const char * label) {
    ImGui::PushID(id);
    ImGui::PlotLines("", vec.data(), vec.size(), 0, label, FLT_MAX, FLT_MAX, ImVec2(ImGui::GetWindowSize().x - 20, 75));
    ImGui::PopID();
}

void DebugGraphicsStatsMain(bool * openState) {
    auto& g3State = SIM::G3::GetGlobalState();
    ImGui::Begin("Graphics Stats", openState);

    float frameTimeMs = static_cast<float>(SIM_GetFullFrameTime()) / 1000000.0f;
    float fps = 1000.0f / frameTimeMs;
    LogValue(sFpsValues, fps);
    char fpsStringBuf[16]= {0};
    snprintf(fpsStringBuf, 15, "%.02f fps", fps);
    PlotGraph(sFpsValues, "framerateGraph", fpsStringBuf);

    float renderTimeMs = static_cast<float>(SIM_GetRenderFrameTime()) / 1000000.0f;
    LogValue(sRenderTimeValues, renderTimeMs);
    char renderTimeStringBuf[32] = {0};
    snprintf(renderTimeStringBuf, 31, "Render %.02fms", renderTimeMs);
    PlotGraph(sRenderTimeValues, "renderTimeGraph", renderTimeStringBuf);

    int drawCount = g3State.GetDrawCallCountThisFrame();
    LogValue(sDrawCountValues, drawCount);
    char drawCountStringBuf[32] = {0};
    snprintf(drawCountStringBuf, 31, "%d G3 drawcalls", drawCount);
    PlotGraph(sDrawCountValues, "drawCountGraph", drawCountStringBuf);

    ImGui::End();
}

}