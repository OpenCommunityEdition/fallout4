#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstvalueevent.h"
#include "bsmain/bspointerhandle.h"
#include "bsmenu/components/bsgfxshaderfxtarget.h"
#include "bsresource/bsresourceentrydb.h"
#include "bssystem/bstsmartpointer.h"
#include "game/gameenums.h"
#include "game/interface/countdowntimer.h"
#include "game/interface/inventoryuseruiinterface.h"
#include "game/interface/menus/examineconfirmmenu.h"
#include "game/interface/menus/workbenchmenubase.h"
#include "scaleform/gfx/gfx_player.h"
#include "shared/misc/bgsinventoryinterface.h"
#include "shared/misc/bgsinventoryitem.h"

class BGSComponent;
class BGSConstructibleObject;
class BGSKeyword;
class BGSObjectInstanceExtra;
class BGSSoundDescriptorForm;
class BSFixedStringCS;
class BSInputEnableLayer;
class BSTArrayHeapAllocator;
class ButtonEvent;
class ExtraDataList;
class InputEvent;
class InventoryUserUIInterfaceEntry;
class MouseMoveEvent;
class NiAVObject;
class NiNode;
class ShowingFeaturedItemVaultBoyEvent;
class TBO_InstanceData;
class TESBoundObject;
class TESForm;
class TESObjectMISC;
class TESObjectREFR;
class ThumbstickEvent;
class UIMessage;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T, class U> struct BSTTuple;
template <class T, int U> class DynamicMemoryManagementPol;
template <class T> class BSScrapArray;
template <class T> class NiPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <int T, int U> class BSUntypedPointerHandle;
namespace BGSMod { namespace Attachment { class Mod; }}
namespace BGSMod { namespace Property { class BridgeI; }}
namespace BSModelDB { struct DBTraits; }
namespace BSResource { template <class T, class U> class Entry; template <class T> class EntryDB; }

namespace ExamineMenuSWFFuncs {

enum SWF_EXAMINE_CODE_FUNCS {
    SECF_REGISTER_REQUIREMENTS_LIST = 9,
    SECF_UPDATE_ITEM_SELECT_LIST,
    SECF_REGISTER_CONFIRM_LIST,
    SECF_SHOW_ITEM,
    SECF_FILL_MOD_PART_ARRAY,
    SECF_SWITCH_MOD,
    SECF_ITEM_SELECT,
    SECF_REQUEST_ITEM_SELECT_DATA,
    SECF_START_ITEM_SELECTION,
    SECF_NAME_ITEM,
    SECF_REVERT_CHANGES,
    SECF_CHECK_REQUIREMENTS,
    SECF_HAS_NULL_MOD,
    SECF_UPDATE_REQUIREMENTS,
    SECF_SWITCH_BASE_ITEM,
    SECF_TOGGLE_FAVORITE_MOD,
    SECF_SHOULD_SHOW_TAG_BUTTON,
    SECF_TOGGLE_ITEM_EQUIPPED,
    SECF_REPAIR_ITEM,
    SECF_CAN_REPAIR_SELECTED_ITEM,
    SECF_IS_SELECTED_ITEM_EQUIPPED,
    SECF_SCRAP_ITEM,
    SECF_SET_ITEM_SELECT_VALUES_FOR_COMPONENTS,
    SECF_ON_BUILD_FAILED,
    SECF_START_ROTATE_ITEM,
    SECF_STOP_ROTATE_ITEM,
    SECF_REMOVE_HIGHLIGHT,
    SECF_ZOOM_IN,
    SECF_ZOOM_OUT,
};

}  // namespace ExamineMenuSWFFuncs

