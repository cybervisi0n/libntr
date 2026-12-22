#include "simulator/sim.h"
#include "simulator/sim_gui.hpp"

#include "simulator/imgui/imgui.hpp"
#include "simulator/sim_fs_LayeredFsManager.hpp"

#include "gui_internal.hpp"

namespace SIM::GUI {

void AppModsMain() {
    ImGui::SeparatorText("LayeredFS");
    auto& layeredFs = SIM::FS::GetLayeredFsManager();
    ImGui::Text("%d %s loaded", layeredFs.GetEnabledModCount(), layeredFs.GetEnabledModCount() == 1 ? "mod" : "mods");
    if(layeredFs.GetModCount() == 0) {
        ImGui::TextWrapped("Copy LayeredFS mods to 'mods' folder.");
    }
    ImGui::BeginTable("modsPicker", 5, 
        ImGuiTableFlags_RowBg |
        ImGuiTableFlags_SizingStretchSame
    );

    ImGui::TableSetupColumn("Load Order", 0, 1.0f);
    ImGui::TableSetupColumn("Mod Name", 0, 5.0f);
    ImGui::TableSetupColumn("Up", 0, 1.0f);
    ImGui::TableSetupColumn("Down", 0, 1.0f);
    ImGui::TableSetupColumn("Enabled", 0, 1.0f);

    int loadIdx = 0;
    for(size_t i = 0; i < layeredFs.GetModCount(); i++) {
        ImGui::TableNextColumn();
        auto mod = layeredFs.GetMod(i);
        if(!mod) {
            break;
        }

        if(mod->GetEnabled()) {
            ImGui::Text("[%d]", loadIdx);
            loadIdx++;
        }


        ImGui::TableNextColumn();
        ImGui::Text(mod->GetFolderName().c_str());

        ImGui::TableNextColumn();
        if(i > 0) {
            ImGui::PushID(3*i);
            if(ImGui::Button("Up")) {
                layeredFs.SwapModOrder(i, i-1);
            }
            ImGui::PopID();
        }


        ImGui::TableNextColumn();
        if(i < layeredFs.GetModCount() - 1) {
            ImGui::PushID(3*i + 1);
            if(ImGui::Button("Down")) {
                layeredFs.SwapModOrder(i, i + 1);
            }
            ImGui::PopID();
        }


        ImGui::TableNextColumn();
        ImGui::PushID(3*i + 2);
        bool enabled = mod->GetEnabled();
        if(ImGui::Checkbox("", &enabled)) {
            mod->SetEnabled(enabled);
            layeredFs.Refresh();
        }
        ImGui::PopID();
    }

    ImGui::EndTable();

}

}