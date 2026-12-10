#include "simulator/sim.h"
#include "simulator/sim_Ctrdg.hpp"
#include "simulator/sim_gui.hpp"

#include "simulator/imgui/imgui.hpp"
#include "simulator/config/sim_config.h"
#include "simulator/sim_ctrdg.h"

#include "gui_internal.hpp"
#include "gui_utils.hpp"

#include <algorithm>
#include <cstdio>
#include <cstring>
#include <SDL2/SDL.h>

#include <nitro/math/crc.h>

namespace SIM::GUI {

static constexpr ImVec2 s_btnSize = {50, 20};
static constexpr u8 MinMasterVolume = 0;
static constexpr u8 MaxMasterVolume = 127;
static constexpr u8 MinInternalRes = 1;
static constexpr u8 MaxInternalRes = 20;

// Time conversions for RTC
static constexpr auto SecondsPerMinute = 60;
static constexpr auto MinutesPerHour = 60;
static constexpr auto SecondsPerHour = MinutesPerHour * SecondsPerMinute;
static constexpr auto HoursPerDay = 24;
static constexpr auto SecondsPerDay = SecondsPerHour * HoursPerDay;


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
static char sPrimaryDnsBuf[16] = {0};
static char sSecondaryDnsBuf[16] = {0};
static bool sWfcErased = false;

static bool IsLeapYear(int year) {
    return ((year % 4 == 0) && (year % 100 == 0) && (year % 400 == 0));
}

static int DaysInMonth(int month, int year) {
    int result = 0;
    switch(month) {
        case 1:
        case 3:
        case 5:
        case 7:
        case 8:
        case 10:
        case 12:
            result = 31;
            break;
        case 4:
        case 6:
        case 9:
        case 11:
            result = 30;
            break;
        case 2:
            result = IsLeapYear(year) ? 29 : 28;
            break;
        default:
            break;
    }

    return result;
}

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

void AppConfigInit() {
    sConfig = SIM_GetConfigPtr();
    strncpy(sPrimaryDnsBuf, sConfig->primaryDns, sizeof(sPrimaryDnsBuf) - 1);
    strncpy(sSecondaryDnsBuf, sConfig->secondaryDns, sizeof(sSecondaryDnsBuf) - 1);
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

    ImGui::SeparatorText("RTC");

    int rtcOffsetChange = 0;

    struct tm * timeinfo;
    time_t currentTime = time( NULL );
    currentTime += sConfig->rtcOffset;
    timeinfo = localtime( &currentTime );

    // Month slash Day slash Year {break} hour colon minute colon second
    ImGui::BeginTable("datePicker", 11);

    for(int i=0; i<5; i++) {
        ImGui::TableNextColumn();
        ImGui::PushID(i);
        if(ImGui::Button("+")) {
            configChanged = true;
            switch(i) {
                case 0: // month
                    rtcOffsetChange = DaysInMonth(timeinfo->tm_mon + 1, timeinfo->tm_year + 1900) * SecondsPerDay;
                    break;
                case 1: // day
                    rtcOffsetChange = SecondsPerDay;
                    break;
                case 2: // year
                    rtcOffsetChange = IsLeapYear(timeinfo->tm_year + 1900) ? 366 * SecondsPerDay : 365 * SecondsPerDay;
                    break;
                case 3: // hour
                    rtcOffsetChange = SecondsPerHour;
                    break;
                case 4: // minute
                    rtcOffsetChange = SecondsPerMinute;
                    break;
                default:
                    break;
            }
        }
        ImGui::PopID();
        ImGui::TableNextColumn();
    }

    ImGui::TableNextRow();

    ImGui::TableNextColumn();
    ImGui::Text("%d", timeinfo->tm_mon + 1);
    ImGui::TableNextColumn();
    ImGui::Text("/");
    ImGui::TableNextColumn();
    ImGui::Text("%d", timeinfo->tm_mday);
    ImGui::TableNextColumn();
    ImGui::Text("/");
    ImGui::TableNextColumn();
    ImGui::Text("%d", timeinfo->tm_year + 1900);
    ImGui::TableNextColumn();
    ImGui::TableNextColumn();
    ImGui::Text("%02d", timeinfo->tm_hour);
    ImGui::TableNextColumn();
    ImGui::Text(":");
    ImGui::TableNextColumn();
    ImGui::Text("%02d", timeinfo->tm_min);
    ImGui::TableNextColumn();
    ImGui::Text(":");
    ImGui::TableNextColumn();
    ImGui::Text("%02d", timeinfo->tm_sec);

    ImGui::TableNextRow();

    for(int i=0; i<5; i++) {
        ImGui::TableNextColumn();
        ImGui::PushID(i + 5);
        if(ImGui::Button("-")) {
            configChanged = true;
            switch(i) {
                case 0: // month
                    rtcOffsetChange = DaysInMonth(timeinfo->tm_mon + 1, timeinfo->tm_year + 1900) * -SecondsPerDay;
                    break;
                case 1: // day
                    rtcOffsetChange = -SecondsPerDay;
                    break;
                case 2: // year
                    rtcOffsetChange = IsLeapYear(timeinfo->tm_year + 1900) ? 366 * SecondsPerDay : 365 * -SecondsPerDay;
                    break;
                case 3: // hour
                    rtcOffsetChange = -SecondsPerHour;
                    break;
                case 4: // minute
                    rtcOffsetChange = -SecondsPerMinute;
                    break;
                default:
                    break;
            }
        }
        ImGui::PopID();
        ImGui::TableNextColumn();
    }

    ImGui::EndTable();

    if(ImGui::Button("Reset")) {
        sConfig->rtcOffset = 0;
        configChanged = true;
    }

    ImGui::SeparatorText("WFC");

    ImGui::PushID("dns1");
    ImGui::Text("Primary DNS:");
    ImGui::SameLine(0.0f, 4.0f);
    if(ImGui::InputText("", sPrimaryDnsBuf, sizeof(sPrimaryDnsBuf), 0, nullptr, nullptr)) {
        memset(sConfig->primaryDns, 0, sizeof(sConfig->primaryDns));
        strncpy(sConfig->primaryDns, sPrimaryDnsBuf, sizeof(sConfig->primaryDns) - 1);
        configChanged = true;
    }
    ImGui::PopID();

    ImGui::PushID("dns2");
    ImGui::Text("Secondary DNS:");
    ImGui::SameLine(0.0f, 4.0f);
    if(ImGui::InputText("", sSecondaryDnsBuf, sizeof(sSecondaryDnsBuf), 0, nullptr, nullptr)) {
        memset(sConfig->secondaryDns, 0, sizeof(sConfig->secondaryDns));
        strncpy(sConfig->secondaryDns, sSecondaryDnsBuf, sizeof(sConfig->secondaryDns) - 1);
        configChanged = true;
    }
    ImGui::PopID();

    if(ImGui::Button("Erase WFC Data", {140, 20})) {
        sWfcErased = EraseWfcData();
    }
    if(sWfcErased) {
        ImGui::SameLine(0.0f, 6.0f);
        ImGui::Text("WFC data erased, restart the game.");
    }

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

        sConfig->rtcOffset += rtcOffsetChange;

        SIM_Config_SaveConfigFile(sConfig);
    }
}

}