#include "bsdevices/bsinputevent.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/playercharacter.h"
#include "game/interface/inventoryuseruiinterface.h"
#include "game/interface/menus/examineconfirmmenu.h"
#include "game/interface/menus/examinemenu.h"
#include "game/interface/menus/examinemenu.local.h"
#include "game/interface/menus/workbenchmenubase.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "scaleform/gfx/gfx_player.h"
#include "shared/ai/tescondition.h"
#include "shared/extradata/bgsobjectinstanceextra.h"
#include "shared/formcomponents/bgskeywordform.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesfullname.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/misc/vatseffectcontrol.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/objects/bgsconstructibleobject.h"
#include "shared/tesforms/objects/bgsmod_object.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/world/tesobjectrefr.h"

extern SettingT<INISettingCollection> fInspectModeTriggerRepeatRate;
namespace UIUtils { void PlayMenuSound(const char *); }
namespace nsUIUtils { extern TESBoundObject *pModdedObject; }
namespace nsUIUtils { extern const TBO_InstanceData *pModdedInstanceData; }
extern NiPointer<PlayerCharacter> pPlayer;
namespace { extern const char *pBuildConfirmButtonLabelC; }
int BSsprintf(char *, unsigned __int64, const char *, ...);
namespace InterfaceStrings { const BSFixedString &QExamineMenu(); }
namespace InventoryUserUIUtils { void PopulateMenuObj(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, const InventoryUserUIInterfaceEntry &, Scaleform::GFx::Value &); }

SettingT<INISettingCollection> bShowAllModRanks("bShowAllModRanks:Interface", false);
SettingT<INISettingCollection> fInspectModeTriggerRepeatRate("fInspectModeTriggerRepeatRate:Interface", 0.016666f);
SettingT<INISettingCollection> fInspectModeZoomDelta("fInspectModeZoomDelta:Interface", 20.0f);
SettingT<INISettingCollection> fInspectModeMaxZoomDistance("fInspectModeMaxZoomDistance:Interface", 42.5f);
SettingT<INISettingCollection> fInspectModeMinZoomDistance("fInspectModeMinZoomDistance:Interface", -42.5f);
SettingT<INISettingCollection> fInspectModeThumbstickAxisMin("fInspectModeThumbstickAxisMin:Interface", 0.35f);
SettingT<INISettingCollection> fInspectModeThumbstickToPanSpeed("fInspectModeThumbstickToPanSpeed:Interface", 0.5f);
SettingT<INISettingCollection> fInspectModePCControlsZoomMultiplier("fInspectModePCControlsZoomMultiplier:Interface", 3.0f);

namespace {

InspectModeRepeatHandler::InspectModeRepeatHandler() : RepeatTimer(0.0f), fRepeatRate(fInspectModeTriggerRepeatRate.Float()),
                                                   pLastEvent(0), ProcessInput(false) {}

bool InspectModeRepeatHandler::QProcessInputEvent() const {
    return ProcessInput;
}

const BSFixedString *InspectModeRepeatHandler::QLastButtonPressed() const {
    return pLastEvent;
}

ScrapItemCallback::ScrapItemCallback(ExamineMenu *apThisMenu, unsigned int aIndex) : ExamineConfirmMenu::ICallback(apThisMenu),
                                     ItemIndex(aIndex) {}

void ScrapItemCallback::OnAccept() {
    pThisMenu->ScrapCurrentItem(ItemIndex);
}

ExitCallback::ExitCallback(ExamineMenu *apThisMenu) : ExamineConfirmMenu::ICallback(apThisMenu) {}

void ExitCallback::OnAccept() {
    pThisMenu->QueueHide();
}

ModConfirmCallback::ModConfirmCallback(ExamineMenu *apThisMenu) : ExamineConfirmMenu::ICallback(apThisMenu) {}

void ModConfirmCallback::OnAccept() {
    pThisMenu->BuildConfirmed(false);
}

ApplyChangesFunctor::ApplyChangesFunctor(TESBoundObject *apObject, BGSObjectInstanceExtra *apExtra, const BGSMod::Attachment::Mod *apMod,
                                         unsigned char acRank, bool abRemove, bool aExcludeTemporary, char aucFavoriteIndex) :
                                         pExtra(apExtra), pObject(apObject), pMod(apMod), cRank(acRank), bRemove(abRemove),
                                         ExcludeTemporary(aExcludeTemporary), ucFavoriteIndex(aucFavoriteIndex) {}

FindFormFunc::FindFormFunc(TESForm *apForm) : pForm(apForm), bfound(false) {}

unsigned int MiscItemFinder::QAccountedFor() {
    return uiAccountedFor;
}

}  // namespace

void ExamineMenu::SetVirtualKeyboardPendingEvt(bool abPending) {
    bVirtualKeyboardPendingEvt = abPending;
}

bool ExamineMenu::GetVirtualKeyboardPendingEvt() {
    return bVirtualKeyboardPendingEvt;
}

