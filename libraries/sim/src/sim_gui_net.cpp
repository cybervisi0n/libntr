#include "simulator/sim.h"
#include "simulator/sim_gui.hpp"
#include "simulator/sim_net.h"

#include "simulator/imgui/imgui.hpp"
#include "simulator/config/sim_config.h"

#include "gui_internal.hpp"

#include <cstdio>
#include <cstring>
#include <format>
#include <string>
#include <SDL2/SDL.h>

#include <nitro/math/crc.h>

namespace SIM::GUI {

static constexpr ImVec2 BtnSize = {100, 20};
static char sHostBuf[16] = {0};
static char sPrimaryDnsBuf[16] = {0};
static char sSecondaryDnsBuf[16] = {0};
static SIM_config_type * sConfig;
static bool sInitialized = false;
static bool sWfcErased = false;

static bool EraseWfcData()
{
    FILE * f = fopen("firmware.bin", "r+b");
    if(!f) {
        return false;
    }
    u8 header[0x22];
    if(fread(header, 1, sizeof(header), f) != sizeof(header)) {
        fclose(f);
        return false;
    }
    u32 userSettingsOffset = ((u32)header[0x20] | ((u32)header[0x21] << 8)) * 8;
    if(userSettingsOffset < 0x400) {
        fclose(f);
        return false;
    }
    u32 wfcBase = userSettingsOffset - 0x400;
    MATHCRC16Table crcTable;
    MATH_CRC16InitTable(&crcTable);
    for(int p = 0; p < 2; p++) {
        u8 page[0x100];
        long pageOffset = (long)(wfcBase + p * 0x100);
        if(fseek(f, pageOffset, SEEK_SET) != 0 || fread(page, 1, sizeof(page), f) != sizeof(page)) {
            fclose(f);
            return false;
        }
        memset(&page[0xF0], 0, 14);
        u16 crc = MATH_CalcCRC16(&crcTable, page, 0xFE);
        page[0xFE] = (u8)(crc & 0xFF);
        page[0xFF] = (u8)((crc >> 8) & 0xFF);
        if(fseek(f, pageOffset, SEEK_SET) != 0 || fwrite(page, 1, sizeof(page), f) != sizeof(page)) {
            fclose(f);
            return false;
        }
    }
    fclose(f);
    return true;
}

static const char * NetStateToString(SIM_Net_State_t state)
{
    switch(state) {
        default:
        case SIM_NET_STATE_UNINITIALIZED:
            return "Uninitialized";
        case SIM_NET_STATE_DISCONNECTED:
            return "Idle";
        case SIM_NET_STATE_HOST:
            return "Hosting";
        case SIM_NET_STATE_CLIENT:
            return "Client Connected";
    }
}

void AppNetInit() {
    sConfig = SIM_GetConfigPtr();
    strncpy(sHostBuf, sConfig->netSettings.serverIp, 15);
    strncpy(sPrimaryDnsBuf, sConfig->netSettings.primaryDns, 15);
    strncpy(sSecondaryDnsBuf, sConfig->netSettings.secondaryDns, 15);
    sInitialized = true;
}

void AppNetMain() {
    //ImGui::Begin("Multiplayer", openState);
    if(!sInitialized) {
        AppNetInit();
    }

    #ifdef SDK_BUILD_PROSPERO
    ImGui::Text("Not currently supported on PS5");
    #else
    ImGui::SeparatorText("LAN Multiplayer");

    ImGui::PushID(1);
    ImGui::Text("Host:");
    ImGui::SameLine(0.0f, 1.0f);
    ImGui::InputText("", sHostBuf, sizeof(sHostBuf)-1, 0, nullptr, nullptr);
    ImGui::PopID();

    if(ImGui::Button("Connect", BtnSize)) {
        SIM_Net_StartClient(sHostBuf);
    }

    if(ImGui::Button("Start Host", BtnSize)) {
        SIM_Net_StartHost();
    }

    ImGui::Text("State: %s", NetStateToString(SIM_Net_GetCurrentState()));

    ImGui::SeparatorText("Nintendo WFC");

    ImGui::PushID(2);
    ImGui::Text("Primary DNS:");
    ImGui::SameLine(0.0f, 4.0f);
    if(ImGui::InputText("", sPrimaryDnsBuf, sizeof(sPrimaryDnsBuf), 0, nullptr, nullptr)) {
        memset(sConfig->netSettings.primaryDns, 0, sizeof(sConfig->netSettings.primaryDns));
        strncpy(sConfig->netSettings.primaryDns, sPrimaryDnsBuf, sizeof(sConfig->netSettings.primaryDns) - 1);
        SIM_Config_SaveConfigFile(sConfig);
    }
    ImGui::PopID();

    ImGui::PushID(3);
    ImGui::Text("Secondary DNS:");
    ImGui::SameLine(0.0f, 4.0f);
    if(ImGui::InputText("", sSecondaryDnsBuf, sizeof(sSecondaryDnsBuf), 0, nullptr, nullptr)) {
        memset(sConfig->netSettings.secondaryDns, 0, sizeof(sConfig->netSettings.secondaryDns));
        strncpy(sConfig->netSettings.secondaryDns, sSecondaryDnsBuf, sizeof(sConfig->netSettings.secondaryDns) - 1);
        SIM_Config_SaveConfigFile(sConfig);
    }
    ImGui::PopID();

    if(ImGui::Button("Erase WFC Data", {140, 20})) {
        sWfcErased = EraseWfcData();
    }
    if(sWfcErased) {
        ImGui::SameLine(0.0f, 6.0f);
        ImGui::Text("WFC data erased, restart the game.");
    }

    if(SIM_Net_GetCurrentState() != SIM_NET_STATE_UNINITIALIZED) {
        std::string playerCountString = std::format("Players: {}", SIM_Net_GetPlayerCount());
        ImGui::Text(playerCountString.c_str());

        ImVec2 tableSize = {400, 800};
        ImGui::BeginTable("playersTable", 6, ImGuiTableFlags_SizingStretchSame, tableSize, 400);
        ImGui::TableHeader("Players");
        ImGui::TableSetupColumn("ID", 0, 0.1f);
        ImGui::TableSetupColumn("Status", 0, 0.2f);
        ImGui::TableSetupColumn("Username", 0, 0.5f);
        ImGui::TableSetupColumn("AID", 0, 0.1f);
        ImGui::TableSetupColumn("MPState", 0, 0.2f);
        ImGui::TableSetupColumn("GGID", 0, 0.2f);
        ImGui::TableHeadersRow();

        const SIM_Net_Player_t* playerList = SIM_Net_GetPlayerList();
        for(size_t i=0; i< SIM_NET_MAX_PLAYERS; i++) {
            ImGui::TableNextColumn();
            if(SIM_Net_GetCurrentPlayerID() == playerList[i].id) {
                ImGui::Text("%d*", playerList[i].id);
            } else {
                ImGui::Text("%d", playerList[i].id);
            }

            ImGui::TableNextColumn();
            const char * statusStr;
            switch(playerList[i].status) {
                default:
                case SIM_NET_PLAYERSTATUS_NONE:
                    statusStr = "None";
                    break;
                case SIM_NET_PLAYERSTATUS_DISCONNECTED:
                    statusStr = "Disconnected";
                    break;
                case SIM_NET_PLAYERSTATUS_CLIENT:
                    statusStr = "Client";
                    break;
                case SIM_NET_PLAYERSTATUS_HOST:
                    statusStr = "Host";
                    break;
            }
            ImGui::Text(statusStr);

            ImGui::TableNextColumn();
            ImGui::Text("%s", playerList[i].userName);
            ImGui::TableNextColumn();
            ImGui::Text("%d", playerList[i].aid);
            ImGui::TableNextColumn();
            const char * mpStateStr = "Off";
            if(playerList[i].mpState == SIM_NET_MPSTATE_PARENT) {
                mpStateStr = "Parent";
            } else if(playerList[i].mpState == SIM_NET_MPSTATE_CHILD) {
                mpStateStr = "Child";
            }
            ImGui::Text(mpStateStr);
            ImGui::TableNextColumn();
            ImGui::Text("%d", playerList[i].ggid);
        }
        ImGui::EndTable();
    }
    #endif

    //ImGui::End();
}

}