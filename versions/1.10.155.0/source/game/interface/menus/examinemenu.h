#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bsttuple.h"
#include "bscore/bstvalueevent.h"
#include "bsmain/bspointerhandle.h"
#include "bsmenu/components/bsgfxshaderfxtarget.h"
#include "bsresource/bsresourceentrydb.h"
#include "bssystem/bstsmartpointer.h"
#include "game/gameenums.h"
#include "game/interface/countdowntimer.h"
#include "game/interface/hud/hudevents.h"
#include "game/interface/inventoryuseruiinterface.h"
#include "game/interface/menus/examineconfirmmenu.h"
#include "game/interface/menus/workbenchmenubase.h"
#include "scaleform/gfx/gfx_player.h"
#include "shared/misc/bgsinventoryinterface.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/tesforms/gameplay/bgscomponent.h"
#include "shared/tesforms/objects/tesobjectmisc.h"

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
        ComponentBuilderFunctor() : uiIndex(0) {}

        BSContainer::ForEachResult operator()(TESForm *apForm, unsigned int) const {
            if (apForm->GetFormType() == CMPO_ID) {
                BGSComponent *pComponent = static_cast<BGSComponent *>(apForm);
                Components.Add(pComponent, pObject->GetDisplayIndex(pComponent));
                if (uiIndex == 0)
                    uiIndex = 1;
            }
            return BSContainer::Continue;
        }

        void ResetItems(TESObjectMISC *apObject) {
            pObject = apObject;
            uiIndex = 0;
            Components.Clear(true);
        }

        mutable BSTArray<BSTTuple<BGSComponent *, unsigned char>, BSTArrayHeapAllocator> Components;
        TESObjectMISC *pObject;
        mutable unsigned int uiIndex;
    };
    struct PropertyModInfo {
        PropertyModInfo() : Label(""), Value(""), iValue(INT_MAX), fValue(FLT_MAX), fMultBy(FLT_MAX), bMult(false) {}
        BSStringT<char, -1, DynamicMemoryManagementPol> Label;
        BSStringT<char, -1, DynamicMemoryManagementPol> Value;
        int iValue;
        float fValue;
        float fMultBy;
        bool bMult;
    };
    class FXExamineMenu : public BSGFxShaderFXTarget {
    public:
        class FXExamineSubMenu : public BSGFxShaderFXTarget {
        public:
            FXExamineSubMenu(const Scaleform::GFx::Value &arFlashObject);
        private:
            BSGFxShaderFXTarget Bracket_mc;
        };
        FXExamineMenu(const Scaleform::GFx::Value &arFlashObject);
        void OnAdvanceMovie();
        void ShowFeaturedItemVaultBoy(const BSFixedStringCS &arSwfName);
    private:
        ExamineMenu::FXExamineMenu::FXExamineSubMenu InventoryBase_mc;
        BSGFxShaderFXTarget PerkPanel0_mc;
        BSGFxShaderFXTarget PerkPanel1_mc;
        BSGFxShaderFXTarget FeaturedItemVaultboy_mc;
        BSGFxShaderFXTarget ItemName_tf;
        BSGFxShaderFXTarget LegendaryItemDescription_tf;
        BSGFxShaderFXTarget InventoryBracketBase_mc;
        BSGFxShaderFXTarget ModSlotBracketBase_mc;
        BSGFxShaderFXTarget ModBracketBase_mc;
        BSGFxShaderFXTarget ItemCardList_mc;
        BSGFxShaderFXTarget CurrentModsBase_mc;
        ManualCountdownTimer VBDelayTimer;
        ManualCountdownTimer VBDisplayTimer;
        ManualCountdownTimer VBCooldownTimer;
        BSTValueEventSource<ShowingFeaturedItemVaultBoyEvent> ShowingFeaturedItemVaultBoy;
    };
    virtual EQUIP_TYPE GetInventoryEntryEquipState(const InventoryUserUIInterfaceEntry &arEntry) const;