class ExamineMenu : public WorkbenchMenuBase {
public:
    enum INSPECT_MODE_STATE {
        IMS_MOD_SLOT_SELECT,
        IMS_SELECT_NEW_MOD,
        IMS_INV_COMPONENT_SELECT,
        IMS_ITEM_SELECT,
        IMS_CONFIRM,
    };
    enum TAG_FOR_SEARCH_RESULT {
        TFSR_NONE,
        TFSR_TAGGED_COMPONENTS,
        TFSR_UNTAGGED_COMPONENTS,
    };
    struct ComponentBuilderFunctor {
        ComponentBuilderFunctor();
        BSContainer::ForEachResult operator()(TESForm *, unsigned int) const;
        void ResetItems(TESObjectMISC * apObject);
        BSTArray<BSTTuple<BGSComponent *, unsigned char>, BSTArrayHeapAllocator> Components;  // 0x0
        TESObjectMISC * pObject;  // 0x18
        unsigned int uiIndex;  // 0x20
    };
    struct PropertyModInfo {
        PropertyModInfo();
        BSStringT<char, -1, DynamicMemoryManagementPol> Label;  // 0x0
        BSStringT<char, -1, DynamicMemoryManagementPol> Value;  // 0x10
        int iValue;  // 0x20
        float fValue;  // 0x24
        float fMultBy;  // 0x28
        bool bMult;  // 0x2c
    };
    class FXExamineMenu : public BSGFxShaderFXTarget {
    public:
        class FXExamineSubMenu : public BSGFxShaderFXTarget {
        public:
            FXExamineSubMenu(const Scaleform::GFx::Value & arFlashObject);
        private:
            BSGFxShaderFXTarget Bracket_mc;  // 0xb0
        };
        FXExamineMenu(const Scaleform::GFx::Value & arFlashObject);
        void OnAdvanceMovie();
        void ShowFeaturedItemVaultBoy(const BSFixedStringCS & arSwfName);
    private:
        ExamineMenu::FXExamineMenu::FXExamineSubMenu InventoryBase_mc;  // 0xb0
        BSGFxShaderFXTarget PerkPanel0_mc;  // 0x210
        BSGFxShaderFXTarget PerkPanel1_mc;  // 0x2c0
        BSGFxShaderFXTarget FeaturedItemVaultboy_mc;  // 0x370
        BSGFxShaderFXTarget ItemName_tf;  // 0x420
        BSGFxShaderFXTarget LegendaryItemDescription_tf;  // 0x4d0
        BSGFxShaderFXTarget InventoryBracketBase_mc;  // 0x580
        BSGFxShaderFXTarget ModSlotBracketBase_mc;  // 0x630
        BSGFxShaderFXTarget ModBracketBase_mc;  // 0x6e0
        BSGFxShaderFXTarget ItemCardList_mc;  // 0x790
        BSGFxShaderFXTarget CurrentModsBase_mc;  // 0x840
        ManualCountdownTimer VBDelayTimer;  // 0x8f0
        ManualCountdownTimer VBDisplayTimer;  // 0x8fc
        ManualCountdownTimer VBCooldownTimer;  // 0x908
        BSTValueEventSource<ShowingFeaturedItemVaultBoyEvent> ShowingFeaturedItemVaultBoy;  // 0x918
    };
    virtual EQUIP_TYPE GetInventoryEntryEquipState(const InventoryUserUIInterfaceEntry & arEntry) const;
protected:
    virtual void ShowCurrent3D();
    virtual TESBoundObject * GetCurrentObj();
    virtual void FindWeaponMods(TESBoundObject * apObj, Scaleform::GFx::Value & arModList);
    virtual void BuildPossibleModList(TESBoundObject * apObj);
    virtual void SwitchMod(int aiIndex, Scaleform::GFx::Value & aEntryList);
    virtual void NextItemPart();
    virtual void PreviousItemPart();
    virtual void AttachModToPreview(bool abStoreModelPosition);
    virtual BGSObjectInstanceExtra * GetInitialObjectInstanceExtra();
    virtual BGSObjectInstanceExtra * GetObjectInstanceExtra();
    virtual const ExtraDataList * GetItemExtraDataList();
    virtual void HighlightWeaponPart();
    virtual void ResetHighlight();
    virtual void CreateModdedInventoryItem();
    virtual void RevertToInventoryItem();
    virtual const char * GetCurrentName();
    virtual void RenameCurrent(const char * apNewName);
    virtual void UpdateItemCard(bool abCompare);
    virtual void UpdateItemList(int aiIndexToSelect);
    virtual const char * GetBuildConfirmButtonLabel() const;
    virtual void GetBuildConfirmQuestion(char * apBufferA, unsigned int aBufferLength) const;
    virtual bool GetCanRepairSelectedItem();
    virtual NiAVObject * GetCurrent3D() const;
    virtual bool GetCurrent3DLoaded() const;
    virtual bool GetIsValidInventoryItem(const BGSInventoryItem & arItem, unsigned int auiStackID) const;
    virtual const char * GetMenuName() const;
    virtual void OnSwitchBaseItem();
    virtual void PopulateInventoryItemObj(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahOwner, const InventoryUserUIInterfaceEntry & arEntry, Scaleform::GFx::Value & arItemObj);
    virtual void RegisterMenuComponents(const Scaleform::GFx::FunctionHandler::Params & arParams);
    virtual void RepairSelectedItem();
    virtual void SetFilter();
    virtual void SetMouseRotation(bool aRotation);
    virtual void ToggleItemEquipped();
    virtual void UpdateModSlotList();
    virtual void UpdateModChoiceList();
    virtual const char * GetRankSuffix(unsigned int uirank);
    virtual bool QIgnoreRank();
    virtual bool ShouldInitToFirstMod();
    virtual void SetDataForConditionCheck();
    virtual bool AddLooseModToModChoiceArray(BGSMod::Attachment::Mod * pmod, unsigned char crank);
    virtual bool ShouldShowModSlot(const BGSKeyword * apKeyword);
    ExamineMenu(WorkbenchMenuBase::HighlightMode aeHighlightMode);
public:
    ExamineMenu(const UIMessage & aeHighlightMode);
    virtual ~ExamineMenu();
    virtual void AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime);
    virtual void Call(const Scaleform::GFx::FunctionHandler::Params & arParams);
    void ScrapCurrentItem(unsigned int aItemIndex);
    virtual void MapCodeObjectFunctions();
    void UpdateRequiredPartsList();
    unsigned int CreateAutoBuildArray(Scaleform::GFx::Value & tmpArray);
    void SetItemName(const char * apName);
    static void VirtualKeyboardDone(void * apData, const char * apEnteredText);
    static void VirtualKeyboardUserCancelled(void * apData, const char * apEnteredText);
    static void ShowInspectMenu(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahOwner, const InventoryInterface::Handle & ahItem, unsigned int aStackID, bool aSingleItemOnly, bool aForFeaturedItem, bool aShowFeaturedItemMessage);
    static bool ModdedItemHasKeyword(BGSKeyword * apKeyword);
    virtual void BuildConfirmed(bool aOwnerIsWorkbench);
    void RewardExperienceForBuildingConstructibleObject(const BGSConstructibleObject * apObject, float afBase, float afMult, float afMax);
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage & arMessage);
    virtual bool ShouldHandleEvent(const InputEvent * apEvent);
    virtual void HandleEvent(const MouseMoveEvent * apEvent);
    virtual void HandleEvent(const ButtonEvent * apEvent);
    virtual void HandleEvent(const ThumbstickEvent * apEvent);
    void SetVirtualKeyboardPendingEvt(bool abPending);
    bool GetVirtualKeyboardPendingEvt();
    void OnVirtualKeyboardCancel();
