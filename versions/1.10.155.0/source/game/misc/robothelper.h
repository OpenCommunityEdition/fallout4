#pragma once
#include "bscore/bstevent.h"

class MenuOpenCloseEvent;

namespace RobotMemoryPath {

struct WaitForMainMenu : public BSTEventSink<MenuOpenCloseEvent> {
    WaitForMainMenu() {
        cCOCLocation[0] = 0;
        cPathToRef[0] = 0;
    }
    virtual BSEventNotifyControl ProcessEvent(const MenuOpenCloseEvent &arEvt, BSTEventSource<MenuOpenCloseEvent> *apSrc);
    char cCOCLocation[512];
    char cPathToRef[512];
    char cTestName[512];
};

}  // namespace RobotMemoryPath