protected:
    virtual void ShowCurrent3D();
    virtual TESBoundObject *GetCurrentObj();
    virtual void FindWeaponMods(TESBoundObject *apObj, Scaleform::GFx::Value &arModList);
    virtual void BuildPossibleModList(TESBoundObject *apObj);
    virtual void SwitchMod(int aiIndex, Scaleform::GFx::Value &aEntryList);
    virtual void NextItemPart();
    virtual void PreviousItemPart();
    virtual void AttachModToPreview(bool abStoreModelPosition);
    virtual BGSObjectInstanceExtra *GetInitialObjectInstanceExtra();
    virtual BGSObjectInstanceExtra *GetObjectInstanceExtra();
    virtual const ExtraDataList *GetItemExtraDataList();
    virtual void HighlightWeaponPart();
    virtual void ResetHighlight();
    virtual void CreateModdedInventoryItem();
    virtual void RevertToInventoryItem();
    virtual const char *GetCurrentName();
    virtual void RenameCurrent(const char *apNewName);
    virtual void UpdateItemCard(bool abCompare);
    virtual void UpdateItemList(int aiIndexToSelect);
    virtual const char *GetBuildConfirmButtonLabel() const;
    virtual void GetBuildConfirmQuestion(char *apBufferA, unsigned int aBufferLength) const;
    virtual bool GetCanRepairSelectedItem();
    virtual NiAVObject *GetCurrent3D() const;
    virtual bool GetCurrent3DLoaded() const;
    virtual bool GetIsValidInventoryItem(const BGSInventoryItem &arItem, unsigned int auiStackID) const;
    virtual const char *GetMenuName() const;
    virtual void OnSwitchBaseItem();
    virtual void PopulateInventoryItemObj(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahOwner,
                                          const InventoryUserUIInterfaceEntry &arEntry, Scaleform::GFx::Value &arItemObj);
    virtual void RegisterMenuComponents(const Scaleform::GFx::FunctionHandler::Params &arParams);
    virtual void RepairSelectedItem();
    virtual void SetFilter();
    virtual void SetMouseRotation(bool aRotation);
    virtual void ToggleItemEquipped();
    virtual void UpdateModSlotList();
    virtual void UpdateModChoiceList();
    virtual const char *GetRankSuffix(unsigned int uirank);
    virtual bool QIgnoreRank() { return false; }
    virtual bool ShouldInitToFirstMod() { return true; }
    virtual void SetDataForConditionCheck();
    virtual bool AddLooseModToModChoiceArray(BGSMod::Attachment::Mod *pmod, unsigned char crank);
    virtual bool ShouldShowModSlot(const BGSKeyword *apKeyword);
    ExamineMenu(WorkbenchMenuBase::HighlightMode aeHighlightMode);
public:
    ExamineMenu(const UIMessage &aeHighlightMode);
    virtual ~ExamineMenu();
    virtual void AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime);
    virtual void Call(const Scaleform::GFx::FunctionHandler::Params &arParams);
    void ScrapCurrentItem(unsigned int aItemIndex);
    virtual void MapCodeObjectFunctions();
    void UpdateRequiredPartsList();
    unsigned int CreateAutoBuildArray(Scaleform::GFx::Value &tmpArray);
    void SetItemName(const char *apName);
    static void VirtualKeyboardDone(void *apData, const char *apEnteredText);
    static void VirtualKeyboardUserCancelled(void *apData, const char *apEnteredText);
    static void ShowInspectMenu(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahOwner,
                                const InventoryInterface::Handle &ahItem, unsigned int aStackID, bool aSingleItemOnly,
                                bool aForFeaturedItem, bool aShowFeaturedItemMessage);
    static bool ModdedItemHasKeyword(BGSKeyword *apKeyword);
    virtual void BuildConfirmed(bool aOwnerIsWorkbench);
    void RewardExperienceForBuildingConstructibleObject(const BGSConstructibleObject *apObject, float afBase, float afMult, float afMax);
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage &arMessage);
    virtual bool ShouldHandleEvent(const InputEvent *apEvent);
    virtual void HandleEvent(const MouseMoveEvent *apEvent) { _3DModelManager.HandleEvent(apEvent); }
    virtual void HandleEvent(const ButtonEvent *apEvent);
    virtual void HandleEvent(const ThumbstickEvent *apEvent);
    void SetVirtualKeyboardPendingEvt(bool abPending);
    bool GetVirtualKeyboardPendingEvt();
    void OnVirtualKeyboardCancel();