protected:
    int GetSelectedIndex() const;
    void FindMiscItemComponents(TESBoundObject * apObj);
    void SortModChoiceArray();
    void CreatePropertyModList(BGSObjectInstanceExtra * pmodextra, const BGSMod::Property::BridgeI * pbridge, BSScrapArray<BSTTuple<BSStringT<char, -1, DynamicMemoryManagementPol>, ExamineMenu::PropertyModInfo> > & tmpArray, TESBoundObject * apObject, bool abModOnly);
    BGSInventoryItem * GetModdedInventoryItem();
    void RecursiveWeaponTree(NiNode * apNode);
    void RecursiveWeaponTreeReparentedOnly(NiNode * apNode, NiNode * apDesiredParent, bool aFoundOrigin);
    void StartModifyMode();
    void SetInspectModeState(ExamineMenu::INSPECT_MODE_STATE aeState);
    void GetInitialInstanceData(BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> & aspInitialExtra);
    void GetCurrentInstanceData(BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> & aspCurrentExtra);
    void UpdateItemSelectList();
    void ItemSelect(const Scaleform::GFx::FunctionHandler::Params & arParams);
    virtual bool TryCreate();
    bool CheckRequirements(const WorkbenchMenuBase::ModChoiceData & arModChoiceData, bool bAutoBuild);
    void ConsumeSelectedItems(bool abAutobuild, const BGSSoundDescriptorForm * apConsumeSound);
    void QueueItemHighlight();
    void AdjustZoom(bool aIn, float aModifier);
    virtual void OnHideMenu();
    const BGSKeyword * GetCurrentSlotKeyword();
    void BuildWeaponScrappingArray();
    bool GetCurrentModSelected();
    void VerifyComponents(const Scaleform::GFx::FunctionHandler::Params & arParams);
    void ShowConfirmMenu(ExamineConfirmMenu::InitData * apData, ExamineConfirmMenu::ICallback * apCallback);
    void FillPerkArrayForRecipe(const WorkbenchMenuBase::ModChoiceData & arData, Scaleform::GFx::Value & arArrayToFill);
    unsigned int ShouldShowTagForSearchButton();
