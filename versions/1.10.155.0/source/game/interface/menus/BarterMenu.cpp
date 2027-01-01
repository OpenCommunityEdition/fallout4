#include "bsmain/bspointerhandle.h"
#include "bsmenu/bsmenuenums.h"
#include "bsmenu/components/bsgfxshaderfxtarget.h"
#include "bsmenu/uimessagequeue.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/interface/menus/bartermenu.h"
#include "game/interface/menus/bartermenu.local.h"
#include "game/interface/menus/containermenubase.h"
#include "game/interface/uimessagedata.h"
#include "shared/tesforms/world/tesobjectrefr.h"

namespace InterfaceStrings { const BSFixedString &QBarterMenu(); }

OpenBarterMenuMessage::~OpenBarterMenuMessage() {}

namespace nsBarterMenu {

ValidFunc::ValidFunc(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahInventoryRef, Actor *apVendor,
                     ContainerMenuBase &arMenu) : ContainerMenuBase::IValidFunc(ahInventoryRef, arMenu), pVendor(apVendor) {}

VendorCapsTooLowCallback::VendorCapsTooLowCallback(BarterMenu *apThisMenu) : pThisMenu(apThisMenu) {}

void VendorCapsTooLowCallback::operator()(char acButtonPressed) {
    if (acButtonPressed == 0)
        pThisMenu->CompleteTrade();
    pThisMenu->SetMessageBoxMode(false);
    pThisMenu->SetConfirmingTrade(false);
}

CancelTradeInProgressCallback::CancelTradeInProgressCallback(BarterMenu *apThisMenu) : pThisMenu(apThisMenu) {}

void CancelTradeInProgressCallback::operator()(char acButtonPressed) {
    if (acButtonPressed == 0)
        pThisMenu->ClearTradingData();
    pThisMenu->SetMessageBoxMode(false);
}

ConfirmTradeCallback::ConfirmTradeCallback(BarterMenu *apThisMenu) : pThisMenu(apThisMenu) {}

void ConfirmTradeCallback::operator()(char acButtonPressed) {
    if (acButtonPressed == 0)
        pThisMenu->CompleteTrade();
    pThisMenu->SetMessageBoxMode(false);
    pThisMenu->SetConfirmingTrade(false);
}

HideMenuCallback::HideMenuCallback(BarterMenu *apThisMenu) : pThisMenu(apThisMenu) {}

void HideMenuCallback::operator()(char acButtonPressed) {
    if (acButtonPressed == 0)
        UIMessageQueue::QInstance().AddMessage(InterfaceStrings::QBarterMenu(), UIMT_HIDE);
    pThisMenu->SetMessageBoxMode(false);
    pThisMenu->SetConfirmingTrade(false);
}

ConfirmInvestmentCallback::ConfirmInvestmentCallback(BarterMenu *apThisMenu, unsigned int aNumCaps) : pThisMenu(apThisMenu),
                                                     NumCaps(aNumCaps) {}

void ConfirmInvestmentCallback::operator()(char acButtonPressed) {
    if (acButtonPressed == 0)
        pThisMenu->CompleteInvestment(NumCaps);
    pThisMenu->SetMessageBoxMode(false);
}

}  // namespace nsBarterMenu

bool BarterMenu::GetDisplayBarterValues() const {
    return true;
}

void BarterMenu::SetMenuSuppressed(bool aSuppressed) {
    ContainerMenuBase::SetMenuSuppressed(aSuppressed);
    pCapsTransferBackground_mc->SetBackgroundEnabled(!aSuppressed);
}
