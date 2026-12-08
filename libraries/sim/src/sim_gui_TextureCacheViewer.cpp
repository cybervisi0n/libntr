#include "simulator/sim.h"
#include "simulator/sim_gui.hpp"

#include <algorithm>

#include "simulator/imgui/imgui.hpp"

#include "simulator/sim_g3_GlobalState.hpp"

#include "gui_internal.hpp"

namespace SIM::GUI {

static constexpr auto TextureDisplaySize = 64;
static constexpr auto TextureDisplayPadding = 3;

void DebugTextureCacheViewerMain(bool * openState) {
    ImGui::Begin("Texture Cache Viewer", openState);

    int windowWidth = ImGui::GetWindowWidth();
    int texturesPerRow = std::max<int>(windowWidth / (TextureDisplaySize + TextureDisplayPadding), 1);

    auto& g3State = SIM::G3::GetGlobalState();

    auto& textureCache = g3State.GetTextureCache();


    auto textureCount = textureCache.GetTextureCount();

    ImGui::Text("Textures: %d", textureCount);

    int row = 0;
    for(size_t i=0; i<textureCount; i++) {
        const auto texture = textureCache.GetTextureByIndex(i);
        if(texture == nullptr) {
            break;
        }

        ImTextureID imguiId = (ImTextureID)texture->GetId();
        int width = texture->GetWidth();
        int height = texture->GetHeight();

        // keep the aspect ratio but scale to a max of 64x64
        float aspectRatio = (float)width / (float)height;

        if(aspectRatio > 1.0f) {
            width = 64;
            height = (int)(64.0f / aspectRatio);
        } else {
            height = 64;
            width = (int)(64.0f * aspectRatio);
        }
        ImGui::Image(imguiId, ImVec2(width, height));
        if((i+1) % texturesPerRow != 0) {
            ImGui::SameLine((float)((TextureDisplaySize + TextureDisplayPadding) * ((i+1) % texturesPerRow)) + ImGui::GetStyle().FramePadding.x, 0.0f);
        } else {
            row++;
        }
    }

    ImGui::End();
}

}