#include <math.h>
#include <string.h>
#include "bscore/bsassert.h"
#include "bscore/bscoreutils.h"
#include "bscore/bsscraparray.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstimer.h"
#include "bsdevices/bsinputenablemanager.h"
#include "bsdevices/controlmap.h"
#include "bsdevices/usereventdefines.h"
#include "bshavok/bsconnectpoint.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsmenu/bsscaleformmanager.h"
#include "bsmenu/imenu.h"
#include "bsmenu/interfacestrings.h"
#include "bsmenu/menucursor.h"
#include "bsmenu/swftocodefunctionhandler.h"
#include "bsmenu/ui.h"
#include "bsresource/bsresourceentry.h"
#include "bsresource/bsresourceentrydb.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bssystemfile.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/ai/actorequipmanager.h"
#include "game/ai/movement/playercontrols.h"
#include "game/ai/playercharacter.h"
#include "game/gameenums.h"
#include "game/interface/inventory3dmanager.h"
#include "game/interface/inventoryuseruiinterface.h"
#include "game/interface/menus/examineconfirmmenu.h"
#include "game/interface/menus/examinemenu.h"
#include "game/interface/menus/examinemenu.local.h"
#include "game/interface/menus/favoritesmenu.h"
#include "game/interface/menus/workbenchmenubase.h"
#include "game/interface/uiutils.h"
#include "game/misc/taskqueueinterface.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "scaleform/gfx/gfx_player.h"
#include "shared/ai/tescondition.h"
#include "shared/extradata/bgsobjectinstanceextra.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/formcomponents/bgskeywordform.h"
#include "shared/formcomponents/bgsmod_filter.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesfullname.h"
#include "shared/formcomponents/tesvalueform.h"
#include "shared/misc/bgsinventoryinterface.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/misc/vatseffectcontrol.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/gameplay/bgscomponent.h"
#include "shared/tesforms/gameplay/bgsdefaultobject.h"
#include "shared/tesforms/gameplay/bgsdefaultobjectmanager.h"
#include "shared/tesforms/gameplay/bgslistform.h"
#include "shared/tesforms/gameplay/bgssounddescriptorform.h"
#include "shared/tesforms/objects/bgsconstructibleobject.h"
#include "shared/tesforms/objects/bgsmod_bridge.h"
#include "shared/tesforms/objects/bgsmod_object.h"
#include "shared/tesforms/objects/bgsmod_property.h"
#include "shared/tesforms/objects/tesfurniture.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/objects/tesobjectmisc.h"
#include "shared/tesforms/world/tesobjectrefr.h"

namespace UIUtils { void PlayMenuSound(const char *); }
namespace nsUIUtils { extern TESBoundObject *pModdedObject; }
namespace nsUIUtils { extern const TBO_InstanceData *pModdedInstanceData; }
extern NiPointer<PlayerCharacter> pPlayer;
namespace { extern const char *pBuildConfirmButtonLabelC; }
int BSsprintf(char *, unsigned __int64, const char *, ...);
namespace InterfaceStrings { const BSFixedString &QExamineMenu(); }
#undef BS_FILE
#define BS_FILE "Interface\\Menus\\ExamineMenu.cpp"

extern BGSDefaultObject ExamineMenuCraftingLoopSound_DO;
extern BGSDefaultObject InspectMenu_NullMod;
extern BGSDefaultObject ModMenuSlotKeywordList;
extern BGSDefaultObject WorkbenchScrappableKeyword;
extern BSTimer appTimer;
extern SettingT<GameSettingCollection> fWorkbenchExperienceBase;
extern SettingT<GameSettingCollection> fWorkbenchExperienceMax;
extern SettingT<GameSettingCollection> fWorkbenchExperienceMult;
extern SettingT<INISettingCollection> fInspectModeTriggerRepeatRate;
namespace nsUIUtils {
extern TESBoundObject *pModdedObject;
}
namespace nsUIUtils {
extern const TBO_InstanceData *pModdedInstanceData;
}
namespace BGSInventoryItemUtils { int GetInventoryValue(TESBoundObject *apBaseObj, const ExtraDataList &arExtra); }
namespace BGSTypedFormValuePair { unsigned int FindIndexForForm(const TESForm *apForm, BSTArray<BSTTuple<TESForm *, SharedVal> > *apPairs); }
namespace GamePlayFormulas { unsigned int GetAdjustedScrapCount(const TESForm &arRewardItem, unsigned int aOriginalCount, bool aBuildable, bool aMiscItem); }
namespace InventoryUserUIUtils { void PopulateMenuObj(BSPointerHandle<TESObjectREFR> ahInventoryRef, const InventoryUserUIInterfaceEntry &arEntry, Scaleform::GFx::Value &arMenuObj); }
namespace ItemCrafted { void NotifyOfItemCrafted(const TESFurniture *apWorkbench, const BGSConstructibleObject *apRecipe); }
namespace TESObjectREFR_Events { void SendOnPlayerModArmorWeapon(TESBoundObject *apObject, BGSMod::Attachment::Mod *apModObject); }
namespace UIUtils {
bool ShouldShowModSlot(const BGSKeyword *apKeyword, const BGSInventoryItem *apItem, const BGSInventoryItem::Stack *apStack, const BSScrapArray<NiPointer<TESObjectREFR> > &arLooseModContainersA);
}
namespace UIUtils {
void CreateManagedString(Scaleform::GFx::Movie &apDestVal, Scaleform::GFx::Value *apInputString, const char *UTFString);
}
namespace UIUtils {
void PlayMenuSound(const char *apSoundNameA);
}
namespace Workshop {
unsigned int AdjustComponentCount(bool abRepair, unsigned int auiCount);
}
namespace Workshop {
void SendItemScrappedEvent();
}
namespace nsWorkbenchUtils { void GiveSpareChangeToPlayer(BSTArray<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal> > *apRequiredItems, BSScrapArray<BSTTuple<TESBoundObject *, unsigned int> > &aUseItems, TESObjectREFR &arRefToReceiveComponents, bool aRepairing); }

SettingT<INISettingCollection> bShowAllModRanks("bShowAllModRanks:Interface", false);
SettingT<INISettingCollection> fInspectModeTriggerRepeatRate("fInspectModeTriggerRepeatRate:Interface", 0.016666f);
SettingT<INISettingCollection> fInspectModeZoomDelta("fInspectModeZoomDelta:Interface", 20.0f);
SettingT<INISettingCollection> fInspectModeMaxZoomDistance("fInspectModeMaxZoomDistance:Interface", 42.5f);
SettingT<INISettingCollection> fInspectModeMinZoomDistance("fInspectModeMinZoomDistance:Interface", -42.5f);
SettingT<INISettingCollection> fInspectModeThumbstickAxisMin("fInspectModeThumbstickAxisMin:Interface", 0.35f);
SettingT<INISettingCollection> fInspectModeThumbstickToPanSpeed("fInspectModeThumbstickToPanSpeed:Interface", 0.5f);
SettingT<INISettingCollection> fInspectModePCControlsZoomMultiplier("fInspectModePCControlsZoomMultiplier:Interface", 3.0f);

namespace {

InspectModeRepeatHandler::InspectModeRepeatHandler() :
    RepeatTimer(0.0f), fRepeatRate(fInspectModeTriggerRepeatRate.Float()), pLastEvent(nullptr), ProcessInput(false) {}

void InspectModeRepeatHandler::HandleEvent(const ButtonEvent *apEvent) {
    float fnow = appTimer.GetTimeSeconds();
    if (apEvent->QJustPressed() && (!pLastEvent || *pLastEvent != apEvent->QRawUserEvent())) {
        pLastEvent = &apEvent->QRawUserEvent();
        RepeatTimer = fnow + fRepeatRate;
        return;
    }

    if (apEvent->QHeldDown(0.0f) && fnow > RepeatTimer) {
        pLastEvent = &apEvent->QRawUserEvent();
        RepeatTimer = fnow + fRepeatRate;
        ProcessInput = true;
        apEvent->SetHandled_Stop();
    } else if (apEvent->QReleased(0.0f)) {
        pLastEvent = &BSFixedString::QEmptyString();
        return;
    }
    apEvent->SetHandled_Stop();
}

bool InspectModeRepeatHandler::QProcessInputEvent() const {
    return ProcessInput;
}

const BSFixedString *InspectModeRepeatHandler::QLastButtonPressed() const {
    return pLastEvent;
}

InspectModeRepeatHandler InputRepeatHandler;

ScrapItemCallback::ScrapItemCallback(ExamineMenu *apThisMenu, unsigned int aIndex) : ICallback(apThisMenu), ItemIndex(aIndex) {}

void ScrapItemCallback::OnAccept() {
    pThisMenu->ScrapCurrentItem(ItemIndex);
}

ExitCallback::ExitCallback(ExamineMenu *apThisMenu) : ICallback(apThisMenu) {}

void ExitCallback::OnAccept() {
    pThisMenu->QueueHide();
}

ModConfirmCallback::ModConfirmCallback(ExamineMenu *apThisMenu) : ICallback(apThisMenu) {}

void ModConfirmCallback::OnAccept() {
    pThisMenu->BuildConfirmed(false);
}

ApplyChangesFunctor::ApplyChangesFunctor(TESBoundObject *apObject, BGSObjectInstanceExtra *apExtra, const BGSMod::Attachment::Mod *apMod,
                                         unsigned char acRank, bool abRemove, bool aExcludeTemporary, char aucFavoriteIndex) :
    pExtra(apExtra), pObject(apObject), pMod(apMod), cRank(acRank), bRemove(abRemove), ExcludeTemporary(aExcludeTemporary),
    ucFavoriteIndex(aucFavoriteIndex) {}

void ApplyChangesFunctor::WriteDataImpl(TESBoundObject &, BGSInventoryItem::Stack &arStack) {
    if (!ExcludeTemporary || !arStack.IsTemporary()) {
        ExtraDataList &rextralist = arStack.QExtra();
        rextralist.RemoveExtra(EXTRA_OBJECTINSTANCE);
        rextralist.RemoveExtra(EXTRA_INSTANCE_DATA);
        if (!pExtra)
            pExtra = new BGSObjectInstanceExtra;
        if (pMod) {
            unsigned char crank = cRank ? cRank : BGSMod::Attachment::Mod::CalculateRankForPlayerMadeMod(*pObject, *pMod);
            if (bRemove)
                pExtra->RemoveMod(pMod, 0xFF);
            else
                pExtra->AddMod(*pMod, 0, crank, true);
        }
        pExtra->RemoveInvalidMods(pObject->GetFormComponentT<BGSAttachParentArray>());
        rextralist.AddExtra(pExtra);
        rextralist.CreateInstanceData(pObject, true);
        if (ucFavoriteIndex != static_cast<char>(0xFE))
            rextralist.SetFavorite(ucFavoriteIndex);
    }
}

}  // namespace

