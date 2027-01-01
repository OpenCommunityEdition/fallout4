#pragma once
#include "game/interface/uimessagedata.h"

class MainMenu;

namespace nsMainMenu {

class DeviceSelectCallback : public IMessageBoxCallback {
public:
    virtual void operator()(char);
};

class NoDurangoUserSignedInCallback : public IMessageBoxCallback {
public:
    NoDurangoUserSignedInCallback();
    virtual void operator()(char);
};

struct DLCChanged_ConfirmResetCallback : public IMessageBoxCallback {
    DLCChanged_ConfirmResetCallback(MainMenu * apThisMenu);
    virtual void operator()(char acButtonPressed);
    MainMenu * pThisMenu;  // 0x10
};

}  // namespace nsMainMenu
