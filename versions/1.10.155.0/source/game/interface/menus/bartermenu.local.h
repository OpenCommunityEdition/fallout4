#pragma once
#include "game/interface/menus/containermenubase.h"
#include "game/interface/uimessagedata.h"

class Actor;
class BGSInventoryItem;
class BarterMenu;
class TESObjectREFR;
template <class T, class U> class BSPointerHandle;
template <int T, int U> class BSUntypedPointerHandle;
namespace nsBarterMenu { class ValidFunc; }

namespace nsBarterMenu {

class ValidFunc : public ContainerMenuBase::IValidFunc {
public:
    ValidFunc(const nsBarterMenu::ValidFunc &);
    ValidFunc(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahInventoryRef, Actor * apVendor, ContainerMenuBase & arMenu);
    virtual bool operator()(const BGSInventoryItem & arItem, unsigned int aStackID) const;
    nsBarterMenu::ValidFunc & operator=(const nsBarterMenu::ValidFunc &);
    Actor * pVendor;  // 0x18
};

class VendorCapsTooLowCallback : public IMessageBoxCallback {
public:
    VendorCapsTooLowCallback(BarterMenu * apThisMenu);
    virtual void operator()(char acButtonPressed);
    BarterMenu * pThisMenu;  // 0x10
};

class CancelTradeInProgressCallback : public IMessageBoxCallback {
public:
    CancelTradeInProgressCallback(BarterMenu * apThisMenu);
    virtual void operator()(char acButtonPressed);
    BarterMenu * pThisMenu;  // 0x10
};

class ConfirmTradeCallback : public IMessageBoxCallback {
public:
    ConfirmTradeCallback(BarterMenu * apThisMenu);
    virtual void operator()(char acButtonPressed);
    BarterMenu * pThisMenu;  // 0x10
};

class HideMenuCallback : public IMessageBoxCallback {
public:
    HideMenuCallback(BarterMenu * apThisMenu);
    virtual void operator()(char acButtonPressed);
    BarterMenu * pThisMenu;  // 0x10
};

class ConfirmInvestmentCallback : public IMessageBoxCallback {
public:
    ConfirmInvestmentCallback(BarterMenu * apThisMenu, unsigned int aNumCaps);
    virtual void operator()(char acButtonPressed);
    BarterMenu * pThisMenu;  // 0x10
    unsigned int NumCaps;  // 0x18
};

}  // namespace nsBarterMenu
