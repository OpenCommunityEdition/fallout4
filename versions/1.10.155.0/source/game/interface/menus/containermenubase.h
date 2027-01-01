#pragma once
#include <memory>
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bsdevices/bsrumble.h"
#include "bsmain/bspointerhandle.h"
#include "bsmenu/components/bsgfxshaderfxtarget.h"
#include "game/interface/inventory3dmanager.h"
#include "game/interface/inventoryuseruiinterface.h"
#include "game/interface/menus/gamemenubase.h"
#include "scaleform/gfx/gfx_player.h"

class BGSInventoryItem;
class BSGFxDisplayObject;
class BSTArrayHeapAllocator;
class ContainerMenuBase;
class InputEvent;
class InventoryUserUIInterfaceEntry;
class MenuOpenCloseEvent;
class TESBoundObject;
class TESObjectREFR;
class ThumbstickEvent;
struct InvInterfaceStateChangeEvent;
template <class T, class U> class BSPointerHandle;
template <class T> class BSTEventSource;
template <int T, int U> class BSUntypedPointerHandle;
namespace Scaleform { namespace GFx { class Value; }}

enum class ContainerMenuMode {
    LOOT,
    STEALING_FROM_CONTAINER,
    PICKPOCKET,
    TEAMMATE,
    POWER_ARMOR,
    JUNK_JET_RELOAD,
    WORKBENCH,
    SYRINGER_RELOAD,
    STEALING_FROM_POWER_ARMOR,
};

class DisableHeavyItemsFunc {
public:
    DisableHeavyItemsFunc();
    void SetContainerRef(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > arContainerRef);
    bool IsItemTooHeavy(const BGSInventoryItem &arItem, unsigned int auiStackID, unsigned int auiAmount, unsigned int &auiValidAmount,
                        bool abIsDestPlayer) const;
private:
    void FindEncumbrance(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > arContainerRef);
    float fPlayerCurrEncumbrance;
    float fPlayerMaxEncumbrance;
    float fContainerCurrEncumbrance;
    float fContainerMaxEncumbrance;
};

class ContainerMenuBase : public GameMenuBase, public BSTEventSink<InvInterfaceStateChangeEvent>, public BSTEventSink<MenuOpenCloseEvent> {
public:
    class IValidFunc {
    public:
        virtual bool operator()(const BGSInventoryItem &, unsigned int) const = 0;
    protected:
        IValidFunc(const ContainerMenuBase::IValidFunc &);
    public:
        IValidFunc(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahInventoryRef, ContainerMenuBase &arMenu)
            : hInventoryRef(ahInventoryRef), rMenu(arMenu) {}

    protected:
        ContainerMenuBase::IValidFunc &operator=(const ContainerMenuBase::IValidFunc &);
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hInventoryRef;
        ContainerMenuBase &rMenu;
    };
    class ItemSorter {
    public:
        enum SORT_ON_FIELD {
            SOF_ALPHABETICALLY,
            SOF_DAMAGE,
            SOF_ROF,
            SOF_RANGE,
            SOF_ACCURACY,
            SOF_VALUE,
            SOF_WEIGHT,
            SOF_COUNT,
        };
    private:
        ItemSorter(const ContainerMenuBase::ItemSorter &);
    public:
        ItemSorter();
        void Reset();
        void SetTab(unsigned int aTab);
        const char *GetSortButtonLabel();
        void IncrementSort();
        int operator()(const InventoryUserUIInterfaceEntry &arEntry1, const InventoryUserUIInterfaceEntry &arEntry2) const;
    private:
        static int Sort(const unsigned int aEntry1HandleID, const unsigned int aEntry2HandleID, unsigned int auiEntry1StackID,
                        unsigned int auiEntry2StackID, ContainerMenuBase::ItemSorter::SORT_ON_FIELD aSortField);
        static bool GetIsSortFieldValidForFilter(ContainerMenuBase::ItemSorter::SORT_ON_FIELD aField, unsigned int aFilter);
        ContainerMenuBase::ItemSorter &operator=(const ContainerMenuBase::ItemSorter &);
        ContainerMenuBase::ItemSorter::SORT_ON_FIELD CurrentSortA[14];
        unsigned int CurrentTab;
    };
    class FXQuantityMenu : public BSGFxShaderFXTarget {
    public:
        FXQuantityMenu(const BSGFxDisplayObject &arFlashObject, const char *pMemberName);
    private:
        BSGFxShaderFXTarget Label_tf;
        BSGFxShaderFXTarget Value_tf;
        BSGFxShaderFXTarget QuantityBracketHolder_mc;
    };
protected:
    virtual void ConfirmInvestment();
    virtual void DoItemTransfer(unsigned int, unsigned int, bool) = 0;
    virtual bool GetDisplayBarterValues() const;
    virtual bool GetCanEquipItem(int, bool);
    virtual bool GetIsItemEquipped(int, bool);
    virtual void ToggleItemEquipped(int, bool);
    virtual unsigned int GetItemValue(int aItemIndex, bool aInContainer);
    virtual const InventoryUserUIInterfaceEntry *GetInventoryItemByListIndex(bool abInContainer, unsigned int auiIndex);
    virtual void PopulateMenuObj(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahInventoryRef,
                                 const InventoryUserUIInterfaceEntry &arEntry, Scaleform::GFx::Value &arMenuObj) = 0;
    virtual void SetMenuSuppressed(bool aSuppressed);
    virtual void UpdateEncumbranceAndCaps(bool abInContainer, int aCapsDifferential);
    virtual void UpdateItemPickpocketInfo(int, bool, int);
    virtual void UpdateList(bool) = 0;
public:
    ContainerMenuBase(const char *apMovieName);
    virtual ~ContainerMenuBase();
    virtual void Call(const Scaleform::GFx::FunctionHandler::Params &params);
    virtual void PreDisplay();
    virtual void AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime);
    virtual void MapCodeObjectFunctions();
    virtual void HandleEvent(const ThumbstickEvent *apEvent);
    virtual bool ShouldHandleEvent(const InputEvent *apEvent);