protected:
    int GetSelectedIndex() const;
    void FindMiscItemComponents(TESBoundObject *apObj);
    void SortModChoiceArray();
    void CreatePropertyModList(BGSObjectInstanceExtra *pmodextra, const BGSMod::Property::BridgeI *pbridge,
                               BSScrapArray<BSTTuple<BSStringT<char, -1, DynamicMemoryManagementPol>, ExamineMenu::PropertyModInfo> > &tmpArray,
                               TESBoundObject *apObject, bool abModOnly);
    BGSInventoryItem *GetModdedInventoryItem();
    void RecursiveWeaponTree(NiNode *apNode);
    void RecursiveWeaponTreeReparentedOnly(NiNode *apNode, NiNode *apDesiredParent, bool aFoundOrigin);
    void StartModifyMode();
    void SetInspectModeState(ExamineMenu::INSPECT_MODE_STATE aeState);
    void GetInitialInstanceData(BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> &aspInitialExtra);
    void GetCurrentInstanceData(BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> &aspCurrentExtra);
    void UpdateItemSelectList();
    void ItemSelect(const Scaleform::GFx::FunctionHandler::Params &arParams);
    virtual bool TryCreate();
    bool CheckRequirements(const WorkbenchMenuBase::ModChoiceData &arModChoiceData, bool bAutoBuild);
    void ConsumeSelectedItems(bool abAutobuild, const BGSSoundDescriptorForm *apConsumeSound);
    void QueueItemHighlight() { bQueueItemHighlight = true; }
    void AdjustZoom(bool aIn, float aModifier);
    virtual void OnHideMenu();
    const BGSKeyword *GetCurrentSlotKeyword();
    void BuildWeaponScrappingArray();
    bool GetCurrentModSelected();
    void VerifyComponents(const Scaleform::GFx::FunctionHandler::Params &arParams);
    void ShowConfirmMenu(ExamineConfirmMenu::InitData *apData, ExamineConfirmMenu::ICallback *apCallback);
    void FillPerkArrayForRecipe(const WorkbenchMenuBase::ModChoiceData &arData, Scaleform::GFx::Value &arArrayToFill);
    unsigned int ShouldShowTagForSearchButton();
private:
    void SetUpExamineMenu();
protected:
    ExamineMenu::ComponentBuilderFunctor ComponentFunctor;
    ExamineMenu::INSPECT_MODE_STATE eInspectModeState;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > InventorySource;
    InventoryUserUIInterface InvInterface;
    InventoryInterface::Handle hModItem;
    unsigned int ModStack;
    BSTHashMap<unsigned int, unsigned int, BSTDefaultScatterTable> ScrappableItemsMap;
    BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSTArrayHeapAllocator> ScrappingArrayA;
    BSTArray<BSTTuple<NiAVObject *, const BGSKeyword *>, BSTArrayHeapAllocator> SlotObjects;
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraDataList;
    unsigned int uiSlotObjectIndex;
    Scaleform::GFx::Value ButtonAnimBase;
    Scaleform::GFx::Value ItemList;
    Scaleform::GFx::Value ItemNameTextField;
    Scaleform::GFx::Value ItemInfoList;
    Scaleform::GFx::Value ModChoiceList;
    Scaleform::GFx::Value ModSlotList;
    Scaleform::GFx::Value CurrentModsList;
    BGSInventoryItem ModdedInventoryItem;
    bool bQueueItemHighlight;
    float ZoomDistance;
    float LastFrameDelta;
    float MenuCursorLeftPct;
    float MenuCursorRightPct;
    float MenuCursorTopPct;
    float MenuCursorBottomPct;
private:
    BSTArray<BGSComponent *, BSTArrayHeapAllocator> QueuedSoundArray;
    BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits> > hattachPointSource3D;
    const BGSMod::Attachment::Mod *pNullMod;
    Scaleform::GFx::Value RequirementsList;
    Scaleform::GFx::Value ItemSelectList;
    const BGSKeyword *pKeyword;
    bool bQueueChangeCameraPosition;
    bool bReturnToInspect;
    bool bHighlightStoredItem;
    bool bTextEntry;
    bool bVirtualKeyboardPendingEvt;
    bool InspectMode;
    bool InspectingSingleItem;
    bool InspectingFeaturedItem;
    bool ShowFeaturedItemMessage;
    char renameItemTo[260];
    char renameItemCancelState[260];
    BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount> spInputLayer;
};
