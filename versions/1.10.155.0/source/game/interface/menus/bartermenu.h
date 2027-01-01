#pragma once
#include <memory>
#include "bscore/bsthashmap.h"
#include "bsmain/bspointerhandle.h"
#include "bsmenu/iuimessagedata.h"
#include "game/gameenums.h"
#include "game/interface/inventoryuseruiinterface.h"
#include "game/interface/menus/containermenubase.h"

class Actor;
class BGSInventoryItem;
class BSFixedString;
class BSGFxShaderFXTarget;
class InventoryUserUIInterfaceEntry;
class TESBoundObject;
class TESObjectREFR;
class UIMessage;
template <class T, class U> class BSPointerHandle;
template <class T, class U> struct BSTDefaultScatterTable;
template <int T, int U> class BSUntypedPointerHandle;
namespace InventoryInterface { class Handle; }
namespace Scaleform { namespace GFx { class Value; }}

class OpenBarterMenuMessage : public IUIMessageData {
public:
    OpenBarterMenuMessage(Actor &arBarterRef);
    virtual ~OpenBarterMenuMessage();
    static BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetBarterRef(UIMessage &arMessage);
private:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hBarterRef;
};

class BarterMenuTentativeInventoryUIInterface : public InventoryUserUIInterface {
public:
    void AddEntry(const BGSInventoryItem &arItem, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRealOwnerRef,
                  TESBoundObject *apObj, unsigned int aStackID, ContainerMenuBase::ItemSorter &arSorter);
    bool RemoveEntry(const BGSInventoryItem &arItem, unsigned int aStackID);
};

class BarterMenu : public ContainerMenuBase {
public:
    struct ItemBarterData {
        ItemBarterData(const BarterMenu::ItemBarterData &) : CapsOwedByPlayer(0) {}
        ItemBarterData();

        int GetBarterQuantity() const {
            int iQuantity = 0;
            StackQuantityMap.ForEach([&iQuantity](const unsigned int &, const int &aiCount) -> BSContainer::ForEachResult {
                iQuantity += aiCount;
                return BSContainer::Continue;
            });
            return iQuantity;
        }

        BarterMenu::ItemBarterData &operator=(const BarterMenu::ItemBarterData &);
        BSTHashMap<unsigned int, int, BSTDefaultScatterTable> StackQuantityMap;
        unsigned int CapsOwedByPlayer;
    };
    typedef BSTHashMap<unsigned int, int, BSTDefaultScatterTable> BarteredStackQuantityMap;
    BarterMenu(const UIMessage &);
    virtual ~BarterMenu();
    static void OpenBarterMenu(Actor &arBarterRef);
    void ClearTradingData();
    void CompleteTrade();
    void CompleteInvestment(unsigned int aNumCaps);
    void SetConfirmingTrade(bool aConfirming) { ConfirmingTrade = aConfirming; }
private:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage &arMessage);
    virtual bool OnButtonEventRelease(const BSFixedString &arEventName);
    virtual void ConfirmInvestment();
    virtual void DoItemTransfer(unsigned int auiItemIndex, unsigned int auiAmount, bool abFromContainer);
    virtual bool GetDisplayBarterValues() const;
    virtual const InventoryUserUIInterfaceEntry *GetInventoryItemByListIndex(bool aInContainer, unsigned int aIndex);
    virtual unsigned int GetItemValue(int auiItemIndex, bool abFromContainer);
    virtual void PopulateMenuObj(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahInventoryRef,
                                 const InventoryUserUIInterfaceEntry &arEntry, Scaleform::GFx::Value &arMenuObj);
    virtual void SetMenuSuppressed(bool aSuppressed);
    virtual void UpdateEncumbranceAndCaps(bool abInContainer, int aCapsDifferential);
    virtual void UpdateList(bool abInContainer);
    int GetCapsOwedByPlayer() const;
    unsigned int GetInvestableCaps() const;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetVendorContainer() const;
    void UpdateBarterPropertiesOnList(const InventoryInterface::Handle &arhItem, const BarterMenu::ItemBarterData *apBarterData);
    void PopulateMenuObjBarterProperties(Scaleform::GFx::Value &arMenuObj, bool abMarkTentative, int aiBarterCount);
    BSTHashMap<const InventoryInterface::Handle, BarterMenu::ItemBarterData *, BSTDefaultScatterTable> BarteredItems;
    std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > pCapsTransferInfo_mc;
    std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > pCapsTransferBackground_mc;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hVendorChestRef;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hVendorActor;
    BarterMenuTentativeInventoryUIInterface PlayerTentativeInv;
    BarterMenuTentativeInventoryUIInterface ContainerTentativeInv;
    bool ConfirmingTrade;
};
