#pragma once
#include "game/interface/menus/gamemenubase.h"

class UIMessage;

class SafeZoneMenu : public GameMenuBase {
public:
    SafeZoneMenu(const UIMessage &);
    virtual ~SafeZoneMenu() {}
};
