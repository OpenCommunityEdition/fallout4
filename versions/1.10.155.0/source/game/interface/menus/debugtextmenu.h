#pragma once
#include "game/interface/menus/gamemenubase.h"

class BSFixedString;
class UIMessage;

class DebugTextMenu : public GameMenuBase {
public:
    DebugTextMenu(const UIMessage &);
    virtual bool OnButtonEventRelease(const BSFixedString &arEventName);
};
