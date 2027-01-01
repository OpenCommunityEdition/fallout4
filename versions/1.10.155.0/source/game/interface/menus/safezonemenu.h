#pragma once
#include "game/interface/menus/gamemenubase.h"

class UIMessage;

extern char g_pSafeZoneMenuNameA[];

class SafeZoneMenu : public GameMenuBase {
public:
    SafeZoneMenu(const UIMessage &);
    virtual ~SafeZoneMenu() {}
};
