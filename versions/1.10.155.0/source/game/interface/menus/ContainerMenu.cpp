#include <float.h>
#include "bsmain/xinisetting.h"
#include "bssystem/bstsmartpointer.h"
#include "game/interface/menus/containermenu.local.h"
#include "game/interface/menus/containermenubase.h"
#include "game/interface/uimessagedata.h"
#include "shared/tesforms/objects/tesobject.h"

SettingT<INISettingCollection> fPackratRatio("fPackratRatio:Interface", FLT_MAX);

namespace nsContainerMenu {

ConfirmTakeAllTheThingsCallback::ConfirmTakeAllTheThingsCallback(ContainerMenuBase *apThisMenu) : pThisMenu(apThisMenu) {}

BatteryCollector::Data::Data(unsigned int auiCount, TESBoundObject *apObj, unsigned int auiStackID) : uiCount(auiCount), pObj(apObj), uiStackID(auiStackID) {}

CanPickPocketAliasChecker::CanPickPocketAliasChecker() : bCanPickPocket(true) {}

bool CanPickPocketAliasChecker::QCanPickpocket() const {
    return bCanPickPocket;
}

}  // namespace nsContainerMenu

SettingT<INISettingCollection> uConfirmContainerTakeAllMinimumItems("uConfirmContainerTakeAllMinimumItems:Interface", 11u);