private:
    void SetUpExamineMenu();
protected:
    ExamineMenu::ComponentBuilderFunctor ComponentFunctor;  // 0x340
    ExamineMenu::INSPECT_MODE_STATE eInspectModeState;  // 0x368
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > InventorySource;  // 0x36c
    InventoryUserUIInterface InvInterface;  // 0x370
    InventoryInterface::Handle hModItem;  // 0x3f0
    unsigned int ModStack;  // 0x3f4
    BSTHashMap<unsigned int, unsigned int, BSTDefaultScatterTable> ScrappableItemsMap;  // 0x3f8
    BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSTArrayHeapAllocator> ScrappingArrayA;  // 0x428
    BSTArray<BSTTuple<NiAVObject *, const BGSKeyword *>, BSTArrayHeapAllocator> SlotObjects;  // 0x440
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraDataList;  // 0x458
    unsigned int uiSlotObjectIndex;  // 0x460
    Scaleform::GFx::Value ButtonAnimBase;  // 0x468
    Scaleform::GFx::Value ItemList;  // 0x488
    Scaleform::GFx::Value ItemNameTextField;  // 0x4a8
    Scaleform::GFx::Value ItemInfoList;  // 0x4c8
    Scaleform::GFx::Value ModChoiceList;  // 0x4e8
    Scaleform::GFx::Value ModSlotList;  // 0x508
    Scaleform::GFx::Value CurrentModsList;  // 0x528
    BGSInventoryItem ModdedInventoryItem;  // 0x548
    bool bQueueItemHighlight;  // 0x558
    float ZoomDistance;  // 0x55c
    float LastFrameDelta;  // 0x560
    float MenuCursorLeftPct;  // 0x564
    float MenuCursorRightPct;  // 0x568
    float MenuCursorTopPct;  // 0x56c
    float MenuCursorBottomPct;  // 0x570
private:
    BSTArray<BGSComponent *, BSTArrayHeapAllocator> QueuedSoundArray;  // 0x578
    BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits> > hattachPointSource3D;  // 0x590
    const BGSMod::Attachment::Mod * pNullMod;  // 0x598
    Scaleform::GFx::Value RequirementsList;  // 0x5a0
    Scaleform::GFx::Value ItemSelectList;  // 0x5c0
    const BGSKeyword * pKeyword;  // 0x5e0
    bool bQueueChangeCameraPosition;  // 0x5e8
    bool bReturnToInspect;  // 0x5e9
    bool bHighlightStoredItem;  // 0x5ea
    bool bTextEntry;  // 0x5eb
    bool bVirtualKeyboardPendingEvt;  // 0x5ec
    bool InspectMode;  // 0x5ed
    bool InspectingSingleItem;  // 0x5ee
    bool InspectingFeaturedItem;  // 0x5ef
    bool ShowFeaturedItemMessage;  // 0x5f0
    char renameItemTo[260];  // 0x5f1
    char renameItemCancelState[260];  // 0x6f5
    BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount> spInputLayer;  // 0x800
};
