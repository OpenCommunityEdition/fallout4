#pragma once
#include <memory>
#include "bsmain/bspointerhandle.h"
#include "bsmenu/iuimessagedata.h"
#include "game/gameenums.h"
#include "game/interface/menus/containermenubase.h"

class BGSInventoryItem;
class BSFixedString;
class BSGFxShaderFXTarget;
class InventoryUserUIInterfaceEntry;
class TESObjectREFR;
class UIMessage;
struct OpenContainerMenuEventData;
template <class T, class U> class BSPointerHandle;
template <int T, int U> class BSUntypedPointerHandle;
namespace Scaleform { namespace GFx { class Value; }}

struct OpenContainerMenuEventData {
    OpenContainerMenuEventData(TESObjectREFR & arContainer, ContainerMenuMode aeMode, bool aContainerAnimatingOpen);
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hContainerRef;  // 0x0
    ContainerMenuMode eMode;  // 0x4
    bool ContainerAnimatingOpen;  // 0x8
};

class OpenContainerMenuMessage : public IUIMessageData {
public:
    OpenContainerMenuMessage(const OpenContainerMenuEventData & arOpenContainerData);
    virtual ~OpenContainerMenuMessage();
    static const OpenContainerMenuEventData & GetContainerMenuEventData(UIMessage & arMessage);
private:
    OpenContainerMenuEventData OpenContainerData;  // 0x18
};

namespace ItemsPickpocketed {

struct Event {
    Event(unsigned int);
    unsigned int uiNumItems;  // 0x0
};

}  // namespace ItemsPickpocketed

class ContainerMenu : public ContainerMenuBase {
public:
    enum TRANSFER_RESULT {
        INVALID_CONTAINER,
        INVALID_ITEM,
        PICKPOCKET_ALARM,
        QUEST_OBJECT,
        SUCCESS,
    };
    ContainerMenu(const UIMessage &);
    virtual ~ContainerMenu();
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage & arMessage);
    virtual bool OnButtonEventRelease(const BSFixedString & arEventName);
    ContainerMenu::TRANSFER_RESULT TransferItem(const InventoryUserUIInterfaceEntry & arEntry, unsigned int auiAmount, bool abFromContainer);
    static void OpenContainerMenu(TESObjectREFR & arContainer, ContainerMenuMode aeMode, bool aContainerAnimatingOpen);
protected:
    virtual void PopulateMenuObj(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahInventoryRef, const InventoryUserUIInterfaceEntry & arEntry, Scaleform::GFx::Value & arMenuObj);
    virtual void UpdateItemPickpocketInfo(int aSelectedIndex, bool aInContainer, int aQuantity);
    virtual void UpdateList(bool abInContainer);
    virtual void DoItemTransfer(unsigned int auiItemIndex, unsigned int auiAmount, bool abFromContainer);
    void AddTempDroppedItems();
    void AddTempFusionCore();
    void RemoveTempItems();
    virtual bool GetCanEquipItem(int aItemIndex, bool aInContainer);
    virtual bool GetIsItemEquipped(int aItemIndex, bool aInContainer);
    virtual void ToggleItemEquipped(int aItemIndex, bool aInContainer);
    void TakeAllItems();
    void StoreAllMiscItems();
    void RemovePowerArmorBatteries();
    bool CanTransferItem(const BGSInventoryItem & arItem, unsigned int auiStackID) const;
    bool IsPlantedExplosiveWeapon(const BGSInventoryItem & arItem, unsigned int auiStackID) const;
    bool ShouldPlantExplosiveWeapon(const BGSInventoryItem & arItem) const;
    bool PlantExplosiveWeapon(const BGSInventoryItem & arItem);
    std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > pPickpocketInfo_mc;  // 0x430
    unsigned int uiValueStolenFromContainer;  // 0x438
    bool bContainerAccessed;  // 0x43c
    bool bAddedTempItems;  // 0x43d
    bool bPlantedExplosiveWeapon;  // 0x43e
    bool ContainerIsAnimatingOpen;  // 0x43f
};
