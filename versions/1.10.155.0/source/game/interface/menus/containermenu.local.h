#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "game/interface/menus/containermenubase.h"
#include "game/interface/uimessagedata.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/tesforms/world/tesobjectrefrdef.h"

class BGSInventoryItem;
class BGSRefAlias;
class BSTArrayHeapAllocator;
class ContainerMenuBase;
class TESBoundObject;
class TESObjectREFR;
template <class T, class U> class BSPointerHandle;
template <int T, int U> class BSUntypedPointerHandle;
namespace nsContainerMenu { class ValidFunc; }

namespace nsContainerMenu {

class ConfirmTakeAllTheThingsCallback : public IMessageBoxCallback {
public:
    ConfirmTakeAllTheThingsCallback(ContainerMenuBase * apThisMenu);
    virtual void operator()(char acButtonPressed);
    ContainerMenuBase * pThisMenu;  // 0x10
};

class BatteryCollector {
public:
    struct Data {
        Data(unsigned int auiCount, TESBoundObject * apObj, unsigned int auiStackID);
        unsigned int uiCount;  // 0x0
        TESBoundObject * pObj;  // 0x8
        unsigned int uiStackID;  // 0x10
    };
    BatteryCollector();
    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack & arItem);
    BSContainer::ForEachResult operator()(const BGSInventoryItem & arItem);
    BSTArray<nsContainerMenu::BatteryCollector::Data, BSTArrayHeapAllocator> ItemDataA;  // 0x0
private:
    const BGSInventoryItem * pCurrItem;  // 0x18
    unsigned int uiStackID;  // 0x20
};

class CanPickPocketAliasChecker : public TESObjectREFRDef::IAliasFunctor {
public:
    CanPickPocketAliasChecker();
    bool QCanPickpocket() const;
    virtual BSContainer::ForEachResult operator()(const BGSRefAlias & arRefAlias);
private:
    bool bCanPickPocket;  // 0x8
};

class ValidFunc : public ContainerMenuBase::IValidFunc {
    ValidFunc(const nsContainerMenu::ValidFunc &);
public:
    ValidFunc(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahInventoryRef, ContainerMenuBase & arMenu, ContainerMenuMode aeMode);
    virtual bool operator()(const BGSInventoryItem & arItem, unsigned int auiStackID) const;
private:
    nsContainerMenu::ValidFunc & operator=(const nsContainerMenu::ValidFunc &);
    ContainerMenuMode eMode;  // 0x18
    int iDetectionLevel;  // 0x1c
};

}  // namespace nsContainerMenu
