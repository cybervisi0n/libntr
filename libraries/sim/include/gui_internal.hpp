#ifndef LIBNTR_SIM_GUI_INTERNAL_HPP
#define LIBNTR_SIM_GUI_INTERNAL_HPP

namespace SIM::GUI {
// Main menu tabs (optimized for use of a gamepad)
void AppConfigMain();
void AppModsMain();
void AppNetMain();
void AppPadMain();
void AppDebugMain();
void AppInfoMain();

// Debug menus (generally open in separate windows)
void DebugGraphicsStatsMain(bool * openState);
void DebugTextureCacheViewerMain(bool * openState);

// Other stuff
bool GetDebugWindowsPinned();
void ShowPinnedDebugWindows();
}

#endif