protected:
    virtual BSEventNotifyControl ProcessEvent(const MenuOpenCloseEvent &arEvent, BSTEventSource<MenuOpenCloseEvent> *apSource);
public:
    virtual BSEventNotifyControl ProcessEvent(const InvInterfaceStateChangeEvent &arEvent,
                                              BSTEventSource<InvInterfaceStateChangeEvent> *apSource);
    void SetMessageBoxMode(bool aMessageBoxMode);
protected:
    void SetContainerRef(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahContainerRef);
    void SetContainerMenuMode(ContainerMenuMode aeMode);
    const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > &QContainerRef() const;
    ContainerMenuMode QContainerMenuMode() const { return eMode; }
    bool QMenuOpening() const { return bMenuOpening; }
    void InspectItem();
    static bool GetPlayerOwnsItem(const BGSInventoryItem &arTestItem);
    void UpdatePlayerHasJunk();
    bool ClampItemAmountByWeight(const BGSInventoryItem &arItem, unsigned int auiStackID, unsigned int auiAmount,
                                 unsigned int &auiValidAmount, bool abIsDestPlayer) const;
    void UpdateList_Helper(InventoryUserUIInterface &arInvInterface,
                           BSTArray<const TESBoundObject *, BSTArrayHeapAllocator> &arPartialUpdateArray,
                           Scaleform::GFx::Value &arListArray, ContainerMenuBase::IValidFunc &arValidFunc, bool aContainer);
    void ShowCurrent3D(int aiSelectedIndex, bool abInContainer);
public:
    ContainerMenuBase::ItemSorter ContainerItemSorter;
    ContainerMenuBase::ItemSorter PlayerItemSorter;
protected:
    std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > pPlayerBracketBackground_mc;
    std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > pContainerBracketBackground_mc;
    std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > pContainerList_mc;
    std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > pPlayerInventory_mc;
    std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > pContainerInventory_mc;
    std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > pItemCard_mc;
    std::unique_ptr<ContainerMenuBase::FXQuantityMenu, std::default_delete<ContainerMenuBase::FXQuantityMenu> > pQuantityMenu_mc;
    InventoryUserUIInterface PlayerInv;
    InventoryUserUIInterface ContainerInv;
    Inventory3DManager _3DModelManager;
    BSTArray<const TESBoundObject *, BSTArrayHeapAllocator> PartialPlayerUpdateList;
    BSTArray<const TESBoundObject *, BSTArrayHeapAllocator> PartialContainerUpdateList;
    ContainerMenuMode eMode;
    Rumble::AutoRumblePause AutoRumblePause;
private:
    DisableHeavyItemsFunc DisableHeavyFunc;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hContainerRef;
    bool Suppressed;
    bool bMenuOpening;
};