void ExamineMenu::SetUpExamineMenu() {
    SetFlag(UIMF_REQUIRES_UPDATE | UIMF_UPDATE_USES_CURSOR | UIMF_INVENTORY_ITEM_MENU | UIMF_CUSTOM_RENDERING);
    ucDepthPriority = 9;
    BSScaleformManager::QInstance().LoadMovie(*this, pUIMovie, InterfaceStrings::QExamineMenu(), "root1.BaseInstance",
                                              Scaleform::GFx::Movie::SM_ExactFit, 0.0f);
    BSInputEnableManager::QInstance().AllocateNewLayer(spInputLayer, "ExamineMenu Input Layer");
    if (spInputLayer)
        spInputLayer->EnableUserEvent(UserEvents::UEF_MAIN_FOUR, false, UserEvents::SENDER_MENU);
    NiRect<float> renderArea(0.0f, 1.0f, 0.0f, 1.0f);
    SetViewportRect(renderArea);
    SlotObjects.SetSize(32);
    _3DModelManager.SetCenterOnBoundCenter(true);
    MenuCursor::QInstance().GetCursorConstraints(MenuCursorLeftPct, MenuCursorRightPct, MenuCursorTopPct, MenuCursorBottomPct);
    MenuCursor::QInstance().ClearConstraints();
    PlayerControls::QInstance().SetBlockPlayerInput(true);
    ScrappableItemsMap.Clear();
    BGSKeyword *pscrappableKeyword = static_cast<BGSKeyword *>(WorkbenchScrappableKeyword.QForm());
    TESDataHandler::QInstance().ForEachFormOfType(COBJ_ID, [&](TESForm *apForm) -> BSContainer::ForEachResult {
        BGSConstructibleObject *pobject = static_cast<BGSConstructibleObject *>(apForm);
        if (pobject && !pobject->GetDeleted()) {
            TESForm *pcreatedItem = pobject->QCreatedItem();
            if (pcreatedItem) {
                bool bscrappable = pscrappableKeyword ? pobject->HasFilterKeyword(pscrappableKeyword) : false;
                if (pcreatedItem->GetFormType() == FLST_ID && bscrappable)
                    ScrappableItemsMap.SetAt(pcreatedItem->GetFormID(), pobject->GetFormID());
            }
        }
        return BSContainer::Continue;
    });
}

