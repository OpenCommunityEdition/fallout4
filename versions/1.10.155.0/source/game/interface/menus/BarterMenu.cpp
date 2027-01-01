#include "bssystem/bstsmartpointer.h"
#include "game/interface/menus/bartermenu.h"
#include "game/interface/menus/bartermenu.local.h"
#include "game/interface/uimessagedata.h"

OpenBarterMenuMessage::~OpenBarterMenuMessage() {}

namespace nsBarterMenu {

ConfirmInvestmentCallback::ConfirmInvestmentCallback(BarterMenu *apThisMenu, unsigned int aNumCaps) : pThisMenu(apThisMenu), NumCaps(aNumCaps) {}

}  // namespace nsBarterMenu
