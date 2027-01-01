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
    ConfirmTakeAllTheThingsCallback(ContainerMenuBase *apThisMenu);
    virtual void operator()(char acButtonPressed);
    ContainerMenuBase *pThisMenu;
};

class BatteryCollector {
public:
    struct Data {
        Data(unsigned int auiCount, TESBoundObject *apObj, unsigned int auiStackID);
        unsigned int uiCount;
        TESBoundObject *pObj;
        unsigned int uiStackID;
    };
    BatteryCollector();
    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack &arItem);
    BSContainer::ForEachResult operator()(const BGSInventoryItem &arItem);
    BSTArray<nsContainerMenu::BatteryCollector::Data, BSTArrayHeapAllocator> ItemDataA;
private:
    const BGSInventoryItem *pCurrItem;
    unsigned int uiStackID;
};

class CanPickPocketAliasChecker : public TESObjectREFRDef::IAliasFunctor {
public:
    CanPickPocketAliasChecker();
    bool QCanPickpocket() const;
    virtual BSContainer::ForEachResult operator()(const BGSRefAlias &arRefAlias);
private:
    bool bCanPickPocket;
};

class ValidFunc : public ContainerMenuBase::IValidFunc {
    ValidFunc(const nsContainerMenu::ValidFunc &);
public:
    ValidFunc(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahInventoryRef, ContainerMenuBase &arMenu,
              ContainerMenuMode aeMode);
    virtual bool operator()(const BGSInventoryItem &arItem, unsigned int auiStackID) const;
private:
    nsContainerMenu::ValidFunc & operator=(const nsContainerMenu::ValidFunc &);
    ContainerMenuMode eMode;
    int iDetectionLevel;
};

}  // namespace nsContainerMenu