namespace {

FindFormFunc::FindFormFunc(TESForm *apForm) : pForm(apForm), bfound(false) {}

void FindFormFunc::Visit(unsigned int, const Scaleform::GFx::Value &val) {
    Scaleform::GFx::Value formID;
    val.GetMember("formID", &formID);
    if (formID.GetUInt() == pForm->GetFormID()) {
        bfound = true;
        Item = val;
    }
}

MiscItemFinder::MiscItemFinder(ExamineMenu &arExamineMenu, TESBoundObject *apIngredient, Scaleform::GFx::Value *apOutArray,
                               Scaleform::GFx::Movie &arUIMovie, unsigned int auiCount,
                               BSTArray<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal> > *apRequiredItems,
                               const BGSInventoryList &arOptimizedList) :
    pSearchIngredient(apIngredient), pOutItemsA(apOutArray), pUIMovie(&arUIMovie), uiCount(auiCount), uiAccountedFor(0) {
    arExamineMenu.GenerateBestRecipe(apRequiredItems, arOptimizedList, RequiredItems);
}

BSContainer::ForEachResult MiscItemFinder::operator()(const BGSInventoryItem &arItem) {
    if (!arItem.QObject() || arItem.GetStackAt(0)->QExtra().HasQuestObjectAlias())
        return BSContainer::Continue;

    unsigned int uihas = 0;
    TESObjectMISC *pmisc = GetFormAsTypeChecked<TESObjectMISC>(arItem.QObject());
    BGSComponent *psearchComponent = GetFormAsTypeChecked<BGSComponent>(pSearchIngredient);
    if (pmisc && psearchComponent) {
        unsigned int count = BGSTypedFormValuePair::GetFormValue(pmisc->QComponentData(), psearchComponent);
        if (count) {
            unsigned int itemCount = 0;
            arItem.ForEachStack([&itemCount](const BGSInventoryItem::Stack &arStack) -> BSContainer::ForEachResult {
                itemCount += arStack.QCount();
                return BSContainer::Continue;
            });
            uihas = itemCount * count;
        }
    } else if (arItem.QObject() == pSearchIngredient) {
        arItem.ForEachStack([&uihas](const BGSInventoryItem::Stack &arStack) -> BSContainer::ForEachResult {
            uihas += arStack.QCount();
            return BSContainer::Continue;
        });
    }

    if (uihas) {
        Scaleform::GFx::Value obj;
        FindFormFunc find(arItem.QObject());
        pOutItemsA->VisitElements(&find);
        if (find.bfound) {
            Scaleform::GFx::Value tmpVal, tmpArray;
            find.Item.GetMember("filterFlag", &tmpVal);
            tmpVal.SetUInt(tmpVal.GetUInt() | (1 << uiCount));
            find.Item.SetMember("filterFlag", tmpVal);
            find.Item.GetMember("componentCountA", &tmpArray);
            tmpVal.SetUInt(uihas);
            tmpArray.SetElement(uiCount, tmpVal);
            find.Item.SetMember("usedCount", tmpVal);
            uiAccountedFor += tmpVal.GetUInt();
        } else {
            pUIMovie->CreateObject(&obj);
            Scaleform::GFx::Value tmpVal, tmpArray;
            tmpVal.SetUInt(arItem.QObject()->GetFormID());
            obj.SetMember("formID", tmpVal);
            tmpVal.SetString(arItem.GetDisplayFullName(0));
            obj.SetMember("text", tmpVal);
            tmpVal.SetUInt(arItem.GetStackAt(0)->QCount());
            obj.SetMember("invCount", tmpVal);
            uiAccountedFor += uihas;
            obj.SetMember("usedCount", static_cast<Scaleform::UInt32>(uihas));
            tmpVal.SetUInt(1 << uiCount);
            obj.SetMember("filterFlag", tmpVal);
            tmpVal.SetUInt(uihas);
            if (obj.GetMember("componentCountA", &tmpArray)) {
                tmpArray.SetElement(uiCount, tmpVal);
            } else {
                pUIMovie->CreateArray(&tmpArray);
                tmpArray.SetElement(uiCount, tmpVal);
                obj.SetMember("componentCountA", tmpArray);
            }
            if (BSstrlen(arItem.GetDisplayFullName(0)) > 0)
                pOutItemsA->PushBack(obj);
        }
    }
    return BSContainer::Continue;
}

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

void ExamineMenu::SetItemName(const char *apName) {
    memset(renameItemTo, 0, sizeof(renameItemTo));
    if (apName)
        BSstrcpy(renameItemTo, sizeof(renameItemTo), apName);
}

void ExamineMenu::VirtualKeyboardDone(void *apData, const char *apEnteredText) {
    ExamineMenu *pmenu = static_cast<ExamineMenu *>(apData);
    if (pmenu) {
        pmenu->SetVirtualKeyboardPendingEvt(true);
        pmenu->SetItemName(apEnteredText);
    }
}

void ExamineMenu::VirtualKeyboardUserCancelled(void *apData, const char *apEnteredText) {
    if (apData)
        static_cast<ExamineMenu *>(apData)->OnVirtualKeyboardCancel();
}

void ExamineMenu::OnVirtualKeyboardCancel() {
    Scaleform::GFx::Value argsA[1];
    argsA[0].SetString(renameItemCancelState);
    MenuObj.Invoke("CancelVirtualKeyboardNameEdit", nullptr, argsA, 1);
    bTextEntry = false;
    ControlMap::QInstance().SetTextEntryMode(false);
}

SettingT<INISettingCollection> fInspect3DScreenPositionX("fInspect3DScreenPositionX:Interface", 0.5f);
SettingT<INISettingCollection> fInspect3DScreenPositionY("fInspect3DScreenPositionY:Interface", 0.5f);
SettingT<INISettingCollection> fInspectItemScreenScale("fInspectItemScreenScale:Interface", 1.5f);

void ExamineMenu::MapCodeObjectFunctions() {
    WorkbenchMenuBase::MapCodeObjectFunctions();
    MapCodeMethodToASFunction("RegisterRequirementList", 9);
    MapCodeMethodToASFunction("UpdateItemSelectList", 10);
    MapCodeMethodToASFunction("ShowItem", 12);
    MapCodeMethodToASFunction("FillModPartArray", 13);
    MapCodeMethodToASFunction("SwitchMod", 14);
    MapCodeMethodToASFunction("ItemSelect", 15);
    MapCodeMethodToASFunction("RequestItemSelectListData", 16);
    MapCodeMethodToASFunction("StartItemSelection", 17);
    MapCodeMethodToASFunction("SetName", 18);
    MapCodeMethodToASFunction("RevertChanges", 19);
    MapCodeMethodToASFunction("CheckRequirements", 20);
    MapCodeMethodToASFunction("HasNullMod", 21);
    MapCodeMethodToASFunction("UpdateRequirements", 22);
    MapCodeMethodToASFunction("SwitchBaseItem", 23);
    MapCodeMethodToASFunction("ToggleFavoriteMod", 24);
    MapCodeMethodToASFunction("ShouldShowTagForSearchButton", 25);
    MapCodeMethodToASFunction("ToggleItemEquipped", 26);
    MapCodeMethodToASFunction("RepairSelectedItem", 27);
    MapCodeMethodToASFunction("CanRepairSelectedItem", 28);
    MapCodeMethodToASFunction("IsSelectedItemEquipped", 29);
    MapCodeMethodToASFunction("ScrapItem", 30);
    MapCodeMethodToASFunction("SetItemSelectValuesForComponents", 31);
    MapCodeMethodToASFunction("OnBuildFailed", 32);
    MapCodeMethodToASFunction("StartRotate3DItem", 33);
    MapCodeMethodToASFunction("EndRotate3DItem", 34);
    MapCodeMethodToASFunction("RemoveHighlight", 35);
    MapCodeMethodToASFunction("ZoomIn", 36);
    MapCodeMethodToASFunction("ZoomOut", 37);
}

void ExamineMenu::RepairSelectedItem() {}

namespace {

// What follows the last underscore of a name, or all of it.
const char *ParseNodeName(const char *apName) {
    const char *presult = apName;
    const char *pcurr = apName;
    int c = *pcurr++;
    while (c) {
        if (c == '_')
            presult = pcurr;
        c = *pcurr++;
    }
    return presult;
}

}  // namespace

void ExamineMenu::FindWeaponMods(TESBoundObject *apObj, Scaleform::GFx::Value &arModList) {
    auto sortedInsertFunctor = [](const BSTTuple<NiAVObject *, const BGSKeyword *> &aItem1,
                                  const BSTTuple<NiAVObject *, const BGSKeyword *> &aItem2) -> int {
        unsigned int uiItem1Pos = 0xFFFFFFFF;
        unsigned int uiItem2Pos = 0xFFFFFFFF;
        unsigned int uipos = 0;
        if (ModMenuSlotKeywordList.QForm()) {
            static_cast<BGSListForm *>(ModMenuSlotKeywordList.QForm())->ForEachInList([&](TESForm *apForm) -> BSContainer::ForEachResult {
                BGSKeyword *pkey = GetFormAsTypeChecked<BGSKeyword>(apForm);
                if (pkey == aItem1.Second)
                    uiItem1Pos = uipos;
                if (pkey == aItem2.Second)
                    uiItem2Pos = uipos;
                uipos++;
                return uiItem1Pos != 0xFFFFFFFF && uiItem2Pos != 0xFFFFFFFF ? BSContainer::Stop : BSContainer::Continue;
            });
        }
        if (uiItem2Pos > uiItem1Pos)
            return -1;
        else if (uiItem2Pos < uiItem1Pos)
            return 1;
        return 0;
    };

    auto lambda = [this, &sortedInsertFunctor](BGSKeyword *aKeyword) -> BSContainer::ForEachResult {
        const char *pname = ParseNodeName(aKeyword->GetFormEditorID());
        NiPointer<NiAVObject> spmodel(GetCurrent3D());
        if (spmodel && !BSstrempty(pname)) {
            char nodeName[MAX_PATH] = "\0";
            BSstrcpy(nodeName, sizeof(nodeName), "P-");
            BSstrcat(nodeName, sizeof(nodeName), pname);
            if (ShouldShowModSlot(aKeyword)) {
                NiAVObject *pobj = spmodel->GetObjectByName(BSFixedString(nodeName));
                if (pobj) {
                    if (BSstrlen(aKeyword->GetDisplayName()) > 0)
                        SortedInsert(SlotObjects, BSTTuple<NiAVObject *, const BGSKeyword *>(pobj, aKeyword), sortedInsertFunctor);
                } else {
                    NiNode *pnode = NiNew NiNode;
                    TaskQueueInterface::GetInstance()->QueueNodeAttach(pnode, spmodel->IsNode(), true, false);
                    pnode->SetName(BSFixedString(nodeName));
                    SortedInsert(SlotObjects, BSTTuple<NiAVObject *, const BGSKeyword *>(pnode, aKeyword), sortedInsertFunctor);
                }
            }
        }
        return BSContainer::Continue;
    };

    BGSAttachParentArray *parray = apObj->GetFormComponentT<BGSAttachParentArray>();
    if (parray)
        parray->ForEachKeyword(lambda);

    BGSObjectInstanceExtra *pmodextra = GetObjectInstanceExtra();
    if (pmodextra) {
        pmodextra->ForEachAttachmentAndIndex([&](BGSMod::Attachment::Mod &arMod, unsigned char) -> BSContainer::ForEachResult {
            parray = arMod.GetFormComponentT<BGSAttachParentArray>();
            if (parray)
                parray->ForEachKeyword(lambda);
            return BSContainer::Continue;
        }, false);
    }

    if (pKeyword && bHighlightStoredItem) {
        uiSlotObjectIndex = 0;
        SlotObjects.ForEach([this](BSTTuple<NiAVObject *, const BGSKeyword *> atuple) -> BSContainer::ForEachResult {
            if (atuple.Second == pKeyword)
                return BSContainer::Stop;
            uiSlotObjectIndex++;
            return BSContainer::Continue;
        });
        if (uiSlotObjectIndex >= SlotObjects.QSize())
            uiSlotObjectIndex = 0;
        if (!SlotObjects.QEmpty())
            HighlightWeaponPart();
        bHighlightStoredItem = false;
        pKeyword = nullptr;
    } else if (SlotObjects.QSize() > uiSlotObjectIndex) {
        HighlightWeaponPart();
    }

    BGSKeyword *pinspectMenuNullModKeyword = InspectMode ? static_cast<BGSKeyword *>(InspectMenu_NullMod.QForm()) : nullptr;
    Scaleform::GFx::Value entryList;
    bool bfound = arModList.GetMember("entryList", &entryList);
    if (bfound) {
        entryList.ClearElements();
        SlotObjects.ForEach([this, &pinspectMenuNullModKeyword, &entryList](BSTTuple<NiAVObject *, const BGSKeyword *> atuple) -> BSContainer::ForEachResult {
            Scaleform::GFx::Value obj;
            pUIMovie->CreateObject(&obj);
            bool bnameFound = false;
            Scaleform::GFx::Value slotName(atuple.Second->GetDisplayName());
            obj.SetMember("slotName", slotName);
            obj.SetMember("enabled", true);

            BGSObjectInstanceExtra *pmodextra = GetObjectInstanceExtra();
            if (pmodextra) {
                pmodextra->ForEachAttachmentIndexAndRank([&](BGSMod::Attachment::Mod &arMod, unsigned char, unsigned char acRank) -> BSContainer::ForEachResult {
                    if (arMod.QAttachPoint().GetKeyword() == atuple.Second && !arMod.QModCollection() && !BSstrempty(arMod.GetFullName())
                        && (!pinspectMenuNullModKeyword || !arMod.HasFilterKeyword(pinspectMenuNullModKeyword))) {
                        bool bnotEmpty = true;
                        TESDataHandler::QInstance().ForEachFormOfType(COBJ_ID, [&](TESForm *apForm) -> BSContainer::ForEachResult {
                            BGSConstructibleObject *pobject = GetFormAsTypeChecked<BGSConstructibleObject>(apForm);
                            if (pobject && !pobject->GetDeleted()) {
                                if (pobject->QCreatedItem() == &arMod)
                                    bnotEmpty = pobject->QRequiredItems() != nullptr;
                            }
                            return BSContainer::Continue;
                        });
                        char ptemp[MAX_PATH];
                        memset(ptemp, 0, sizeof(ptemp));
                        if (bnotEmpty && acRank > 1)
                            BSsprintf(ptemp, sizeof(ptemp), "%s %s", arMod.GetFullName(), GetRankSuffix(acRank));
                        else
                            BSstrcpy(ptemp, sizeof(ptemp), arMod.GetFullName());
                        Scaleform::GFx::Value str;
                        UIUtils::CreateManagedString(*pUIMovie, &str, ptemp);
                        obj.SetMember("text", str);
                        obj.SetMember("noScroll", !InspectMode);
                        obj.SetMember("rank", static_cast<Scaleform::UInt32>(acRank));
                        str.SetUndefined();
                        obj.SetMember("filterFlag", static_cast<Scaleform::SInt32>(ShouldShowModSlot(atuple.Second) ? 1 : 2));
                        entryList.PushBack(obj);
                        bnameFound = true;
                        return BSContainer::Stop;
                    }
                    return BSContainer::Continue;
                }, false);
            }

            if (!InspectMode && !bnameFound && atuple.Second->GetDisplayName() && BSstrlen(atuple.Second->GetDisplayName()) > 0) {
                obj.SetMember("filterFlag", static_cast<Scaleform::SInt32>(ShouldShowModSlot(atuple.Second) ? 1 : 2));
                obj.SetMember("text", atuple.Second->GetDisplayName());
                entryList.PushBack(obj);
            }
            return BSContainer::Continue;
        });

        if (InspectMode && entryList.GetArraySize() == 0) {
            Scaleform::GFx::Value obj;
            pUIMovie->CreateObject(&obj);
            obj.SetMember("text", "$None");
            obj.SetMember("noScroll", !InspectMode);
            obj.SetMember("filterFlag", static_cast<Scaleform::SInt32>(1));
            entryList.PushBack(obj);
        }
    }

    Scaleform::GFx::Value filterer;
    arModList.GetMember("filterer", &filterer);
    filterer.SetMember("itemFilter", static_cast<Scaleform::SInt32>(1));
    arModList.SetMember("entryList", entryList);
}

void ExamineMenu::BuildPossibleModList(TESBoundObject *apObj) {
    ModChoiceArray.Clear(true);
    pNullMod = nullptr;
    Scaleform::GFx::Value currentSlotObjectIndex;
    if (ModSlotList.GetMember("selectedIndex", &currentSlotObjectIndex) && currentSlotObjectIndex.IsInt())
        uiSlotObjectIndex = currentSlotObjectIndex.GetInt() >= 0 ? currentSlotObjectIndex.GetInt() : 0;
    const BGSKeyword *pkeyword = uiSlotObjectIndex < SlotObjects.QSize() ? SlotObjects[uiSlotObjectIndex].Second : nullptr;
    const InventoryUserUIInterfaceEntry &rcurrEntry = InvInterface.GetEntry(GetSelectedIndex());
    const BGSInventoryItem *pitem = BGSInventoryInterface::QInstance().RequestInventoryItem(rcurrEntry.QInvHandle());
    const BGSInventoryItem::Stack *pstack = pitem ? pitem->GetStackAt(rcurrEntry.QStackID(0)) : nullptr;

    auto forEachRecipe = [&](TESForm *apForm) -> BSContainer::ForEachResult {
        BGSConstructibleObject *pobject = !apForm->GetDeleted() ? static_cast<BGSConstructibleObject *>(apForm) : nullptr;
        TESForm *pcreated = pobject ? pobject->QCreatedItem() : nullptr;
        if (pcreated && pcreated->GetFormType() == OMOD_ID) {
            BGSMod::Attachment::Mod *pmod = static_cast<BGSMod::Attachment::Mod *>(pobject->QCreatedItem());
            if (pmod && pmod->QAttachPoint().GetKeyword() == pkeyword) {
                bool bcanBuild = true;
                const TESCondition &rconditions = pobject->QConditions();
                if (!rconditions.IsEmpty()) {
                    nsUIUtils::pModdedObject = apObj;
                    nsUIUtils::pModdedInstanceData = pitem->GetInstanceData(rcurrEntry.QStackID(0));
                    ConditionCheckParams params(pPlayer, pPlayer, nullptr);
                    bcanBuild = rconditions.IsTrueForAllButFunction(params, 0x11C0);
                    nsUIUtils::pModdedObject = nullptr;
                    nsUIUtils::pModdedInstanceData = nullptr;
                }
                if (bcanBuild && pmod->CanBeUsedOnForm(apObj, pstack->QExtra())) {
                    if (pmod->HasFilterKeyword(static_cast<BGSKeyword *>(BGSDefaultObjectManager::GetDefaultObject(DO_CRAFTING_NULL_MOD)))) {
                        pNullMod = pmod;
                    } else if (pobject->QRequiredItems()) {
                        unsigned char crank = BGSMod::Attachment::Mod::CalculateRankForPlayerMadeMod(*apObj, *pmod);
                        do {
                            ModChoiceArray.Add(pobject, pmod, crank);
                        } while (--crank);
                    } else {
                        ModChoiceArray.Add(pobject, pmod, static_cast<unsigned char>(1));
                    }
                }
            }
        }
        return BSContainer::Continue;
    };

    auto forEachInvItem = [&](const BGSInventoryItem &arItem) -> BSContainer::ForEachResult {
        if (arItem.QObject() && arItem.QObject()->GetFormType() == MISC_ID) {
            TESDataHandler::QInstance().ForEachFormOfType(OMOD_ID, [&](TESForm *apForm) -> BSContainer::ForEachResult {
                BGSMod::Attachment::Mod *pmod = static_cast<BGSMod::Attachment::Mod *>(apForm);
                if (pmod && pmod->GetLooseMod() == arItem.QObject() && pmod->QAttachPoint().GetKeyword() == pkeyword
                    && pmod->CanBeUsedOnForm(apObj, pstack->QExtra())) {
                    bool bfound = false;
                    for (WorkbenchMenuBase::ModChoiceData &data : ModChoiceArray) {
                        if (data.pMod == pmod) {
                            bfound = true;
                            break;
                        }
                    }
                    if (!bfound)
                        ModChoiceArray.Add(nullptr, pmod, static_cast<unsigned char>(1));
                }
                return BSContainer::Continue;
            });
        }
        return BSContainer::Continue;
    };

    if (pstack) {
        TESDataHandler::QInstance().ForEachFormOfType(COBJ_ID, forEachRecipe);
        spSharedContainerRef->ForEachInventoryItem(forEachInvItem);
    }
    SortModChoiceArray();
}

void ExamineMenu::RecursiveWeaponTree(NiNode *apNode) {
    for (unsigned int uiindex = 0; uiindex < apNode->GetArrayCount(); ++uiindex) {
        NiAVObject *pobj = apNode->GetAt(uiindex);
        if (pobj) {
            NiObjectNET *node = pobj->IsNode();
            if (!pobj->GetExtraData(BSConnectPoint::ChildOrigin::Tag())) {
                bool bignoreNode = node && BSstrlen(node->GetName().QString()) > 2 && *node->GetName().QString() == 'P'
                    && node->GetName().QString()[1] == '-';
                if (!node) {
                    BSTSmartPointer<VatsEffectTarget> sptarget(new VatsEffectTarget(pobj));
                    VatsEffectControl::AddTarget(sptarget);
                } else if (!bignoreNode)
                    RecursiveWeaponTree(static_cast<NiNode *>(node));
            }
        }
    }
}

void ExamineMenu::SwitchMod(int aiIndex, Scaleform::GFx::Value &aEntryList) {
    if (aEntryList.IsArray())
        aEntryList.ClearElements();
    uiLastModChoiceIndex = uiModChoiceIndex;
    if (aiIndex >= 0 || aiIndex < static_cast<int>(ModChoiceArray.QSize()))
        uiModChoiceIndex = aiIndex;
    AttachModToPreview(true);
    auto lambda = [&aEntryList, this](TESForm *apObj, unsigned int) -> BSContainer::ForEachResult {
        if (apObj->GetFormType() == KYWD_ID && aEntryList.IsArray()) {
            Scaleform::GFx::Value tmpObj;
            pUIMovie->CreateObject(&tmpObj);
            tmpObj.SetMember("text", static_cast<BGSKeyword *>(apObj)->GetDisplayName());
            aEntryList.PushBack(tmpObj);
        }
        return BSContainer::Continue;
    };
    if (uiModChoiceIndex < ModChoiceArray.QSize() && ModChoiceArray[uiModChoiceIndex].pRecipe)
        BGSTypedFormValuePair::ForEachPair(lambda, ModChoiceArray[uiModChoiceIndex].pRequiredItems);
}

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

int ExamineMenu::GetSelectedIndex() const {
    Scaleform::GFx::Value selectedIndex;
    ItemList.GetMember("selectedIndex", &selectedIndex);
    return selectedIndex.IsInt() ? selectedIndex.GetInt() : -1;
}

void ExamineMenu::RevertToInventoryItem() {
    _3DModelManager.StoreModelPosition();
    CreateModdedInventoryItem();
    ShowCurrent3D();
    UpdateItemCard(false);
}

void ExamineMenu::UpdateModChoiceList() {
    TESBoundObject *pobj = GetCurrentObj();
    if (pobj) {
        Scaleform::GFx::Value gfxselectedIndex(static_cast<Scaleform::SInt32>(-1));
        Scaleform::GFx::Value entryList;
        ModChoiceList.GetMember("entryList", &entryList);
        entryList.ClearElements();
        BuildPossibleModList(GetCurrentObj());
        if (ModChoiceArray.QSize() > 0) {
            int iselectedIndex = -1;
            int iindex = 0;
            BGSObjectInstanceExtra *pmodextra = GetObjectInstanceExtra();
            bool modFound = false;
            ModChoiceArray.ForEach([&](const WorkbenchMenuBase::ModChoiceData &apObj) -> BSContainer::ForEachResult {
                const BGSMod::Attachment::Mod *pmod = apObj.pMod;
                Scaleform::GFx::Value tmpObj, nullMod;
                pUIMovie->CreateObject(&tmpObj);
                nullMod.SetBoolean(pmod->HasFilterKeyword(static_cast<BGSKeyword *>(BGSDefaultObjectManager::GetDefaultObject(DO_CRAFTING_NULL_MOD))));
                tmpObj.SetMember("nullMod", nullMod);
                unsigned char crank = apObj.cRank;
                char ptemp[MAX_PATH];
                memset(ptemp, 0, sizeof(ptemp));
                if (crank > 1 && !nullMod.GetBool())
                    BSsprintf(ptemp, sizeof(ptemp), "%s %s", pmod->GetFullName(), GetRankSuffix(crank));
                else
                    BSstrcpy(ptemp, sizeof(ptemp), pmod->GetFullName());
                Scaleform::GFx::Value str;
                UIUtils::CreateManagedString(*pUIMovie, &str, BSstrlen(ptemp) > 0 ? ptemp : pmod->GetFormEditorID());
                tmpObj.SetMember("text", str);
                tmpObj.SetMember("noScroll", true);

                bool looseModFound = false;
                spSharedContainerRef->ForEachInventoryItem([&](const BGSInventoryItem &arItem) -> BSContainer::ForEachResult {
                    TESBoundObject *pobj = arItem.QObject();
                    if (pobj && pobj->GetFormType() == MISC_ID) {
                        unsigned int uirank = 0;
                        arItem.ForEachExtraList([&uirank](const ExtraDataList &arExtra) -> BSContainer::ForEachResult {
                            uirank = arExtra.GetModRank();
                            return uirank > 0 ? BSContainer::Stop : BSContainer::Continue;
                        });
                        if (pobj->IsLooseMod() && apObj.pMod == static_cast<TESObjectMISC *>(pobj)->GetDefaultMod()
                            && (QIgnoreRank() || apObj.cRank == uirank)) {
                            tmpObj.SetMember("hasLooseMod", true);
                            tmpObj.SetMember("looseModRank", static_cast<Scaleform::UInt32>(uirank));
                            looseModFound = true;
                        }
                    }
                    return looseModFound ? BSContainer::Stop : BSContainer::Continue;
                });
                tmpObj.SetMember("rank", static_cast<Scaleform::UInt32>(crank));
                BSString modDescription;
                pmod->GetDescription(modDescription, nullptr);
                tmpObj.SetMember("description", modDescription.QString());

                SetDataForConditionCheck();
                tmpObj.SetMember("hasRequired",
                                 (BGSConstructibleObject::ListHasRequiredItems(apObj.pRequiredItems, OptimizedAutoBuildInv, nullptr, false)
                                  && (!apObj.pRecipe || apObj.pRecipe->QConditions().IsEmpty() || apObj.pRecipe->QConditions().IsTrue(pPlayer, pPlayer)))
                                     || looseModFound);
                nsUIUtils::pModdedObject = nullptr;
                nsUIUtils::pModdedInstanceData = nullptr;

                Scaleform::GFx::Value tmpVal;
                tmpVal.SetBoolean(FavoritesManager::QInstance().IsModFavorite(apObj.pRecipe));
                tmpObj.SetMember("modTaggedForSearch", tmpVal);
                Scaleform::GFx::Value tmpArray;
                pUIMovie->CreateArray(&tmpArray);
                if (apObj.pRecipe)
                    FillPerkArrayForRecipe(apObj, tmpArray);
                tmpObj.SetMember("perkData", tmpArray);
                entryList.PushBack(tmpObj);

                if (pmodextra && iselectedIndex == -1) {
                    pmodextra->ForEachAttachmentIndexAndRank([&](BGSMod::Attachment::Mod &arMod, unsigned char aIndex, unsigned char acRank) -> BSContainer::ForEachResult {
                        if (&arMod == pmod && acRank == crank && (aIndex == apObj.Index || apObj.Index == 0xFF)) {
                            iselectedIndex = iindex;
                            modFound = true;
                        }
                        return BSContainer::Continue;
                    }, false);
                }
                iindex++;
                return BSContainer::Continue;
            });

            spSharedContainerRef->ForEachInventoryItem([&](const BGSInventoryItem &arItem) -> BSContainer::ForEachResult {
                TESBoundObject *pobj = arItem.QObject();
                if (pobj && pobj->GetFormType() == MISC_ID && pobj->IsLooseMod()) {
                    BGSMod::Attachment::Mod *pmod = static_cast<TESObjectMISC *>(pobj)->GetDefaultMod();
                    const BGSKeyword *pkeyword = SlotObjects[uiSlotObjectIndex].Second;
                    if (pmod->QAttachPoint().GetKeyword() == pkeyword && pmod->CanBeUsedOnForm(GetCurrentObj(), *GetItemExtraDataList())) {
                        unsigned int uiindex = Find(ModChoiceArray, arItem, 0, [&](const WorkbenchMenuBase::ModChoiceData &arModChoiceData, const BGSInventoryItem &arItem) -> bool {
                            unsigned int uirank = 0;
                            arItem.ForEachExtraList([&uirank](const ExtraDataList &arExtra) -> BSContainer::ForEachResult {
                                uirank = arExtra.GetModRank();
                                return uirank > 0 ? BSContainer::Stop : BSContainer::Continue;
                            });
                            TESBoundObject *pobj = arItem.QObject();
                            return pobj->GetFormType() == MISC_ID && pobj->IsLooseMod()
                                && arModChoiceData.pMod == static_cast<TESObjectMISC *>(pobj)->GetDefaultMod()
                                && (QIgnoreRank() || arModChoiceData.cRank == uirank);
                        });
                        if (uiindex == 0xFFFFFFFF) {
                            Scaleform::GFx::Value tmpObj, nullMod;
                            pUIMovie->CreateObject(&tmpObj);
                            nullMod.SetBoolean(pmod->HasFilterKeyword(static_cast<BGSKeyword *>(BGSDefaultObjectManager::GetDefaultObject(DO_CRAFTING_NULL_MOD))));
                            tmpObj.SetMember("nullMod", nullMod);
                            unsigned int uirank = 0;
                            arItem.ForEachExtraList([&uirank](const ExtraDataList &arExtra) -> BSContainer::ForEachResult {
                                uirank = arExtra.GetModRank();
                                return uirank > 0 ? BSContainer::Stop : BSContainer::Continue;
                            });
                            char ptemp[MAX_PATH];
                            memset(ptemp, 0, sizeof(ptemp));
                            if (uirank > 1 && !nullMod.GetBool())
                                BSsprintf(ptemp, sizeof(ptemp), "%s %s", pmod->GetFullName(), GetRankSuffix(uirank));
                            else
                                BSstrcpy(ptemp, sizeof(ptemp), pmod->GetFullName());
                            Scaleform::GFx::Value str;
                            UIUtils::CreateManagedString(*pUIMovie, &str, ptemp);
                            tmpObj.SetMember("text", str);
                            tmpObj.SetMember("hasLooseMod", true);
                            tmpObj.SetMember("looseModRank", static_cast<Scaleform::UInt32>(uirank));
                            tmpObj.SetMember("rank", static_cast<Scaleform::UInt32>(uirank));
                            BSString modDescription;
                            pmod->GetDescription(modDescription, nullptr);
                            tmpObj.SetMember("description", modDescription.QString());
                            tmpObj.SetMember("hasRequired", true);
                            unsigned char crank = static_cast<unsigned char>(uirank);
                            if (AddLooseModToModChoiceArray(pmod, crank))
                                entryList.PushBack(tmpObj);
                            if (pmodextra && iselectedIndex == -1) {
                                pmodextra->ForEachAttachmentIndexAndRank([&](BGSMod::Attachment::Mod &arMod, unsigned char, unsigned char acRank) -> BSContainer::ForEachResult {
                                    if (&arMod == pmod && acRank == crank) {
                                        iselectedIndex = iindex;
                                        modFound = true;
                                    }
                                    return BSContainer::Continue;
                                }, false);
                            }
                        }
                    }
                }
                return BSContainer::Continue;
            });

            if (iselectedIndex == -1) {
                BGSMod::Attachment::Mod *pmod = nullptr;
                unsigned char ccurrModRank = 0;
                if (pmodextra) {
                    pmodextra->ForEachAttachmentIndexAndRank([&](BGSMod::Attachment::Mod &arMod, unsigned char, unsigned char acRank) -> BSContainer::ForEachResult {
                        if (arMod.QAttachPoint().GetKeyword() == SlotObjects[uiSlotObjectIndex].Second && !arMod.QModCollection()
                            && BSstrlen(arMod.GetFullName()) > 0) {
                            pmod = &arMod;
                            ccurrModRank = acRank;
                            return BSContainer::Stop;
                        }
                        return BSContainer::Continue;
                    }, false);
                }
                if (pmod && pmod != pNullMod) {
                    Scaleform::GFx::Value tmpObj;
                    pUIMovie->CreateObject(&tmpObj);
                    tmpObj.SetMember("text", pmod->GetFullName());
                    ModChoiceArray.ForEach([&](const WorkbenchMenuBase::ModChoiceData &apObj) -> BSContainer::ForEachResult {
                        if (apObj.pMod == pmod && apObj.cRank == ccurrModRank) {
                            tmpObj.SetMember("hasRequired", BGSConstructibleObject::ListHasRequiredItems(apObj.pRequiredItems, OptimizedAutoBuildInv, nullptr, false));
                            modFound = true;
                            return BSContainer::Stop;
                        }
                        return BSContainer::Continue;
                    });
                    if (AddLooseModToModChoiceArray(pmod, ccurrModRank))
                        entryList.PushBack(tmpObj);
                    iselectedIndex = iindex;
                } else {
                    iselectedIndex = 0;
                }
            }

            if (ShouldInitToFirstMod())
                gfxselectedIndex.SetInt(iselectedIndex);
            Scaleform::GFx::Value selectedObj, tmpVal;
            if (entryList.GetElement(iselectedIndex, &selectedObj) && modFound)
                selectedObj.SetMember("equipState", static_cast<Scaleform::SInt32>(1));
        }

        ModChoiceList.SetMember("entryList", entryList);
        uiModChoiceIndex = gfxselectedIndex.GetInt();
        ModChoiceList.Invoke("RefreshList", nullptr);
        ModChoiceList.SetMember("selectedIndex", gfxselectedIndex);
        QueueItemHighlight();
        MenuObj.Invoke("UpdateButtons", nullptr);
    }
}

bool ExamineMenu::ModdedItemHasKeyword(BGSKeyword *apKeyword) {
    BGSKeywordForm *pFormAsKeywordForm = BGSKeywordForm::GetFormAsKeywordForm(nsUIUtils::pModdedObject);
    if (pFormAsKeywordForm)
        return pFormAsKeywordForm->HasKeyword(apKeyword, nsUIUtils::pModdedInstanceData);
    return false;
}

void ExamineMenu::UpdateItemSelectList() {
    if (ModChoiceArray.QSize() > 0) {
        unsigned int uicount = 0;
        Scaleform::GFx::Value itemArray, categoryName;
        pUIMovie->CreateArray(&itemArray);
        pUIMovie->CreateArray(&categoryName);
        auto lambda = [&](TESForm *apForm, unsigned int auiCount) -> BSContainer::ForEachResult {
            if (apForm->IsBoundObject() && BSstrlen(TESFullName::GetFullName(apForm)) > 0) {
                MiscItemFinder invfunc(*this, static_cast<TESBoundObject *>(apForm), &itemArray, *pUIMovie, uicount,
                                       ModChoiceArray[uiModChoiceIndex].pRequiredItems, OptimizedAutoBuildInv);
                spSharedContainerRef->ForEachInventoryItem(invfunc);
                Scaleform::GFx::Value tmpObj;
                pUIMovie->CreateObject(&tmpObj);
                Scaleform::GFx::Value tmpVal;
                tmpVal.SetString(TESFullName::GetFullName(apForm));
                tmpObj.SetMember("text", tmpVal);
                tmpVal.SetUInt(auiCount);
                tmpObj.SetMember("requiredCount", tmpVal);
                tmpVal.SetUInt(invfunc.QAccountedFor());
                tmpObj.SetMember("accountedFor", tmpVal);
                tmpVal.SetUInt(apForm->GetFormID());
                tmpObj.SetMember("componentFormID", tmpVal);
                tmpObj.SetMember("enabled", true);
                categoryName.PushBack(tmpObj);
            }
            uicount++;
            return BSContainer::Continue;
        };
        if (uiModChoiceIndex < ModChoiceArray.QSize())
            BGSTypedFormValuePair::ForEachPair(lambda, ModChoiceArray[uiModChoiceIndex].pRequiredItems);

        Scaleform::GFx::Value selectedIndex;
        RequirementsList.GetMember("selectedIndex", &selectedIndex);
        Scaleform::GFx::Value filterer;
        ItemSelectList.GetMember("filterer", &filterer);
        filterer.SetMember("itemFilter", static_cast<Scaleform::SInt32>(1 << (selectedIndex.GetInt() >= 0 ? selectedIndex.GetInt() : 0)));
        ItemSelectList.SetMember("filterer", filterer);
        ItemSelectList.SetMember("entryList", itemArray);
        ItemSelectList.SetMember("CategoryNameList", categoryName);
    }
}

namespace {

CheckItemSelectListFunc::CheckItemSelectListFunc() : bCompleteSet(true) {}

}  // namespace

void ExamineMenu::RewardExperienceForBuildingConstructibleObject(const BGSConstructibleObject *apObject, float afBase, float afMult,
    float afMax) {
    int iValue = TESValueForm::GetFormValue(apObject, 0);
    if (iValue) {
        float fxp = floorf(static_cast<unsigned int>(iValue) * afMult + afBase);
        float fValue = 1.0f;
        if (fxp >= 1.0f)
            fValue = fxp;
        if (fValue >= afMax)
            fValue = afMax;
        fxp = fValue;
        pPlayer->RewardExperience(fxp, false, 0, 0);
    }
}

void ExamineMenu::BuildConfirmed(bool aOwnerIsWorkbench) {
    PlayerCharacter::ScopedInventoryChangeMessageContext scopedMessageContext(true, false);
    InventoryUserUIInterfaceEntry &rcurrEntry = InvInterface.GetEntry(GetSelectedIndex());
    const BGSInventoryItem *pitem = BGSInventoryInterface::QInstance().RequestInventoryItem(rcurrEntry.QInvHandle());
    char quickKeyIndex = pitem->GetQuickkeyIndex(rcurrEntry.QStackID(0));
    TESBoundObject *pobject = BGSInventoryInterface::QInstance().GetObjectA(rcurrEntry.QInvHandle());
    bool bequipped = pPlayer->IsObjectStackEquipped(pobject, rcurrEntry.QStackID(0));
    if (bequipped) {
        ActorEquipManager::QInstance().UnequipObject(pPlayer, pobject, 1, nullptr, 0xFFFFFFFF, false, false, true, false, nullptr);
    }
    BGSInventoryItem::CheckStackIDFunctor comparefunc(rcurrEntry.QStackID(0));
    if (uiModChoiceIndex < ModChoiceArray.QSize())
        TESObjectREFR_Events::SendOnPlayerModArmorWeapon(pobject, ModChoiceArray[uiModChoiceIndex].pMod);

    // Gives the loose mods back that are replaced.
    BGSObjectInstanceExtra *pinitial = GetInitialObjectInstanceExtra();
    BGSObjectInstanceExtra *pcurrent = GetObjectInstanceExtra();
    if (pinitial) {
        pinitial->ForEachAttachmentIndexAndRank([&pcurrent](BGSMod::Attachment::Mod &arMod, unsigned char, unsigned char acRank) -> BSContainer::ForEachResult {
            bool bfound = false;
            TESObjectMISC *plooseMod = arMod.GetLooseMod();
            if (plooseMod && !arMod.HasFilterKeyword(static_cast<BGSKeyword *>(BGSDefaultObjectManager::GetDefaultObject(DO_CRAFTING_NULL_MOD)))) {
                pcurrent->ForEachAttachmentIndexAndRank([&](BGSMod::Attachment::Mod &arNewItemMod, unsigned char, unsigned char acNewItemRank) -> BSContainer::ForEachResult {
                    if (&arNewItemMod == &arMod && acRank == acNewItemRank)
                        bfound = true;
                    return bfound ? BSContainer::Stop : BSContainer::Continue;
                }, false);
                if (!bfound) {
                    BSTSmartPointer<ExtraDataList> spitemExtraData;
                    spitemExtraData = new ExtraDataList;
                    spitemExtraData->SetModRank(acRank);
                    pPlayer->AddInventoryItem(plooseMod, spitemExtraData, 1, nullptr, nullptr, nullptr);
                }
            }
            return BSContainer::Continue;
        }, false);
    }

    Scaleform::GFx::Value ret;
    MenuObj.Invoke("GetCurrentModAttachable", &ret);
    bool bapplicableNullMod = false;
    BGSObjectInstanceExtra *pextra = nullptr;
    bool looseMod = false;
    Scaleform::GFx::Value entryList, selectedIndex, element, rank, looseModRank;
    if (ModChoiceList.GetMember("entryList", &entryList) && ModChoiceList.GetMember("selectedIndex", &selectedIndex)
        && selectedIndex.GetInt() >= 0 && entryList.GetElement(selectedIndex.GetInt(), &element) && element.GetMember("rank", &rank)) {
        looseMod = ret.GetBool() && element.GetMember("looseModRank", &looseModRank);
        bapplicableNullMod = pNullMod && GetCurrentModSelected();
        if (!looseMod) {
            RewardExperienceForBuildingConstructibleObject(ModChoiceArray[uiModChoiceIndex].pRecipe, fWorkbenchExperienceBase.Float(),
                                                           fWorkbenchExperienceMult.Float(), fWorkbenchExperienceMax.Float());
        }
        pextra = GetObjectInstanceExtra() ? BGSObjectInstanceExtra::MakeCopy(*GetObjectInstanceExtra()) : nullptr;
        ApplyChangesFunctor writefunc(pobject, pextra, bapplicableNullMod ? pNullMod : ModChoiceArray[uiModChoiceIndex].pMod,
                                      looseMod ? looseModRank.GetUInt() : rank.GetUInt(), false, false, quickKeyIndex);
        if (rcurrEntry.GetIsFavorite())
            rcurrEntry.SetQuickkeyIndex(static_cast<char>(0xFE));
        pPlayer->FindAndWriteStackDataForInventoryItem(pobject, comparefunc, writefunc, BGSInventoryList::StandardObjectCompareCallbackFn, false);
        if (aOwnerIsWorkbench) {
            pextra = GetObjectInstanceExtra() ? BGSObjectInstanceExtra::MakeCopy(*GetObjectInstanceExtra()) : nullptr;
            ApplyChangesFunctor workbenchWriteFunc(pobject, pextra, bapplicableNullMod ? pNullMod : ModChoiceArray[uiModChoiceIndex].pMod,
                                                   looseMod ? looseModRank.GetUInt() : rank.GetUInt(), false, false, static_cast<char>(0xFE));
            BGSInventoryItem::CheckStackIDFunctor findStackFunctor(0);
            QWorkbenchRef()->FindAndWriteStackDataForInventoryItem(pobject, findStackFunctor, workbenchWriteFunc,
                                                                   BGSInventoryList::StandardObjectCompareCallbackFn, false);
        }
    }

    if (ret.GetBool()) {
        spSharedContainerRef->ForEachInventoryItem([this](const BGSInventoryItem &arItem) -> BSContainer::ForEachResult {
            TESBoundObject *pobj = arItem.QObject();
            bool bfound = false;
            unsigned int uirank = 0;
            arItem.ForEachExtraList([&uirank](const ExtraDataList &arExtra) -> BSContainer::ForEachResult {
                uirank = arExtra.GetModRank();
                return uirank > 0 ? BSContainer::Stop : BSContainer::Continue;
            });
            if (pobj->GetFormType() == MISC_ID && pobj->IsLooseMod()
                && ModChoiceArray[uiModChoiceIndex].pMod == static_cast<TESObjectMISC *>(pobj)->GetDefaultMod()
                && ModChoiceArray[uiModChoiceIndex].cRank == uirank) {
                RemoveItemFromWorkshopContainers(pobj, 1);
                bfound = true;
            }
            return bfound ? BSContainer::Stop : BSContainer::Continue;
        });
    } else {
        Scaleform::GFx::Value autoBuild;
        MenuObj.GetMember("autoBuild", &autoBuild);
        ConsumeSelectedItems(autoBuild.GetBool(), static_cast<BGSSoundDescriptorForm *>(ExamineMenuCraftingLoopSound_DO.QForm()));
    }

    if (bequipped) {
        ActorEquipManager::QInstance().EquipObject(pPlayer, pobject, rcurrEntry.QStackID(0), 1, nullptr, false, false, true, false, false);
    }
    QueueItemHighlight();
    if (bapplicableNullMod)
        AttachModToPreview(true);

    unsigned int stackID = 0;
    pitem = BGSInventoryInterface::QInstance().RequestInventoryItem(rcurrEntry.QInvHandle());
    pitem->ForEachStack([&](const BGSInventoryItem::Stack &arStack) -> BSContainer::ForEachResult {
        BSContainer::ForEachResult eresult = BSContainer::Continue;
        const ExtraDataList *pextraData = &arStack.QExtra();
        if (pextraData) {
            BSExtraData *pthisExtra = pextraData->GetExtraData(EXTRA_OBJECTINSTANCE);
            if (pthisExtra && pextra && !pextra->Compare(pthisExtra)) {
                hModItem = rcurrEntry.QInvHandle();
                ModStack = stackID;
                eresult = BSContainer::Stop;
            }
        }
        stackID++;
        return eresult;
    });
    UpdateItemList(0);
    UI::QInstance().BSTEventSource<TutorialEvent>::Notify(TutorialEvent(BSFixedString("ModdingSuccess"), nullptr));

    TESFurniture *pfurn = QWorkbenchRef() && QWorkbenchRef()->GetObjectReference()->GetFormType() == FURN_ID ?
        static_cast<TESFurniture *>(QWorkbenchRef()->GetObjectReference()) : nullptr;
    if (pfurn && !looseMod)
        ItemCrafted::NotifyOfItemCrafted(pfurn, ModChoiceArray[uiModChoiceIndex].pRecipe);
    BuildSharedContainer();
    UpdateModChoiceList();
    UpdateRequiredPartsList();
}

namespace nsWorkbenchUtils {

// Gives the components that the items used have more than is needed.
void GiveSpareChangeToPlayer(BSTArray<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal> > *apRequiredItems,
                             BSScrapArray<BSTTuple<TESBoundObject *, unsigned int> > &aUseItems, TESObjectREFR &arRefToReceiveComponents,
                             bool aRepairing) {
    BSScrapArray<BSTTuple<TESBoundObject *, unsigned int> > componentSourcesA;
    aUseItems.CopyTo(componentSourcesA);

    BGSTypedFormValuePair::ForEachPair([&componentSourcesA](TESForm *apForm, unsigned int auiCount) -> BSContainer::ForEachResult {
        componentSourcesA.ConditionalRemove([&](BSTTuple<TESBoundObject *, unsigned int> Object, bool &arRemove) -> BSContainer::ForEachResult {
            if (Object.First == apForm) {
                Object.Second -= auiCount;
                arRemove = Object.Second == 0;
            }
            return BSContainer::Continue;
        });
        return BSContainer::Continue;
    }, apRequiredItems);

    BSScrapArray<BSTTuple<TESBoundObject *, unsigned int> > spareChange;
    BSTArray<BSTTuple<TESForm *, unsigned int> > spareChangeCounts;
    auto spareChangeLambda = [&](TESForm *apForm, unsigned int auiCount) -> BSContainer::ForEachResult {
        auiCount = Workshop::AdjustComponentCount(aRepairing, auiCount);
        unsigned int required = 0;
        componentSourcesA.ForEach([&](BSTTuple<TESBoundObject *, unsigned int> Object) -> BSContainer::ForEachResult {
            unsigned int extra = 0;
            if (Object.First->GetFormType() == MISC_ID) {
                TESObjectMISC *pmisc = static_cast<TESObjectMISC *>(Object.First);
                unsigned int uicount = BGSTypedFormValuePair::GetFormValue(pmisc->QComponentData(), apForm);
                if (uicount) {
                    unsigned int countTotal = Object.Second * uicount;
                    if (auiCount - required >= countTotal) {
                        required += countTotal;
                    } else {
                        extra = countTotal - (auiCount - required);
                        required = auiCount;
                    }
                }
                unsigned int index = Find(spareChangeCounts, apForm, 0, [](BSTTuple<TESForm *, unsigned int> aItem, TESForm *apSearch) -> bool {
                    return aItem.First == apSearch;
                });
                if (index != 0xFFFFFFFF)
                    spareChangeCounts[index].Second += extra;
                else if (extra)
                    spareChangeCounts.Add(BSTTuple<TESForm *, unsigned int>(apForm, extra));
            } else if (Object.First->GetFormType() == CMPO_ID) {
                if (auiCount - required >= Object.Second) {
                    required += Object.Second;
                } else {
                    extra = Object.Second - (auiCount - required);
                    required = auiCount;
                }
                unsigned int index = Find(spareChangeCounts, apForm, 0, [](BSTTuple<TESForm *, unsigned int> aItem, TESForm *apSearch) -> bool {
                    return aItem.First == apSearch;
                });
                if (index != 0xFFFFFFFF)
                    spareChangeCounts[index].Second += extra;
                else if (extra)
                    spareChangeCounts.Add(BSTTuple<TESForm *, unsigned int>(apForm, extra));
            }
            return BSContainer::Continue;
        });
        return BSContainer::Continue;
    };
    BGSTypedFormValuePair::ForEachPair(spareChangeLambda, apRequiredItems);

    // What the items have of components that are not needed at all.
    componentSourcesA.ForEach([&](BSTTuple<TESBoundObject *, unsigned int> Object) -> BSContainer::ForEachResult {
        if (Object.First->GetFormType() == MISC_ID) {
            BGSTypedFormValuePair::ForEachPair([&](TESForm *apSourceComp, unsigned int aCount) -> BSContainer::ForEachResult {
                bool componentUsed = false;
                BGSTypedFormValuePair::ForEachPair([&](TESForm *apRequiredComp, unsigned int) -> BSContainer::ForEachResult {
                    componentUsed = apRequiredComp == apSourceComp;
                    return componentUsed ? BSContainer::Stop : BSContainer::Continue;
                }, apRequiredItems);
                if (!componentUsed)
                    spareChangeCounts.Add(BSTTuple<TESForm *, unsigned int>(apSourceComp, Object.Second * aCount));
                return BSContainer::Continue;
            }, static_cast<TESObjectMISC *>(Object.First)->QComponentData());
        }
        return BSContainer::Continue;
    });

    spareChangeCounts.ForEach([&arRefToReceiveComponents](BSTTuple<TESForm *, unsigned int> Item) -> BSContainer::ForEachResult {
        BSTSmartPointer<ExtraDataList> spextra;
        BGSComponent *pcomponent = GetFormAsTypeChecked<BGSComponent>(Item.First);
        TESBoundObject *pitem = pcomponent ? pcomponent->QScrapItem() : nullptr;
        if (!pitem && Item.First)
            pitem = static_cast<TESBoundObject *>(Item.First);
        if (pitem) {
            arRefToReceiveComponents.AddInventoryItem(pitem, spextra, Item.Second, nullptr, nullptr, nullptr);
        }
        return BSContainer::Continue;
    });
}

}  // namespace nsWorkbenchUtils

void ExamineMenu::ConsumeSelectedItems(bool abAutobuild, const BGSSoundDescriptorForm *apConsumeSound) {
    BSASSERT(3403, abAutobuild, "All crafting operations should be autobuilds. The menu is currently in an unexpected state.");
    BSScrapArray<BSTTuple<TESBoundObject *, unsigned int> > itemsToUse;
    GenerateBestRecipe(QCurrentModChoiceData()->pRequiredItems, OptimizedAutoBuildInv, itemsToUse);
    nsWorkbenchUtils::GiveSpareChangeToPlayer(QCurrentModChoiceData()->pRequiredItems, itemsToUse,
                                              spWorkbenchContainerRef ? *spWorkbenchContainerRef : *pPlayer, false);
    itemsToUse.ForEach([this](BSTTuple<TESBoundObject *, unsigned int> pObject) -> BSContainer::ForEachResult {
        RemoveItemFromWorkshopContainers(pObject.First, pObject.Second);
        return BSContainer::Continue;
    });
    BGSTypedFormValuePair::ForEachPair([this](TESForm *apForm, unsigned int) -> BSContainer::ForEachResult {
        QueueCraftingComponent(apForm);
        return BSContainer::Continue;
    }, QCurrentModChoiceData()->pRequiredItems);
    if (apConsumeSound)
        StartCraftingSoundLoop(apConsumeSound);
    UpdateOptimizedAutoBuildInv();
}

unsigned int ExamineMenu::CreateAutoBuildArray(Scaleform::GFx::Value &tmpArray) {
    unsigned int SatisfiedComponentsCount = 0;
    if (ModChoiceArray[uiModChoiceIndex].pRecipe) {
        BSScrapArray<BSTTuple<TESBoundObject *, unsigned int> > requiredItems;
        GenerateBestRecipe(ModChoiceArray[uiModChoiceIndex].pRequiredItems, OptimizedAutoBuildInv, requiredItems);
        bool bitemHasRequirements = false;
        auto lambda = [&, this](TESForm *apForm, unsigned int auiCount) -> BSContainer::ForEachResult {
            Scaleform::GFx::Value itemInfo;
            pUIMovie->CreateObject(&itemInfo);
            Scaleform::GFx::Value name, requiredCount, accountedFor;
            name.SetString(TESFullName::GetFullName(apForm));
            requiredCount.SetUInt(auiCount);
            if (BSstrlen(name.GetString()) > 0) {
                itemInfo.SetMember("text", name);
                itemInfo.SetMember("requiredCount", requiredCount);
                itemInfo.SetMember("taggedForSearch", FavoritesManager::QInstance().IsComponentFavorite(static_cast<BGSComponent *>(apForm)));
                unsigned int uiindex = BGSTypedFormValuePair::FindIndexForForm(apForm, ModChoiceArray[uiModChoiceIndex].pRequiredItems);
                unsigned int uiunaccountedFor = 0;
                BGSConstructibleObject::RequiredItemArrayHasItem(ModChoiceArray[uiModChoiceIndex].pRequiredItems, uiindex, &requiredItems,
                                                                 &uiunaccountedFor);
                unsigned int uitotal = 0;
                spSharedContainerRef->ForEachInventoryItem([&](const BGSInventoryItem &arItem) -> BSContainer::ForEachResult {
                    TESBoundObject *pobj = arItem.QObject();
                    if (pobj) {
                        if (pobj->GetFormType() == MISC_ID && apForm->GetFormType() == CMPO_ID) {
                            unsigned int uicount = BGSTypedFormValuePair::GetFormValue(static_cast<TESObjectMISC *>(pobj)->QComponentData(), apForm);
                            if (uicount) {
                                unsigned int itemCount = 0;
                                arItem.ForEachStack([&itemCount](const BGSInventoryItem::Stack &arStack) -> BSContainer::ForEachResult {
                                    itemCount += arStack.QCount();
                                    return BSContainer::Continue;
                                });
                                uitotal += itemCount * uicount;
                            }
                        } else if (pobj == apForm) {
                            arItem.ForEachStack([&uitotal](const BGSInventoryItem::Stack &arStack) -> BSContainer::ForEachResult {
                                uitotal += arStack.QCount();
                                return BSContainer::Continue;
                            });
                        }
                    }
                    return BSContainer::Continue;
                });
                accountedFor.SetUInt(uitotal);
                itemInfo.SetMember("accountedFor", accountedFor);
                if (requiredCount == accountedFor)
                    SatisfiedComponentsCount++;
                tmpArray.PushBack(itemInfo);
            }
            bitemHasRequirements = true;
            return BSContainer::Continue;
        };
        BGSTypedFormValuePair::ForEachPair(lambda, ModChoiceArray[uiModChoiceIndex].pRequiredItems);
    }
    return SatisfiedComponentsCount;
}

void ExamineMenu::CreatePropertyModList(BGSObjectInstanceExtra *pmodextra, const BGSMod::Property::BridgeI *pbridge,
                                        BSScrapArray<BSTTuple<BSString, ExamineMenu::PropertyModInfo> > &tmpArray, TESBoundObject *apObject,
                                        bool abModOnly) {
    if (abModOnly) {
        BGSMod::Attachment::Mod *pmod = nullptr;
        if (pmodextra) {
            pmodextra->ForEachAttachmentAndIndex([&](BGSMod::Attachment::Mod &arMod, unsigned char) -> BSContainer::ForEachResult {
                if (arMod.QAttachPoint().GetKeyword() == SlotObjects[uiSlotObjectIndex].Second && !arMod.QModCollection()) {
                    pmod = &arMod;
                    return BSContainer::Stop;
                }
                return BSContainer::Continue;
            }, false);
            if (pmod) {
                pmodextra->ForEachObjectModPropertyModAndRank([&](const BGSMod::Attachment::Mod *apMod, const BGSMod::Property::Mod &arppropMod, unsigned char) -> BSContainer::ForEachResult {
                    if ((!pmod || apMod == pmod) && apMod && !apMod->QModCollection() && arppropMod.GetIsValid()) {
                        BSTTuple<BSString, ExamineMenu::PropertyModInfo> modInfo;
                        modInfo.First = pbridge->GetPropertyDisplayName(arppropMod.QTarget());
                        float fscale = pbridge->GetPropertyDisplayScale(arppropMod.QTarget());
                        bool bvalid = true;
                        if (arppropMod.QType() == BGSMod::Property::T_FLOAT) {
                            modInfo.Second.fValue = fscale * arppropMod.QMinF();
                        } else if (arppropMod.QType() == BGSMod::Property::T_INT) {
                            modInfo.Second.fValue = arppropMod.QMinI() * fscale;
                        } else if (arppropMod.QType() == BGSMod::Property::T_STRING) {
                            char pstring[MAX_PATH] = "\0";
                            BSsprintf(pstring, sizeof(pstring), "%s", arppropMod.QDataAsBSFixedString().QString());
                            modInfo.Second.Value = pstring;
                        } else {
                            bvalid = false;
                        }
                        if (bvalid && modInfo.First.QLength() > 0)
                            tmpArray.Add(modInfo);
                    }
                    return BSContainer::Continue;
                }, apObject, true);
            }
        }
    } else if (pmodextra) {
        BSTSmartPointer<TBO_InstanceData> spdata;
        pmodextra->CreateBaseInstanceData(apObject, spdata);
        unsigned int uicount = pbridge->GetPropertyCount();
        for (unsigned int i = 0; i < uicount; i++) {
            BGSMod::Filter::Value kvalue(0);
            if (pbridge->GetPropertyValue(i, *spdata, kvalue)) {
                BSTTuple<BSString, ExamineMenu::PropertyModInfo> modInfo;
                modInfo.First = pbridge->GetPropertyDisplayName(i);
                float fscale = pbridge->GetPropertyDisplayScale(i);
                bool bvalid = true;
                switch (kvalue.eOP) {
                case BGSMod::Filter::OP_STRING:
                    modInfo.Second.Value = static_cast<const char *>(kvalue);
                    break;
                case BGSMod::Filter::OP_FLOAT:
                    modInfo.Second.fValue = static_cast<float>(kvalue) * fscale;
                    break;
                case BGSMod::Filter::OP_INT:
                    modInfo.Second.fValue = static_cast<int>(kvalue) * fscale;
                    break;
                default:
                    bvalid = false;
                    break;
                }
                if (bvalid && modInfo.First.QLength() > 0)
                    tmpArray.Add(modInfo);
            }
        }
    }
}

void ExamineMenu::CreateModdedInventoryItem() {
    const InventoryUserUIInterfaceEntry &rcurrEntry = InvInterface.GetEntry(GetSelectedIndex());
    const BGSInventoryItem *pitem = BGSInventoryInterface::QInstance().RequestInventoryItem(rcurrEntry.QInvHandle());
    if (pitem) {
        ExtraDataList *plist = new ExtraDataList;
        if (pitem->GetExtraDataAt(rcurrEntry.QStackID(0)))
            plist->CopyList(pitem->GetExtraDataAt(rcurrEntry.QStackID(0)));
        unsigned int count = 0;
        if (pitem->QObject() && pitem->QObject()->GetFormType() == AMMO_ID) {
            count = 0;
            rcurrEntry.ForEachEntryStack([&count](const BGSInventoryItem::Stack &arStack, unsigned int) -> BSContainer::ForEachResult {
                count += arStack.QCount();
                return count > 1 ? BSContainer::Stop : BSContainer::Continue;
            });
        } else {
            count = 1;
        }
        ModdedInventoryItem.SetData(pitem->QObject(), plist ? plist : const_cast<ExtraDataList *>(pitem->GetExtraDataAt(rcurrEntry.QStackID(0))), count);
    } else {
        ModdedInventoryItem.SetData(nullptr, &*spExtraDataList, 0);
    }
}

void ExamineMenu::GetCurrentInstanceData(BSTSmartPointer<TBO_InstanceData> &aspCurrentExtra) {
    BGSObjectInstanceExtra *pobjextra = GetObjectInstanceExtra();
    BGSInventoryItem *pitem = &ModdedInventoryItem;
    if (!pitem->QObject())
        CreateModdedInventoryItem();
    void *rdx = 0;
    if (pitem->QObject())
        rdx = pitem;
    if (pobjextra && rdx) {
        TESBoundObject *pBoundObject = static_cast<BGSInventoryItem *>(rdx)->QObject();
        pobjextra->CreateBaseInstanceData(pBoundObject, aspCurrentExtra);
    }
}

BGSInventoryItem *ExamineMenu::GetModdedInventoryItem() {
    if (!ModdedInventoryItem.QObject())
        CreateModdedInventoryItem();
    return ModdedInventoryItem.QObject() ? &ModdedInventoryItem : 0;
}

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

bool ExamineMenu::GetCurrent3DLoaded() const {
    bool bLoaded = false;
    if (_3DModelManager.GetModelAvailable() && _3DModelManager.GetLastInventoryModel()->spModel) {
        bLoaded = true;
        TESBoundObject *pobj = ModdedInventoryItem.QObject();
        if (pobj && pobj->GetFormTypeAsChar() == ARMO_ID) {
            bool bAvailable = false;
            if (hattachPointSource3D.GetPtr()) {
                unsigned int uicurrstate = hattachPointSource3D->QCtrl() & 0x70000000;
                bAvailable = uicurrstate == 0x30000000 || uicurrstate == 0x40000000;
            }
            bLoaded = bAvailable && hattachPointSource3D->QData();
        }
    }
    return bLoaded;
}

EQUIP_TYPE ExamineMenu::GetInventoryEntryEquipState(const InventoryUserUIInterfaceEntry &arEntry) const {
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > spHandle = pPlayer->GetHandle();
    EQUIP_TYPE eEquipState = arEntry.GetEquipState(spHandle, false);
    return eEquipState;
}

const char *ExamineMenu::GetMenuName() const {
    return InterfaceStrings::QExamineMenu().QString();
}

void ExamineMenu::OnSwitchBaseItem() {}

void ExamineMenu::UpdateItemList(int aiIndexToSelect) {
    BSPointerHandle<TESObjectREFR> hplayerRef = pPlayer->GetHandle();
    Scaleform::GFx::Value itemListArray, newItemObj;
    int icount = 0;
    int iselectedIndex = aiIndexToSelect;
    ItemList.GetMember("entryList", &itemListArray);
    itemListArray.ClearElements();
    InventoryUserUIUtils::ItemSorter sorter(false);
    InvInterface.UpdateInventory_Full(
        [this](const BGSInventoryItem &arItem, unsigned int auiStackID) -> bool { return GetIsValidInventoryItem(arItem, auiStackID); }, sorter);

    BSScrapArray<NiPointer<TESObjectREFR> > containerToEvalA(1);
    containerToEvalA.Add(spSharedContainerRef);
    InvInterface.ForEachEntry([&](const InventoryUserUIInterfaceEntry &arEntry) -> BSContainer::ForEachResult {
        const BGSInventoryItem *apItem = BGSInventoryInterface::QInstance().RequestInventoryItem(arEntry.QInvHandle());
        if (apItem) {
            if (arEntry.QInvHandle() == hModItem && Find(arEntry.QStackIndexArray(), ModStack) != 0xFFFFFFFF) {
                iselectedIndex = icount;
                ItemList.SetMember("selectedIndex", static_cast<Scaleform::SInt32>(iselectedIndex));
                Scaleform::GFx::Value name(apItem->GetDisplayFullName(arEntry.QStackID(0)));
                MenuObj.SetMember("itemName", name);
            }
            pUIMovie->CreateObject(&newItemObj);
            PopulateInventoryItemObj(hplayerRef, arEntry, newItemObj);
            newItemObj.SetMember("enabled", true);

            BGSAttachParentArray *parray = apItem->QObject()->GetFormComponentT<BGSAttachParentArray>();
            bool hideItem = !parray || parray->QSize() == 0;
            if (parray && !hideItem) {
                bool shouldShowASlot = false;
                auto lambda = [&](BGSKeyword *aKeyword) -> BSContainer::ForEachResult {
                    shouldShowASlot = UIUtils::ShouldShowModSlot(aKeyword, apItem, apItem->GetStackAt(arEntry.QStackID(0)), containerToEvalA);
                    return shouldShowASlot ? BSContainer::Stop : BSContainer::Continue;
                };
                parray->ForEachKeyword(lambda);
                hideItem = !shouldShowASlot;
            }
            if (!InspectMode && hideItem)
                newItemObj.SetMember("filterFlag", static_cast<Scaleform::SInt32>(0));
            if (InspectMode) {
                Scaleform::GFx::Value filterFlagVal(static_cast<Scaleform::SInt32>(0));
                newItemObj.GetMember("filterFlag", &filterFlagVal);
                filterFlagVal = static_cast<Scaleform::SInt32>(filterFlagVal.GetInt() & ~1);
                newItemObj.SetMember("filterFlag", filterFlagVal);
            }
            itemListArray.PushBack(newItemObj);
        }
        icount++;
        return BSContainer::Continue;
    });
    ItemList.Invoke("RefreshList", nullptr);
}

void ExamineMenu::PopulateInventoryItemObj(BSPointerHandle<TESObjectREFR> ahOwner, const InventoryUserUIInterfaceEntry &arEntry,
                                           Scaleform::GFx::Value &arItemObj) {
    InventoryUserUIUtils::PopulateMenuObj(ahOwner, arEntry, arItemObj);
}

void ExamineMenu::SetFilter() {
    Scaleform::GFx::Value filterer;
    ItemList.GetMember("filterer", &filterer);
    int ifilterFlag = GetInventoryFilterFlag();
    InvInterface.ForEachEntry([&](const InventoryUserUIInterfaceEntry &arEntry) -> BSContainer::ForEachResult {
        const BGSInventoryItem *apItem = BGSInventoryInterface::QInstance().RequestInventoryItem(arEntry.QInvHandle());
        if (apItem && arEntry.QInvHandle() == hModItem && Find(arEntry.QStackIndexArray(), ModStack) != 0xFFFFFFFF) {
            if (!QWorkbenchRef())
                ifilterFlag = arEntry.GetFilterFlag();
        }
        return ifilterFlag ? BSContainer::Stop : BSContainer::Continue;
    });
    if (ifilterFlag)
        filterer.SetMember("itemFilter", static_cast<Scaleform::SInt32>(ifilterFlag));
}

void ExamineMenu::ToggleItemEquipped() {}

void ExamineMenu::ScrapCurrentItem(unsigned int aItemIndex) {
    ScrappingArrayA.ForEach([](BSTTuple<TESBoundObject *, unsigned int> aItem) -> BSContainer::ForEachResult {
        BSTSmartPointer<ExtraDataList> spextra;
        pPlayer->AddInventoryItem(aItem.First, spextra, aItem.Second, nullptr, nullptr, nullptr);
        return BSContainer::Continue;
    });
    const InventoryUserUIInterfaceEntry &rcurrEntry = InvInterface.GetEntry(aItemIndex);
    const BGSInventoryItem *pitem = BGSInventoryInterface::QInstance().RequestInventoryItem(rcurrEntry.QInvHandle());
    unsigned int uistackToUse = rcurrEntry.QStackID(0);
    rcurrEntry.ForEachEntryStack([&uistackToUse](const BGSInventoryItem::Stack &arStack, unsigned int auiStackID) -> BSContainer::ForEachResult {
        if (!arStack.IsEquipped()) {
            uistackToUse = auiStackID;
            return BSContainer::Stop;
        }
        return BSContainer::Continue;
    });
    TESObjectREFR::RemoveItemData remdata(pitem->QObject(), 1, IRR_NONE, uistackToUse, nullptr, nullptr, nullptr);
    pPlayer->RemoveItem(remdata);
    UpdateOptimizedAutoBuildInv();
    UpdateItemList(0);
    Workshop::SendItemScrappedEvent();

    const InventoryUserUIInterfaceEntry &rnextEntry = InvInterface.GetEntry(GetSelectedIndex());
    const BGSInventoryItem *pnextItem = BGSInventoryInterface::QInstance().RequestInventoryItem(rnextEntry.QInvHandle());
    if (!pnextItem)
        bQueueHide = true;
    CreateModdedInventoryItem();
    ShowCurrent3D();
    OnSwitchBaseItem();
    UpdateItemCard(true);
    UIUtils::PlayMenuSound("UIWorkshopModeItemScrapGeneric");
}

void ExamineMenu::VerifyComponents(const Scaleform::GFx::FunctionHandler::Params &arParams) {
    Scaleform::GFx::Value entryList(arParams.pArgs[0]);
    Scaleform::GFx::Value categoryList(arParams.pArgs[1]);
    Scaleform::GFx::Value requirementsEntryList1;
    RequirementsList.GetMember("entryList", &requirementsEntryList1);
    ComponentCountVerifyFunc componentCountVerify1(categoryList, requirementsEntryList1);
    entryList.VisitElements(&componentCountVerify1);
    RequirementsList.Invoke("RefreshList", nullptr);
}

void ExamineMenu::BuildWeaponScrappingArray() {
    BSScrapArray<BSTTuple<TESForm *, unsigned int> > localscrapA(32);
    auto addtolocalscrapfunc = [&localscrapA](TESForm *apForm, unsigned int aCount) {
        if (apForm && aCount) {
            bool badd = true;
            for (BSTTuple<TESForm *, unsigned int> &item : localscrapA) {
                if (item.First == apForm) {
                    item.Second += aCount;
                    badd = false;
                }
            }
            if (badd)
                localscrapA.Add(apForm, aCount);
        }
    };

    BGSObjectInstanceExtra *pmodextra = GetObjectInstanceExtra();
    if (pmodextra) {
        pmodextra->ForEachAttachmentIndexAndRank([&addtolocalscrapfunc](BGSMod::Attachment::Mod &arMod, unsigned char, unsigned char) -> BSContainer::ForEachResult {
            BGSConstructibleObject *precipe = BGSConstructibleObject::FindRecipe(&arMod);
            if (precipe) {
                precipe->ForEachRequiredItem([&addtolocalscrapfunc](TESForm *apForm, unsigned int aCount) -> BSContainer::ForEachResult {
                    addtolocalscrapfunc(apForm, aCount);
                    return BSContainer::Continue;
                });
            }
            return BSContainer::Continue;
        }, false);
    }

    const InventoryUserUIInterfaceEntry &rcurrEntry = InvInterface.GetEntry(GetSelectedIndex());
    const BGSInventoryItem *pitem = BGSInventoryInterface::QInstance().RequestInventoryItem(rcurrEntry.QInvHandle());
    if (pitem) {
        unsigned int uirecipeID = 0;
        bool bresult = false;
        ScrappableItemsMap.ForEach([&](unsigned int aCreatedItemID, unsigned int aRecipeID) -> BSContainer::ForEachResult {
            BGSListForm *plist = static_cast<BGSListForm *>(TESForm::GetFormByNumericID(aCreatedItemID));
            plist->ForEachInList([&](TESForm *apForm) -> BSContainer::ForEachResult {
                if (apForm->GetFormID() == pitem->QObject()->GetFormID()) {
                    bresult = true;
                    uirecipeID = aRecipeID;
                }
                return bresult ? BSContainer::Stop : BSContainer::Continue;
            });
            return bresult ? BSContainer::Stop : BSContainer::Continue;
        });
        if (bresult) {
            TESForm *pform = TESForm::GetFormByNumericID(uirecipeID);
            if (pform && pform->GetFormType() == COBJ_ID) {
                static_cast<BGSConstructibleObject *>(pform)->ForEachRequiredItem([&](TESForm *apForm, unsigned int auiCount) -> BSContainer::ForEachResult {
                    addtolocalscrapfunc(apForm, auiCount);
                    return BSContainer::Continue;
                });
            }
        }
    }

    ScrappingArrayA.Clear(true);
    for (BSTTuple<TESForm *, unsigned int> &item : localscrapA) {
        unsigned int uiadjusted = GamePlayFormulas::GetAdjustedScrapCount(*item.First, item.Second, true, false);
        TESBoundObject *pobj = item.First->IsBoundObject() ? static_cast<TESBoundObject *>(item.First) : nullptr;
        if (item.First->GetFormType() == CMPO_ID) {
            BGSComponent *pcomponent = static_cast<BGSComponent *>(item.First);
            if (pcomponent->QScrapItem())
                pobj = pcomponent->QScrapItem();
        }
        if (pobj && uiadjusted) {
            bool bfound = false;
            for (BSTTuple<TESBoundObject *, unsigned int> &scrap : ScrappingArrayA) {
                if (scrap.First == pobj) {
                    scrap.Second += uiadjusted;
                    bfound = true;
                    break;
                }
            }
            if (!bfound)
                ScrappingArrayA.Add(pobj, uiadjusted);
        }
    }
}

void ExamineMenu::OnHideMenu() {
    WorkbenchMenuBase::OnHideMenu();
    if (InspectMode && ShowFeaturedItemMessage)
        MenuObj.Invoke("UnloadVaultboySWF", 0);
}

unsigned int ExamineMenu::ShouldShowTagForSearchButton() {
    unsigned int showTagButton = TFSR_NONE;
    if (uiModChoiceIndex < ModChoiceArray.QSize() && ModChoiceArray[uiModChoiceIndex].pRecipe) {
        unsigned int uicount = 0;
        Scaleform::GFx::Value itemArray;
        pUIMovie->CreateArray(&itemArray);
        auto lambda = [&](TESForm *apForm, unsigned int auiCount) -> BSContainer::ForEachResult {
            if (apForm->IsBoundObject() && BSstrlen(TESFullName::GetFullName(apForm)) > 0) {
                MiscItemFinder invfunc(*this, static_cast<TESBoundObject *>(apForm), &itemArray, *pUIMovie, ++uicount,
                                       ModChoiceArray[uiModChoiceIndex].pRequiredItems, OptimizedAutoBuildInv);
                spSharedContainerRef->ForEachInventoryItem(invfunc);
                if (FavoritesManager::QInstance().IsComponentFavorite(static_cast<TESBoundObject *>(apForm)))
                    showTagButton |= TFSR_TAGGED_COMPONENTS;
                else if (!FavoritesManager::QInstance().IsComponentFavorite(static_cast<TESBoundObject *>(apForm)) && invfunc.QAccountedFor() < auiCount)
                    showTagButton |= TFSR_UNTAGGED_COMPONENTS;
            }
            return BSContainer::Continue;
        };
        BGSTypedFormValuePair::ForEachPair(lambda, ModChoiceArray[uiModChoiceIndex].pRequiredItems);
    }
    return showTagButton;
}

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

void ExamineMenu::SortModChoiceArray() {
    if (ModChoiceArray.QSize() > 1) {
        QuickSort(ModChoiceArray, [](const WorkbenchMenuBase::ModChoiceData &pitem1, const WorkbenchMenuBase::ModChoiceData &pitem2) -> int {
            int iretVal = 0;
            if (!pitem1.pRecipe) {
                iretVal = -1;
            } else if (!pitem2.pRecipe) {
                iretVal = 1;
            } else {
                const BGSMod::Attachment::Mod *pmod1 = pitem1.pMod;
                const BGSMod::Attachment::Mod *pmod2 = pitem2.pMod;
                if (pmod1 && pmod2) {
                    bool bempty1 = pitem1.pRecipe->QRequiredItems() == nullptr;
                    bool bempty2 = pitem2.pRecipe->QRequiredItems() == nullptr;
                    if (bempty1 != bempty2) {
                        iretVal = bempty1 ? -1 : 1;
                    } else {
                        TESObjectMISC *pmisc1 = pmod1->GetLooseMod();
                        TESObjectMISC *pmisc2 = pmod2->GetLooseMod();
                        ExtraDataList extra;
                        int ival1 = BGSInventoryItemUtils::GetInventoryValue(pmisc1, extra);
                        int ival2 = BGSInventoryItemUtils::GetInventoryValue(pmisc2, extra);
                        if (pmisc1 && pmisc2 && ival1 != ival2) {
                            iretVal = ival1 > ival2;
                        } else {
                            iretVal = BSstrcmp(pmod1->GetFullName(), pmod2->GetFullName());
                            if (iretVal == 0 && pitem1.cRank != pitem2.cRank)
                                iretVal = pitem1.cRank > pitem2.cRank ? 1 : -1;
                        }
                    }
                }
            }
            return iretVal;
        });
    }
}

const char *ExamineMenu::GetRankSuffix(unsigned int uirank) {
    return BGSMod::Attachment::Mod::GetRankSuffix(uirank);
}