void ExamineMenu::VirtualKeyboardUserCancelled(void *apData, const char *apEnteredText) {
    if (apData)
        static_cast<ExamineMenu *>(apData)->OnVirtualKeyboardCancel();
}

SettingT<INISettingCollection> fInspect3DScreenPositionX("fInspect3DScreenPositionX:Interface", 0.5f);
SettingT<INISettingCollection> fInspect3DScreenPositionY("fInspect3DScreenPositionY:Interface", 0.5f);
SettingT<INISettingCollection> fInspectItemScreenScale("fInspectItemScreenScale:Interface", 1.5f);

void ExamineMenu::RepairSelectedItem() {}

void ExamineMenu::StartModifyMode() {
    TESBoundObject *pCurrentObj = GetCurrentObj();
    if (pCurrentObj && (pCurrentObj->GetFormTypeAsChar() == 43 || pCurrentObj->GetFormTypeAsChar() == 29))
        SetInspectModeState(IMS_SELECT_NEW_MOD);
    UIUtils::PlayMenuSound("UIMenuOKSDC");
}

TESBoundObject *ExamineMenu::GetCurrentObj() {
    if (!ModdedInventoryItem.QObject())
        CreateModdedInventoryItem();
    if (ModdedInventoryItem.QObject() && &ModdedInventoryItem)
        return ModdedInventoryItem.QObject();
    return 0;
}

void ExamineMenu::RevertToInventoryItem() {
    _3DModelManager.StoreModelPosition();
    CreateModdedInventoryItem();
    ShowCurrent3D();
    UpdateItemCard(false);
}

bool ExamineMenu::ModdedItemHasKeyword(BGSKeyword *apKeyword) {
    BGSKeywordForm *pFormAsKeywordForm = BGSKeywordForm::GetFormAsKeywordForm(nsUIUtils::pModdedObject);
    if (pFormAsKeywordForm)
        return pFormAsKeywordForm->HasKeyword(apKeyword, nsUIUtils::pModdedInstanceData);
    return false;
}

namespace {

CheckItemSelectListFunc::CheckItemSelectListFunc() : bCompleteSet(true) {}

}  // namespace

bool ExamineMenu::CheckRequirements(const WorkbenchMenuBase::ModChoiceData &arModChoiceData, bool bAutoBuild) {
    if (arModChoiceData.pRecipe) {
        SetDataForConditionCheck();
        if (arModChoiceData.pRecipe->QConditions().GetConditionItems() && !arModChoiceData.pRecipe->QConditions().IsTrue(pPlayer, pPlayer))
            return false;
        nsUIUtils::pModdedObject = 0;
        nsUIUtils::pModdedInstanceData = 0;
        return BGSConstructibleObject::ListHasRequiredItems(arModChoiceData.pRequiredItems, OptimizedAutoBuildInv, 0, false);
    }
    return false;
}

const char *ExamineMenu::GetBuildConfirmButtonLabel() const {
    return pBuildConfirmButtonLabelC;
}

void ExamineMenu::GetBuildConfirmQuestion(char *apBufferA, unsigned int aBufferLength) const {
    if (QCurrentModChoiceData()->pRecipe)
        BSsprintf(apBufferA, aBufferLength, "$$Make %s?", TESFullName::GetFullName(QCurrentModChoiceData()->pRecipe->QCreatedItem()));
}

bool ExamineMenu::GetCanRepairSelectedItem() {
    return false;
}

const char *ExamineMenu::GetMenuName() const {
    return InterfaceStrings::QExamineMenu().QString();
}

void ExamineMenu::OnSwitchBaseItem() {}

void ExamineMenu::PopulateInventoryItemObj(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahOwner,
                                           const InventoryUserUIInterfaceEntry &arEntry, Scaleform::GFx::Value &arItemObj) {
    InventoryUserUIUtils::PopulateMenuObj(ahOwner, arEntry, arItemObj);
}

void ExamineMenu::ToggleItemEquipped() {}

void ExamineMenu::ResetHighlight() {
    VatsEffectControl::ClearTargets();
}

const char *ExamineMenu::GetCurrentName() {
    if (!ModdedInventoryItem.QObject()) {
        CreateModdedInventoryItem();
        if (ModdedInventoryItem.QObject()) {
            BGSInventoryItem *pInventoryItem = &ModdedInventoryItem;
            if (pInventoryItem)
                return pInventoryItem->GetDisplayFullName(0);
            return "";
        }
        return "";
    }
    BGSInventoryItem *pInventoryItem2 = &ModdedInventoryItem;
    if (pInventoryItem2)
        return pInventoryItem2->GetDisplayFullName(0);
    return "";
}

void ExamineMenu::SetMouseRotation(bool aRotation) {
    if (aRotation)
        _3DModelManager.StartMouseRotation();
    else
        _3DModelManager.StopMouseRotation();
}

const char *ExamineMenu::GetRankSuffix(unsigned int uirank) {
    return BGSMod::Attachment::Mod::GetRankSuffix(uirank);
}
