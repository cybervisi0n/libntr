#include "sim_TouchCursor.hpp"

#include "simulator/sim.h"
#include "simulator/sim_GraphicsBackendManager.hpp"

#include <SDL2/SDL.h>

static SIM::TouchCursor sTouchCursor;

namespace SIM {

TouchCursor::TouchCursor() {}
TouchCursor::~TouchCursor() {}

void TouchCursor::DeltaX(int x) {
    mX = mX + x;
}

void TouchCursor::DeltaY(int y) {
    mY = mY + y;
}

void TouchCursor::Init() {
    GetGraphicsBackendManager().GetBackend()->InitTouchCursor();
}

void TouchCursor::Draw() {
    // Get the touch panel coordinates 
    const u32 * touchPanelCoords = SIM_GetTouchPanelCoords();
    /* u32[4] = top left (x,y) bottom right (x,y)*/

    // Limit coords to inside the touch panel
    if(mX < (int)touchPanelCoords[0]) {
        mX = touchPanelCoords[0];
    }

    if(mY < (int)touchPanelCoords[1]) {
        mY = touchPanelCoords[1];
    }

    if(mX > (int)touchPanelCoords[2]) {
        mX = touchPanelCoords[2];
    }

    if(mY > (int)touchPanelCoords[3]) {
        mY = touchPanelCoords[3];
    }

    GetGraphicsBackendManager().GetBackend()->DrawTouchCursor(mX, mY);
}



TouchCursor& GetTouchCursor() {
    return sTouchCursor;
}

}