#include <float.h>
#include "bscore/bscoretypes.h"
#include "bsmain/bshandlerefobject.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/xinisetting.h"
#include "bsmenu/bsmenuenums.h"
#include "bsmenu/bsuimessagedata.h"
#include "bsmenu/uimessage.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/interface/menus/containermenu.h"
#include "game/interface/menus/containermenu.local.h"
#include "game/interface/menus/containermenubase.h"
#include "game/interface/uimessagedata.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/misc/handlemanager.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/world/tesobjectrefr.h"

namespace InterfaceStrings { const BSFixedString &QContainerMenu(); }
extern BSFixedString strTakeAllTheThings;
namespace PowerArmor { bool IsPowerArmorBattery(const TESBoundObject *); }

SettingT<INISettingCollection> fPackratRatio("fPackratRatio:Interface", FLT_MAX);

OpenContainerMenuMessage::OpenContainerMenuMessage(const OpenContainerMenuEventData &arOpenContainerData) :
                                                   OpenContainerData(arOpenContainerData) {}

const OpenContainerMenuEventData &OpenContainerMenuMessage::GetContainerMenuEventData(UIMessage &arMessage) {
    return static_cast<OpenContainerMenuMessage *>(arMessage.QData())->OpenContainerData;
}

namespace nsContainerMenu {

BSFixedString strSwitchLeft("Switch Left");
BSFixedString strSwitchRight("Switch Right");
BSFixedString strTakeAllTheThings("Take All");

ConfirmTakeAllTheThingsCallback::ConfirmTakeAllTheThingsCallback(ContainerMenuBase *apThisMenu) : pThisMenu(apThisMenu) {}

void ConfirmTakeAllTheThingsCallback::operator()(char acButtonPressed) {
    if (acButtonPressed == 0)
        BSUIMessageData::SendUIStringMessage(InterfaceStrings::QContainerMenu(), UIMT_USER_EVENT, strTakeAllTheThings);
    pThisMenu->SetMessageBoxMode(false);
}

BatteryCollector::BatteryCollector() : pCurrItem(0), uiStackID(0) {}

BSContainer::ForEachResult BatteryCollector::operator()(const BGSInventoryItem::Stack &arItem) {
    if (PowerArmor::IsPowerArmorBattery(pCurrItem->QObject()))
        ItemDataA.Add(arItem.QCount(), pCurrItem->QObject(), uiStackID);
    ++uiStackID;
    return BSContainer::Continue;
}

BatteryCollector::Data::Data(unsigned int auiCount, TESBoundObject *apObj, unsigned int auiStackID) : uiCount(auiCount), pObj(apObj),
                             uiStackID(auiStackID) {}

CanPickPocketAliasChecker::CanPickPocketAliasChecker() : bCanPickPocket(true) {}

bool CanPickPocketAliasChecker::QCanPickpocket() const {
    return bCanPickPocket;
}

}  // namespace nsContainerMenu

SettingT<INISettingCollection> uConfirmContainerTakeAllMinimumItems("uConfirmContainerTakeAllMinimumItems:Interface", 11u);

void ContainerMenu::RemoveTempItems() {
    if (bAddedTempItems) {
        NiPointer<TESObjectREFR> looked;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(QContainerRef(), looked);
        TESObjectREFR *ref = looked;
        if (ref)
            ref->RemoveTemporaryInventoryItems();
        bAddedTempItems = false;
    }
}
