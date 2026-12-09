#include "simulator/sim.h"
#include "simulator/sim_gui.hpp"

#include "simulator/imgui/imgui.hpp"
#include "simulator/config/sim_config.h"

#include "gui_internal.hpp"
#include "gui_utils.hpp"

#include <format>
#include <string>
#include <SDL2/SDL.h>

#include <nitro/types.h>

namespace SIM::GUI {

static constexpr ImVec2 BtnSize = {50, 20};

static SIM_config_type * sConfig;
static bool sConfigChanged = false;
static bool sInitialized = false;

static void SetKeyConfig(int& config) {
    SDL_Event Event;
    while(true) {
        while( SDL_PollEvent(&Event)) {
            if(Event.type == SDL_KEYDOWN)
            {
                config = Event.key.keysym.sym;
                return;
            }
        }
    }
}

static void SetJoystickKeyConfig(int& config) {
    SDL_Event Event;
    while(true) {
        while( SDL_PollEvent(&Event)) {
            if(Event.type == SDL_JOYBUTTONDOWN)
            {
                config = Event.jbutton.button;
                return;
            }
            if(Event.type == SDL_JOYHATMOTION && Event.jhat.value != SDL_HAT_CENTERED)
            {
                config = Event.jhat.value | SIM_CONFIG_JOY_HAT_MASK;
                return;
            }
            if(Event.type == SDL_JOYAXISMOTION)
            {
                if(Event.jaxis.value > sConfig->padSettings.joyAxisDeadzone
                || Event.jaxis.value < (sConfig->padSettings.joyAxisDeadzone*-1)) {
                    if(Event.jaxis.value > 0) {
                        config = Event.jaxis.axis | SIM_CONFIG_JOY_AXIS_PLUS_MASK;
                    } else {
                        config = Event.jaxis.axis | SIM_CONFIG_JOY_AXIS_MINUS_MASK;
                    }
                    return;
                }
            }
        }
    }
}

static std::string GetJoystickKeyName(int key) {
    std::string ret = "";
    if(key == -1) {
        ret = "";
    } else if(key & SIM_CONFIG_JOY_HAT_MASK) {
        ret = std::format("Hat {}", key & ~(SIM_CONFIG_JOY_HAT_MASK));
    } else if(key & SIM_CONFIG_JOY_AXIS_MINUS_MASK) {
        ret = std::format("Axis {}-", key & ~(SIM_CONFIG_JOY_AXIS_MINUS_MASK));
    } else if(key & SIM_CONFIG_JOY_AXIS_PLUS_MASK){
        ret = std::format("Axis {}+", key & ~(SIM_CONFIG_JOY_AXIS_PLUS_MASK));
    } else {
        ret = std::format("{}", key);
    }

    return ret;
}

static void KeySettingButton(const char * keyName, int btnId, int& key) {
    ImGui::Text(keyName);
    ImGui::SameLine(0.0f, 1.0f);
    ImGui::PushID(btnId);
    if(ImGui::Button(SDL_GetKeyName(key), BtnSize)) {
        SetKeyConfig(key);
        sConfigChanged = true;
    }
    ImGui::PopID();
}

static void JoystickKeySettingButton(const char * keyName, int btnId, int& key) {
    ImGui::Text(keyName);
    ImGui::SameLine(0.0f, 1.0f);
    ImGui::PushID(btnId);
    auto buttonName = GetJoystickKeyName(key);
    if(ImGui::Button(buttonName.c_str(), BtnSize)) {
        SetJoystickKeyConfig(key);
        sConfigChanged = true;
    }
    ImGui::PopID();
}

void AppPadInit() {
    sConfig = SIM_GetConfigPtr();
    sInitialized = true;
}

void AppPadMain() {
    if(!sInitialized) {
        AppPadInit();
    }
    bool configChanged = false;
    int screenLayout = sConfig->screenLayout;
    bool swapScreens = sConfig->swapScreens;
    int vSyncInterval = sConfig->vsyncInterval;
    bool frameLimit = sConfig->capFrameRate;
    bool fullScreen = sConfig->fullScreen;

    ImGui::Text("Keyboard");
    ImGui::Columns(2, "padKeyboard", true);

    KeySettingButton("A   ", 1, sConfig->padSettings.aKey);
    KeySettingButton("B   ", 2, sConfig->padSettings.bKey);
    KeySettingButton("X   ", 3, sConfig->padSettings.xKey);
    KeySettingButton("Y   ", 4, sConfig->padSettings.yKey);
    KeySettingButton("L   ", 5, sConfig->padSettings.lKey);
    KeySettingButton("R   ", 6, sConfig->padSettings.rKey);
    KeySettingButton("GUI ", 7, sConfig->padSettings.guiKey);
    KeySettingButton("Frame Cap Hold ", 8, sConfig->padSettings.frameCapKey);
    KeySettingButton("Frame Cap Toggle ", 9, sConfig->padSettings.frameCapToggleKey);

    ImGui::NextColumn();

    KeySettingButton("Up     ", 10,  sConfig->padSettings.upKey);
    KeySettingButton("Down   ", 11,  sConfig->padSettings.downKey);
    KeySettingButton("Left   ", 12,  sConfig->padSettings.leftKey);
    KeySettingButton("Right  ", 13, sConfig->padSettings.rightKey);
    KeySettingButton("Start  ", 14, sConfig->padSettings.startKey);
    KeySettingButton("Select ", 15, sConfig->padSettings.selectKey);
    KeySettingButton("Swap Screens ", 42, sConfig->padSettings.swapScreensKey);

    ImGui::Columns(1, "pad2", false);
    ImGui::Separator();
    ImGui::Text("Gamepad");
    ImGui::Columns(2, "padJoystick", true);

    JoystickKeySettingButton("A   ", 16, sConfig->padSettings.aJoyKey);
    JoystickKeySettingButton("B   ", 17, sConfig->padSettings.bJoyKey);
    JoystickKeySettingButton("X   ", 18, sConfig->padSettings.xJoyKey);
    JoystickKeySettingButton("Y   ", 19, sConfig->padSettings.yJoyKey);
    JoystickKeySettingButton("L   ", 20, sConfig->padSettings.lJoyKey);
    JoystickKeySettingButton("R   ", 21, sConfig->padSettings.rJoyKey);
    JoystickKeySettingButton("GUI ", 22, sConfig->padSettings.guiJoyKey);

    ImGui::NextColumn();

    JoystickKeySettingButton("Up     ", 23, sConfig->padSettings.upJoyKey);
    JoystickKeySettingButton("Down   ", 24, sConfig->padSettings.downJoyKey);
    JoystickKeySettingButton("Left   ", 25, sConfig->padSettings.leftJoyKey);
    JoystickKeySettingButton("Right  ", 26, sConfig->padSettings.rightJoyKey);
    JoystickKeySettingButton("Start  ", 27, sConfig->padSettings.startJoyKey);
    JoystickKeySettingButton("Select ", 28, sConfig->padSettings.selectJoyKey);
    JoystickKeySettingButton("Touch  ", 28, sConfig->padSettings.touchJoyKey);

    ImGui::Columns(1, "pad3", false);
    ImGui::Separator();
    ImGui::Text("Gamepad Alternate");
    ImGui::Columns(2, "padJoystickAlt", true);

    JoystickKeySettingButton("A   ", 29, sConfig->padSettings.aJoyKeyAlt);
    JoystickKeySettingButton("B   ", 30, sConfig->padSettings.bJoyKeyAlt);
    JoystickKeySettingButton("X   ", 31, sConfig->padSettings.xJoyKeyAlt);
    JoystickKeySettingButton("Y   ", 32, sConfig->padSettings.yJoyKeyAlt);
    JoystickKeySettingButton("L   ", 33, sConfig->padSettings.lJoyKeyAlt);
    JoystickKeySettingButton("R   ", 34, sConfig->padSettings.rJoyKeyAlt);
    JoystickKeySettingButton("GUI ", 35, sConfig->padSettings.guiJoyKeyAlt);

    ImGui::NextColumn();

    JoystickKeySettingButton("Up     ", 36, sConfig->padSettings.upJoyKeyAlt);
    JoystickKeySettingButton("Down   ", 37, sConfig->padSettings.downJoyKeyAlt);
    JoystickKeySettingButton("Left   ", 38, sConfig->padSettings.leftJoyKeyAlt);
    JoystickKeySettingButton("Right  ", 39, sConfig->padSettings.rightJoyKeyAlt);
    JoystickKeySettingButton("Start  ", 40, sConfig->padSettings.startJoyKeyAlt);
    JoystickKeySettingButton("Select ", 41, sConfig->padSettings.selectJoyKeyAlt);

    ImGui::Columns(1, "pad4", false);

    if(sConfigChanged) {
        SIM_Config_SaveConfigFile(sConfig);
    }
}

}