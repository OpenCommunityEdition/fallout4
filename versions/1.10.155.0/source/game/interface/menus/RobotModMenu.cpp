#include "bscore/bsassert.h"
#include "bscore/bscoreutils.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstobjectarena.h"
#include "bsmain/bspointerhandle.h"
#include "bsmenu/imenu.h"
#include "bsmenu/swftocodefunctionhandler.h"
#include "game/ai/actor.h"
#include "game/ai/playercharacter.h"
#include "game/interface/buildabot.h"
#include "game/interface/menus/examineconfirmmenu.h"
#include "game/interface/menus/examinemenu.h"
#include "game/interface/menus/favoritesmenu.h"
#include "game/interface/menus/gamemenubase.h"
#include "game/interface/menus/robotmodmenu.h"
#include "game/interface/menus/robotmodmenu.local.h"
#include "game/interface/menus/workbenchmenubase.h"
#include "game/interface/pipboyinventorydata.h"
#include "game/misc/taskqueueinterface.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "scaleform/gfx/gfx_player.h"
#include "scaleform/kernel/sf_refcount.h"
#include "shared/ai/actorvalue.h"
#include "shared/extradata/bgsobjectinstanceextra.h"
#include "shared/extradata/extradatalist.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/formulas/combatformulas.h"
#include "shared/magic/effectitem.h"
#include "shared/magic/effectsetting.h"
#include "shared/magic/enchantmentitem.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/tesforms/character/bgsentrypoint.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/character/tesnpc.h"
#include "shared/tesforms/gameplay/bgsdamagetype.h"
#include "shared/tesforms/gameplay/bgsdefaultobject.h"
#include "shared/tesforms/gameplay/bgslistform.h"
#include "shared/tesforms/objects/bgsconstructibleobject.h"
#include "shared/tesforms/objects/bgsexplosion.h"
#include "shared/tesforms/objects/bgsmod_object.h"
#include "shared/tesforms/objects/bgsprojectile.h"
#include "shared/tesforms/objects/tesammo.h"
#include "shared/tesforms/objects/tesobjectweap.h"
#include "shared/tesforms/world/tesobjectrefr.h"

namespace BuildABot { void HandleActorCastPermanentMagicEvent(BSPointerHandle<TESObjectREFR> ahEventSource); }
namespace BuildABot { bool QModPreviewQueued(); }
namespace BuildABot { extern bool bModSlotListDirty; }
namespace BuildABot { void RevertMod(); }
namespace BuildABot { extern InputHandler inputHandler; }
namespace UIUtils { void SetText(Scaleform::GFx::Value &, const char *, bool, bool); }
extern BGSDefaultObject NoDetachKeyword;
extern BGSDefaultObject RobotWorkBench_SlotSubLists;
extern BGSDefaultObject RobotWorkBench_TopSlotList;
extern SettingT<GameSettingCollection> sItemCardCarryWt;
namespace BuildABot {
extern ModTreeNode *pModRootNode;
}
namespace BuildABot {
extern ModTreeNode *pCurrentModNode;
}
namespace BuildABot {
extern BSTSmartPointer<TBO_InstanceData> spOriginalInstanceData;
}
namespace BuildABot {
extern float OriginalCarryWeight;
}
namespace BuildABot {
extern float OriginalHealth;
}
namespace BuildABot {
extern bool ItemCardUpdateQueued;
}
namespace BuildABot {
extern BSTSet<const BGSMod::Attachment::Mod *> SelectionDirectionalExcludedMods;
}
namespace BuildABot {
bool CanModBePlacedAtIdx(const BGSMod::Attachment::Mod &arMod, unsigned char aIndex);
}
namespace BuildABot {
BSPointerHandle<TESObjectREFR> QBuildRobot();
}
namespace BuildABot {
void QueuePreviewMod(const BGSMod::Attachment::Mod *apMod, const BGSMod::Attachment::Mod *apPreviousMod);
}
namespace InventoryUserUIUtils {
unsigned int GetDamageTypePosition(const ActorValueInfo &arInfo);
}
namespace InventoryUserUIUtils {
unsigned int GetDamageTypePosition(const BGSDamageType *apDamageType);
}
namespace InventoryUserUIUtils {
unsigned int GetNumDamagePositions();
}
namespace IUUIIUtils {
void AddItemCardInfoEntry(Scaleform::GFx::Value &arArray, Scaleform::GFx::Value &arNewEntry, const BSFixedStringCS &astrLabel, Scaleform::GFx::Value &arValue,
                          float afDifference, float afTotal, float afCompareTotal);
}
namespace nsUIUtils {
extern const TESBoundObject *pModdedObject;
}
namespace nsUIUtils {
extern const TBO_InstanceData *pModdedInstanceData;
}
namespace UIUtils { void CreateManagedString(Scaleform::GFx::Movie &arMovie, Scaleform::GFx::Value *apValue, const char *apString); }
static TupleUtils::FirstObjectComparisonFunctor<unsigned int, float> DamageTypeFindFunc;
namespace { bool GetPrefixForKeywordAndIndex(const BGSKeyword *apKeyword, const unsigned char acIndex, BSFixedString &arPrefix, const bool aEmptyMod); }

bool RobotModMenu::ShouldShowModSlot(const BGSKeyword *apKeyword) {
    return ShouldShowModSlot(apKeyword, 0);
}

bool RobotModMenu::ShouldShowModSlot(const BGSKeyword *apKeyword, unsigned char aIndex) {
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > sprobot(BuildABot::QBuildRobot());
    bool bretVal = false;
    BSScrapArray<NiPointer<TESObjectREFR> > containerToEvalA(1);
    containerToEvalA.Add(spSharedContainerRef);

    BuildABot::ModTreeNode *pnode = nullptr;
    auto findNode = [&](BuildABot::ModTreeNode *apModTreeNode) -> BSContainer::ForEachResult {
        if (apModTreeNode->QKeyword() == apKeyword && apModTreeNode->QIndex() == aIndex)
            pnode = apModTreeNode;
        return pnode ? BSContainer::Stop : BSContainer::Continue;
    };
    BuildABot::ForEachModSlot(BuildABot::pModRootNode, findNode);
    const BGSMod::Attachment::Mod *pcurrentSelectedMod = pnode ? pnode->QSelectedMod() : nullptr;

    containerToEvalA.ForEach([&](const NiPointer<TESObjectREFR> &arspContainerRef) -> BSContainer::ForEachResult {
        if (arspContainerRef) {
            arspContainerRef->ForEachInventoryItem([&](const BGSInventoryItem &arItem) -> BSContainer::ForEachResult {
                TESBoundObject *pobj = arItem.QObject();
                if (pobj && pobj->IsLooseMod()) {
                    TESDataHandler::QInstance().ForEachFormOfType(OMOD_ID, [&](const TESForm *apForm) -> BSContainer::ForEachResult {
                        const BGSMod::Attachment::Mod *pmod = static_cast<const BGSMod::Attachment::Mod *>(apForm);
                        bool canBeUsedOnForm = pmod->CanBeUsedOnForm(GetCurrentObj(), sprobot->QExtra());
                        bretVal = pmod->GetLooseMod() == pobj && pmod->QAttachPoint().GetKeyword() == apKeyword
                            && !BuildABot::SelectionDirectionalExcludedMods.GetIsElement(pmod)
                            && (!pnode || BuildABot::CanModBePlacedAtIdx(*pmod, pnode->QIndex()));
                        return canBeUsedOnForm && bretVal ? BSContainer::Stop : BSContainer::Continue;
                    });
                } else {
                    return BSContainer::Stop;
                }
                return bretVal ? BSContainer::Stop : BSContainer::Continue;
            });
        }
        return bretVal ? BSContainer::Stop : BSContainer::Continue;
    });

    if (!bretVal) {
        if (pnode) {
            auto addModChoices = [&](const BGSMod::Attachment::Mod *apMod) {
                if (apMod) {
                    BGSConstructibleObject *pobj = BGSConstructibleObject::FindRecipe(apMod);
                    SetDataForConditionCheck();
                    ConditionCheckParams params(pPlayer, pPlayer, nullptr);
                    bool usable = pobj->QConditions().IsTrueForAllButFunction(params, 0x11C0)
                        && !BuildABot::SelectionDirectionalExcludedMods.GetIsElement(apMod);
                    ConditionCheckParams robotParams(sprobot, sprobot, nullptr);
                    usable = usable && pobj->QConditions().IsTrueForAllButFunction(robotParams, 0x11C0);
                    nsUIUtils::pModdedObject = nullptr;
                    nsUIUtils::pModdedInstanceData = nullptr;
                    if ((usable || (pcurrentSelectedMod && pcurrentSelectedMod == apMod)) && BGSConstructibleObject::FindRecipe(apMod)
                        && apMod->CanBeUsedOnForm(GetCurrentObj(), sprobot->QExtra()))
                        bretVal = true;
                }
            };
            BuildABot::ForEachAvailableMod(pnode, addModChoices);
        }
    }
    return bretVal;
}

void RobotModMenu::HighlightWeaponPart() {}

void RobotModMenu::UpdateModChoiceList() {
    bool bModPreviewQueued = BuildABot::QModPreviewQueued();
    if (!bModPreviewQueued) {
        if (BuildABot::bModSlotListDirty != bModPreviewQueued) {
            UpdateModSlotList();
            BuildABot::bModSlotListDirty = false;
        }
        SetCurrentModTreeNode();
        ExamineMenu::UpdateModChoiceList();
    }
}

void RobotModMenu::BuildPossibleModList(TESBoundObject *apObj) {
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > sprobot(BuildABot::QBuildRobot());
    ModChoiceArray.Clear(true);
    if (BuildABot::pCurrentModNode)
        BuildABot::pCurrentModNode->RemoveModsWithoutRecipes();
    const BGSMod::Attachment::Mod *pcurrentSelectedMod = BuildABot::pCurrentModNode ? BuildABot::pCurrentModNode->QSelectedMod() : nullptr;

    if (BuildABot::pCurrentModNode) {
        auto addModChoices = [&](const BGSMod::Attachment::Mod *apMod) {
            if (apMod) {
                BGSConstructibleObject *pobject = BGSConstructibleObject::FindRecipe(apMod);
                SetDataForConditionCheck();
                ConditionCheckParams params(pPlayer, pPlayer, nullptr);
                bool usable = pobject->QConditions().IsTrueForAllButFunction(params, 0x11C0)
                    && !BuildABot::SelectionDirectionalExcludedMods.GetIsElement(apMod);
                ConditionCheckParams robotParams(sprobot, sprobot, nullptr);
                usable = usable && pobject->QConditions().IsTrueForAllButFunction(robotParams, 0x11C0);
                nsUIUtils::pModdedObject = nullptr;
                nsUIUtils::pModdedInstanceData = nullptr;
                if ((usable || (pcurrentSelectedMod && pcurrentSelectedMod == apMod)) && BGSConstructibleObject::FindRecipe(apMod)
                    && apMod->CanBeUsedOnForm(apObj, sprobot->QExtra())) {
                    if (pobject && pobject->QRequiredItems()) {
                        unsigned char crank = BGSMod::Attachment::Mod::CalculateRankForPlayerMadeMod(*apObj, *apMod);
                        do {
                            ModChoiceArray.Add(pobject, const_cast<BGSMod::Attachment::Mod *>(apMod), static_cast<unsigned char>(1), BuildABot::pCurrentModNode->QIndex());
                        } while (--crank);
                    } else {
                        ModChoiceArray.Add(pobject, const_cast<BGSMod::Attachment::Mod *>(apMod), static_cast<unsigned char>(1), BuildABot::pCurrentModNode->QIndex());
                    }
                }
            }
        };
        BuildABot::ForEachAvailableMod(BuildABot::pCurrentModNode, addModChoices);
    } else {
        auto forEachRecipe = [&](TESForm *apForm) -> BSContainer::ForEachResult {
            BGSConstructibleObject *pobject = !apForm->GetDeleted() ? static_cast<BGSConstructibleObject *>(apForm) : nullptr;
            TESForm *pcreated = pobject ? pobject->QCreatedItem() : nullptr;
            if (pcreated && pcreated->GetFormType() == OMOD_ID) {
                BGSMod::Attachment::Mod *pmod = static_cast<BGSMod::Attachment::Mod *>(pobject->QCreatedItem());
                if (pmod && uiSlotObjectIndex < SlotObjects.QSize() && pmod->QAttachPoint().GetKeyword() == SlotObjects[uiSlotObjectIndex].Second) {
                    bool usable = true;
                    if (!pobject->QConditions().IsEmpty()) {
                        SetDataForConditionCheck();
                        ConditionCheckParams params(pPlayer, pPlayer, nullptr);
                        usable = pobject->QConditions().IsTrueForAllButFunction(params, 0x11C0);
                        ConditionCheckParams robotParams(sprobot, sprobot, nullptr);
                        usable = usable && pobject->QConditions().IsTrueForAllButFunction(robotParams, 0x11C0);
                        nsUIUtils::pModdedObject = nullptr;
                        nsUIUtils::pModdedInstanceData = nullptr;
                    }
                    if ((pcurrentSelectedMod && pcurrentSelectedMod == pmod)
                        || (usable && !BuildABot::SelectionDirectionalExcludedMods.GetIsElement(pmod)
                            && (!BuildABot::pCurrentModNode || BuildABot::CanModBePlacedAtIdx(*pmod, BuildABot::pCurrentModNode->QIndex()))
                            && pmod->CanBeUsedOnForm(apObj, sprobot->QExtra()))) {
                        if (pobject->QRequiredItems()) {
                            unsigned char crank = BGSMod::Attachment::Mod::CalculateRankForPlayerMadeMod(*apObj, *pmod);
                            do {
                                ModChoiceArray.Add(pobject, pmod, static_cast<unsigned char>(1));
                            } while (--crank);
                        } else {
                            ModChoiceArray.Add(pobject, pmod, static_cast<unsigned char>(1));
                        }
                    }
                }
            }
            return BSContainer::Continue;
        };
        TESDataHandler::QInstance().ForEachFormOfType(COBJ_ID, forEachRecipe);
    }
    SortModChoiceArray();
}

BGSObjectInstanceExtra *RobotModMenu::GetInitialObjectInstanceExtra() {
    return 0;
}

void RobotModMenu::PreDisplay() {}

void RobotModMenu::RevertToInventoryItem() {
    BuildABot::RevertMod();
    SetCurrentModTreeNode();
}

namespace {

const char *ParseNodeName(const char *apString) {
    const char *presult = apString;
    const char *pcurr = apString;
    while (int c = *pcurr++) {
        if (c == '_')
            presult = pcurr;
    }
    return presult;
}

}  // namespace

void RobotModMenu::FindWeaponMods(TESBoundObject *, Scaleform::GFx::Value &arModList) {
    SlotIndexMap.Clear(true);
    BuildABot::ModTreeNode *pmodNode = nullptr;
    auto addSlot = [&](BGSKeyword *aKeyword) -> BSContainer::ForEachResult {
        const char *pname = ParseNodeName(aKeyword->GetFormEditorID());
        NiPointer<NiAVObject> spmodel(GetCurrent3D());
        if (spmodel && !BSstrempty(pname)) {
            char nodeName[MAX_PATH] = "\0";
            BSstrcpy(nodeName, sizeof(nodeName), "P-");
            BSstrcat(nodeName, sizeof(nodeName), pname);
            unsigned char index = 0;
            if (pmodNode && pmodNode->QIndex() > 0) {
                index = pmodNode->QIndex();
                char indexSuffix[MAX_PATH];
                BSsprintf(indexSuffix, sizeof(indexSuffix), "|%u", pmodNode->QIndex());
                BSstrcat(nodeName, sizeof(nodeName), indexSuffix);
            }
            if (ShouldShowModSlot(aKeyword, index)) {
                NiAVObject *pobj = spmodel->GetObjectByName(BSFixedString(nodeName));
                if (Find(SlotObjects, BSTTuple<NiAVObject *, const BGSKeyword *>(pobj, aKeyword)) == 0xFFFFFFFF) {
                    if (pobj) {
                        SlotObjects.Add(BSTTuple<NiAVObject *, const BGSKeyword *>(pobj, aKeyword));
                        SlotIndexMap.SetAt(pobj, pmodNode);
                        if (!BuildABot::pCurrentModNode)
                            BuildABot::pCurrentModNode = pmodNode;
                    } else {
                        NiNode *pnode = NiNew NiNode;
                        TaskQueueInterface::GetInstance()->QueueNodeAttach(pnode, spmodel->IsNode(), true, false);
                        pnode->SetName(BSFixedString(nodeName));
                        SlotObjects.Add(BSTTuple<NiAVObject *, const BGSKeyword *>(pnode, aKeyword));
                        SlotIndexMap.SetAt(pnode, pmodNode);
                        if (!BuildABot::pCurrentModNode)
                            BuildABot::pCurrentModNode = pmodNode;
                    }
                }
            }
        }
        return BSContainer::Continue;
    };

    BGSListForm *pslotSubList = static_cast<BGSListForm *>(RobotWorkBench_SlotSubLists.QForm());
    Scaleform::GFx::Value selectedIndex;
    ItemList.GetMember("selectedIndex", &selectedIndex);
    unsigned int index = selectedIndex.IsInt() && selectedIndex.GetInt() >= 0 ? selectedIndex.GetInt() : 0;
    if (pslotSubList && index < pslotSubList->QSizeOfArray() && pslotSubList->GetItemAtIndex(index)) {
        static_cast<BGSListForm *>(pslotSubList->GetItemAtIndex(index))->ForEachInList([&](TESForm *apForm) -> BSContainer::ForEachResult {
            BGSKeyword *pkeyword = static_cast<BGSKeyword *>(apForm);
            pmodNode = nullptr;
            BSTObjectArena<BuildABot::ModTreeNode *, BSTObjectArenaScrapAlloc, 32> modNodeA;
            auto forEachModSlot = [&](BuildABot::ModTreeNode *apModTreeNode) -> BSContainer::ForEachResult {
                apModTreeNode->QAvailableModA().ForEach([&](const BGSMod::Attachment::Mod *apMod) -> BSContainer::ForEachResult {
                    if (apMod && apMod->QAttachPoint().GetKeyword() == pkeyword && Find(modNodeA, apModTreeNode) == 0xFFFFFFFF)
                        modNodeA.Add(apModTreeNode);
                    return BSContainer::Continue;
                });
                return BSContainer::Continue;
            };
            BuildABot::ForEachModSlot(BuildABot::pModRootNode, forEachModSlot);
            modNodeA.ForEach([&](BuildABot::ModTreeNode *apModNode) -> BSContainer::ForEachResult {
                pmodNode = apModNode;
                addSlot(pkeyword);
                return BSContainer::Continue;
            });
            return BSContainer::Continue;
        });
    }
    FillModSlotList(arModList);
    SetCurrentModTreeNode();
}

void RobotModMenu::FillModSlotList(Scaleform::GFx::Value &arModList) {
    Scaleform::GFx::Value entryList;
    if (!arModList.IsUndefined() && arModList.GetMember("entryList", &entryList)) {
        entryList.ClearElements();
        SlotObjects.ForEach([&](BSTTuple<NiAVObject *, const BGSKeyword *> atuple) -> BSContainer::ForEachResult {
            Scaleform::GFx::Value obj;
            pUIMovie->CreateObject(&obj);
            bool bnameFound = false;
            Scaleform::GFx::Value slotName(atuple.Second->GetDisplayName());
            obj.SetMember("slotName", slotName);
            obj.SetMember("enabled", true);
            BuildABot::ModTreeNode *pmodNode = nullptr;
            SlotIndexMap.GetAt(atuple.First, pmodNode);
            const unsigned char nodeIdx = pmodNode ? pmodNode->QIndex() : 0;
            BGSObjectInstanceExtra *pmodextra = GetObjectInstanceExtra();
            if (pmodextra) {
                pmodextra->ForEachAttachmentIndexAndRank([&](BGSMod::Attachment::Mod &arMod, unsigned char aIdx, unsigned char acRank) -> BSContainer::ForEachResult {
                    if (arMod.QAttachPoint().GetKeyword() == atuple.Second && !arMod.QModCollection() && !BSstrempty(arMod.GetFullName()) && nodeIdx == aIdx) {
                        bool bnotEmpty = true;
                        TESDataHandler::QInstance().ForEachFormOfType(COBJ_ID, [&](TESForm *apForm) -> BSContainer::ForEachResult {
                            BGSConstructibleObject *pobject = GetFormAsTypeChecked<BGSConstructibleObject>(apForm);
                            if (pobject && !pobject->GetDeleted()) {
                                if (pobject->QCreatedItem() == &arMod)
                                    bnotEmpty = pobject->QRequiredItems() != nullptr;
                            }
                            return BSContainer::Continue;
                        });
                        BSFixedString keyIdxPrefix;
                        GetPrefixForKeywordAndIndex(arMod.QAttachPoint().GetKeyword(), aIdx, keyIdxPrefix, false);
                        char ptemp[MAX_PATH];
                        memset(ptemp, 0, sizeof(ptemp));
                        if (bnotEmpty && acRank > 1)
                            BSsprintf(ptemp, sizeof(ptemp), "%s%s%s %s", static_cast<const char *>(keyIdxPrefix), keyIdxPrefix.QEmpty() ? "" : " ", arMod.GetFullName(),
                                      BGSMod::Attachment::Mod::GetRankSuffix(acRank));
                        else
                            BSsprintf(ptemp, sizeof(ptemp), "%s%s%s", static_cast<const char *>(keyIdxPrefix), keyIdxPrefix.QEmpty() ? "" : " ", arMod.GetFullName());
                        Scaleform::GFx::Value str;
                        UIUtils::CreateManagedString(*pUIMovie, &str, ptemp);
                        obj.SetMember("text", str);
                        obj.SetMember("noScroll", true);
                        obj.SetMember("rank", static_cast<Scaleform::UInt32>(acRank));
                        str.SetUndefined();
                        obj.SetMember("filterFlag", static_cast<Scaleform::SInt32>(ShouldShowModSlot(atuple.Second, nodeIdx) ? 1 : 2));
                        entryList.PushBack(obj);
                        bnameFound = true;
                        return BSContainer::Stop;
                    }
                    return BSContainer::Continue;
                }, false);
            }

            if (!bnameFound && atuple.Second->GetDisplayName()) {
                BSFixedString keyIdxPrefix;
                GetPrefixForKeywordAndIndex(atuple.Second, nodeIdx, keyIdxPrefix, true);
                char ptemp[MAX_PATH];
                memset(ptemp, 0, sizeof(ptemp));
                BSsprintf(ptemp, sizeof(ptemp), "%s%s%s", keyIdxPrefix.QString(), keyIdxPrefix.QEmpty() ? "" : " ",
                          !BSstrempty(atuple.Second->GetDisplayName()) ? atuple.Second->GetDisplayName() : atuple.Second->GetFormEditorID());
                obj.SetMember("filterFlag", static_cast<Scaleform::SInt32>(ShouldShowModSlot(atuple.Second, nodeIdx) ? 1 : 2));
                obj.SetMember("text", ptemp);
                entryList.PushBack(obj);
            }
            return BSContainer::Continue;
        });

        Scaleform::GFx::Value filterer;
        arModList.GetMember("filterer", &filterer);
        filterer.SetMember("itemFilter", static_cast<Scaleform::SInt32>(1));
        arModList.SetMember("entryList", entryList);
        arModList.SetMember("entryListCount", static_cast<Scaleform::SInt32>(entryList.GetArraySize()));
    }
}

void RobotModMenu::SwitchMod(int aiIndex, Scaleform::GFx::Value &aEntryList) {
    SetCurrentModTreeNode();
    Scaleform::GFx::Value entryList;
    ModChoiceList.GetMember("entryList", &entryList);
    unsigned int selectedIndex = 0xFFFFFFFF;
    if (entryList.IsArray()) {
        for (unsigned int index = 0; selectedIndex == 0xFFFFFFFF && index < entryList.GetArraySize(); index++) {
            Scaleform::GFx::Value element, equipState;
            entryList.GetElement(index, &element);
            element.GetMember("equipState", &equipState);
            if (equipState.IsInt() && equipState.GetInt() > 0)
                selectedIndex = index;
        }
    }
    uiLastModChoiceIndex = selectedIndex != 0xFFFFFFFF ? selectedIndex : uiModChoiceIndex;
    if (aiIndex >= 0 && aiIndex < static_cast<int>(ModChoiceArray.QSize()))
        uiModChoiceIndex = aiIndex;
    else
        uiModChoiceIndex = 0;

    if (uiModChoiceIndex < ModChoiceArray.QSize()) {
        BuildABot::QueuePreviewMod(ModChoiceArray[uiModChoiceIndex].pMod,
                                   BuildABot::pCurrentModNode && !BuildABot::pCurrentModNode->QSelectedMod() ? nullptr : ModChoiceArray[uiLastModChoiceIndex].pMod);
        auto lambda = [&](TESForm *apObj, unsigned int) -> BSContainer::ForEachResult {
            if (apObj->GetFormType() == KYWD_ID && aEntryList.IsArray()) {
                Scaleform::GFx::Value tmpObj;
                pUIMovie->CreateObject(&tmpObj);
                tmpObj.SetMember("text", static_cast<BGSKeyword *>(apObj)->GetDisplayName());
                aEntryList.PushBack(tmpObj);
            }
            return BSContainer::Continue;
        };
        if (ModChoiceArray[uiModChoiceIndex].pRecipe)
            BGSTypedFormValuePair::ForEachPair(lambda, ModChoiceArray[uiModChoiceIndex].pRequiredItems);
    }
}

void RobotModMenu::NextItemPart() {
    ExamineMenu::NextItemPart();
    SetCurrentModTreeNode();
}

void RobotModMenu::PreviousItemPart() {
    ExamineMenu::PreviousItemPart();
    SetCurrentModTreeNode();
}

namespace {

BaseBotConfirmCallback::BaseBotConfirmCallback(RobotModMenu *apThisMenu) : ExamineConfirmMenu::ICallback(apThisMenu) {}

void BaseBotConfirmCallback::OnAccept() {
    static_cast<RobotModMenu *>(pThisMenu)->BaseBotBuildConfirmed();
}

void FavoriteMissingComponentsConfirmCallback::OnAccept() {
    RequiredItems.ForEach([](BSTTuple<TESBoundObject *, unsigned int> RequiredItem) -> BSContainer::ForEachResult {
        if (!FavoritesManager::QInstance().IsComponentFavorite(RequiredItem.First))
            FavoritesManager::QInstance().ToggleComponentFavorite(RequiredItem.First);
        return BSContainer::Continue;
    });
}

}  // namespace

void RobotModMenu::UpdateItemList(int) {
    BGSListForm *ptopSlotList = static_cast<BGSListForm *>(RobotWorkBench_TopSlotList.QForm());
    Scaleform::GFx::Value itemListArray;
    Scaleform::GFx::Value newItemObj;
    ItemList.GetMember("entryList", &itemListArray);
    itemListArray.ClearElements();
    if (ptopSlotList) {
        ptopSlotList->ForEachInList([&](TESForm *apForm) -> BSContainer::ForEachResult {
            pUIMovie->CreateObject(&newItemObj);
            newItemObj.SetMember("enabled", true);
            newItemObj.SetMember("text", static_cast<BGSKeyword *>(apForm)->GetDisplayName());
            newItemObj.SetMember("filterFlag", static_cast<Scaleform::SInt32>(ShouldShowModSlot(static_cast<BGSKeyword *>(apForm)) ? 1 : 2));
            itemListArray.PushBack(newItemObj);
            return BSContainer::Continue;
        });
    }
    Scaleform::GFx::Value filterer;
    ItemList.GetMember("filterer", &filterer);
    filterer.SetMember("itemFilter", static_cast<Scaleform::SInt32>(1));
    ItemList.Invoke("RefreshList", nullptr);
}

BGSDefaultObject RobotRenamed_AV("RobotRenamed_AV", 98, "Actor value to indicate a renamed robot.");

void RobotModMenu::UpdateItemCard(bool abValue) {}

void RobotModMenu::onUpdateItemCard() {
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > sprobot(BuildABot::QBuildRobot());
    Actor *probotAct = sprobot->IsActor();
    static TupleUtils::FirstObjectSortingFunctor<unsigned int, float> sortFunctor;
    if (!BuildABot::QModPreviewQueued() && !ItemInfoList.IsUndefined()) {
        Scaleform::GFx::Value infoObj, entryVal, newEntryParam;
        ItemInfoList.GetMember("InfoObj", &infoObj);
        if (infoObj.IsArray())
            infoObj.ClearElements();
        else
            pUIMovie->CreateArray(&infoObj);

        if (!infoObj.IsNull()) {
            const TESNPC::InstanceData *pcurrentData[2];
            pcurrentData[0] = static_cast<const TESNPC::InstanceData *>(sprobot->GetInstanceData());
            pcurrentData[1] = static_cast<const TESNPC::InstanceData *>(BuildABot::spOriginalInstanceData.GetPtr());

            BSTArray<BSTTuple<TESObjectWEAP *, unsigned int> > weapons[2];
            // One entry for each type of damage, and one for the weapons after the first.
            BSScrapArray<BSTTuple<unsigned int, float> > damageValuesPerType[2];
            BSScrapArray<BSTTuple<unsigned int, float> > compareResistInfo;
            for (unsigned int compareIdx = 0; compareIdx < 2; compareIdx++) {
                for (unsigned int i = 0; i < InventoryUserUIUtils::GetNumDamagePositions() + 1; i++) {
                    if (i < InventoryUserUIUtils::GetNumDamagePositions())
                        SortedInsert(damageValuesPerType[compareIdx], BSTTuple<unsigned int, float>(i + 1, 0.0f), sortFunctor);
                    else
                        damageValuesPerType[compareIdx].Add(BSTTuple<unsigned int, float>(1, 0.0f));
                }
            }
            for (unsigned int i = 0; i < InventoryUserUIUtils::GetNumDamagePositions(); i++)
                SortedInsert(compareResistInfo, BSTTuple<unsigned int, float>(i + 1, 0.0f), sortFunctor);

            for (unsigned int compareIdx = 0; compareIdx < 2; compareIdx++) {
                if (pcurrentData[compareIdx]) {
                    unsigned int weaponCount = 0;
                    if (pcurrentData[compareIdx]->pForcedInventory) {
                        pcurrentData[compareIdx]->pForcedInventory->ForEach([&](TESBoundObject *apObj) -> BSContainer::ForEachResult {
                            if (apObj->GetFormType() == WEAP_ID) {
                                TESObjectWEAP *pweap = static_cast<TESObjectWEAP *>(apObj);
                                const TESObjectWEAP::InstanceData *pweapdata = static_cast<const TESObjectWEAP::InstanceData *>(apObj->GetBaseInstanceData());
                                BGSObjectInstanceT<TESObjectWEAP> weapInstance(pweap, const_cast<TESObjectWEAP::InstanceData *>(pweapdata));
                                float generalDamageMult = 1.0f;
                                TESAmmo *pammo = weapInstance.QObject()->QAmmo(weapInstance.QInstanceData());
                                float fdamage = CombatFormulas::GetWeaponDisplayDamage(weapInstance, pammo, 1.0f);
                                weapons[compareIdx].Add(pweap, weaponCount);
                                if (!BSCloseTo(fdamage, 0.0f, 0.0001f)) {
                                    unsigned int entryIdx = Find(damageValuesPerType[compareIdx],
                                                                 InventoryUserUIUtils::GetDamageTypePosition(ActorValue::QDAMAGE_RESISTANCE()), 0, DamageTypeFindFunc);
                                    if (weaponCount++ > 0)
                                        damageValuesPerType[compareIdx][InventoryUserUIUtils::GetNumDamagePositions()].Second += fdamage;
                                    else if (entryIdx != 0xFFFFFFFF)
                                        damageValuesPerType[compareIdx][entryIdx].Second += fdamage;
                                }
                                BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::MOD_ATTACK_DAMAGE, pPlayer, &weapInstance, nullptr, &generalDamageMult);

                                pweapdata->ForEachDamageType([&](TESForm *apForm, int aValue) -> BSContainer::ForEachResult {
                                    BGSDamageType *pdamageType = static_cast<BGSDamageType *>(apForm);
                                    BGSObjectInstance damageTypeInstance(pdamageType, nullptr);
                                    float typedDamageMult = 1.0f;
                                    BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::MOD_TYPED_ATTACK_DAMAGE, pPlayer, &weapInstance, &damageTypeInstance, nullptr,
                                                                    &typedDamageMult);
                                    float ftypedDamage = aValue * generalDamageMult * typedDamageMult;
                                    if (pdamageType->QResistance() == &ActorValue::QDAMAGE_RESISTANCE())
                                        ftypedDamage += fdamage;
                                    unsigned int entryIdx = Find(damageValuesPerType[compareIdx], InventoryUserUIUtils::GetDamageTypePosition(pdamageType), 0,
                                                                 DamageTypeFindFunc);
                                    if (entryIdx != 0xFFFFFFFF)
                                        damageValuesPerType[compareIdx][entryIdx].Second += ftypedDamage;
                                    return BSContainer::Continue;
                                });

                                auto forEachEnchantment = [&](EnchantmentItem *apEnch) -> BSContainer::ForEachResult {
                                    BGSObjectInstance enchantment(apEnch, nullptr);
                                    BGSObjectInstance unknownTarget(nullptr, nullptr);
                                    if (apEnch) {
                                        apEnch->ForEachEffectItem([&](EffectItem *apItem) -> BSContainer::ForEachResult {
                                            if (apItem->QEffectSetting() && !apItem->QEffectSetting()->IsFlagSet(EffectSetting::HIDDEN)) {
                                                const ActorValueInfo *pinfo = apItem->QEffectSetting()->GetResistanceVariable();
                                                float mag = apItem->GetMagnitude();
                                                BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::MOD_SPELL_MAGNITUDE, pPlayer, &enchantment, &unknownTarget, &mag);
                                                if (pinfo && mag > 0.0f) {
                                                    unsigned int entryIdx = Find(damageValuesPerType[compareIdx], InventoryUserUIUtils::GetDamageTypePosition(*pinfo), 0,
                                                                                 DamageTypeFindFunc);
                                                    if (entryIdx != 0xFFFFFFFF)
                                                        damageValuesPerType[compareIdx][entryIdx].Second += mag;
                                                }
                                            }
                                            return BSContainer::Continue;
                                        });
                                    }
                                    return BSContainer::Continue;
                                };
                                TESEnchantableForm::ForEachEnchantingOnForm(weapInstance.QObject(), nullptr, pweapdata, forEachEnchantment);
                                BGSProjectile *pproj = pweap->GetOverrideProjectile(pweapdata);
                                BGSExplosion *pexplosion = pproj ? pproj->GetExplosion() : nullptr;
                                if (pexplosion)
                                    TESEnchantableForm::ForEachEnchantingOnForm(pexplosion, nullptr, nullptr, forEachEnchantment);
                            }
                            return BSContainer::Continue;
                        });
                    }
                }
            }

            ActorValue::ForEachActorValue([&](const ActorValueInfo &arInfo) -> BSContainer::ForEachResult {
                float resistVal = sprobot->GetActorValue(arInfo);
                if (arInfo != ActorValue::QPOISON_RESISTANCE() && arInfo != ActorValue::QRAD_EXPOSURE_RESISTANCE()
                    && arInfo != ActorValue::QRAD_INGESTION_RESISTANCE() && resistVal != 0.0f) {
                    unsigned int resistIdx = InventoryUserUIUtils::GetDamageTypePosition(arInfo);
                    unsigned int entryIdx = Find(compareResistInfo, resistIdx, 0, DamageTypeFindFunc);
                    if (entryIdx != 0xFFFFFFFF)
                        compareResistInfo[entryIdx].Second += resistVal;
                }
                return BSContainer::Continue;
            }, ActorValue::RESISTANCE);

            float totalDamage = 0.0f;
            float originalTotalDamage = 0.0f;
            for (const BSTTuple<unsigned int, float> &entry : damageValuesPerType[0])
                totalDamage += entry.Second;
            for (const BSTTuple<unsigned int, float> &entry : damageValuesPerType[pcurrentData[1] ? 1 : 0])
                originalTotalDamage += entry.Second;

            for (unsigned int i = 0; i < damageValuesPerType[0].QSize(); i++) {
                bool sameFirstWeapon = weapons[0].QSize() > 0 && weapons[1].QSize() > 0 && weapons[0][0].First == weapons[1][0].First;
                if (i == 0 && !sameFirstWeapon) {
                    // The damage of another weapon is not compared with that of the first.
                    unsigned int swapIdx = damageValuesPerType[0][0].First > i ? 1 : 0;
                    BSTTuple<unsigned int, float> temp = damageValuesPerType[swapIdx][0];
                    damageValuesPerType[swapIdx][0].First = damageValuesPerType[swapIdx][InventoryUserUIUtils::GetNumDamagePositions()].First;
                    damageValuesPerType[swapIdx][0].Second = damageValuesPerType[swapIdx][InventoryUserUIUtils::GetNumDamagePositions()].Second;
                    damageValuesPerType[swapIdx][InventoryUserUIUtils::GetNumDamagePositions()].First = temp.First;
                    damageValuesPerType[swapIdx][InventoryUserUIUtils::GetNumDamagePositions()].Second = temp.Second;
                }
                entryVal.SetNumber(damageValuesPerType[0][i].Second);
                IUUIIUtils::AddItemCardInfoEntry(infoObj, newEntryParam, PipboyInventoryData::ItemCardDamageKeySC, entryVal,
                                                 damageValuesPerType[0][i].Second - damageValuesPerType[1][i].Second, totalDamage, originalTotalDamage);
                newEntryParam.SetMember(PipboyInventoryData::DamageTypeKeySC.QString(), static_cast<Scaleform::UInt32>(damageValuesPerType[0][i].First));
            }

            float totalResist = 0.0f;
            float originalTotalResist = 0.0f;
            for (const BSTTuple<unsigned int, float> &entry : CachedResistInfo)
                originalTotalResist += entry.Second;
            if (pcurrentData[1]) {
                for (const BSTTuple<unsigned int, float> &entry : compareResistInfo)
                    totalResist += entry.Second;
            } else {
                for (const BSTTuple<unsigned int, float> &entry : CachedResistInfo)
                    totalResist += entry.Second;
            }
            for (BSTTuple<unsigned int, float> entry : compareResistInfo) {
                float difference = entry.Second;
                for (const BSTTuple<unsigned int, float> &originalEntry : CachedResistInfo) {
                    if (originalEntry.First == entry.First)
                        difference -= originalEntry.Second;
                }
                entryVal.SetNumber(entry.Second);
                IUUIIUtils::AddItemCardInfoEntry(infoObj, newEntryParam, PipboyInventoryData::ItemCardDefenseRatingKeySC, entryVal, difference, totalResist,
                                                 originalTotalResist);
                newEntryParam.SetMember(PipboyInventoryData::DamageTypeKeySC.QString(), static_cast<Scaleform::UInt32>(entry.First));
            }

            float carryWeight = probotAct->GetMaxCarryWeight();
            float originalCarryWeight = BuildABot::spOriginalInstanceData ? BuildABot::OriginalCarryWeight : carryWeight;
            entryVal.SetNumber(carryWeight);
            static BSFixedStringCS strCarryWeightCS(sItemCardCarryWt.String());
            IUUIIUtils::AddItemCardInfoEntry(infoObj, newEntryParam, strCarryWeightCS, entryVal, carryWeight - originalCarryWeight, carryWeight, originalCarryWeight);

            float health = probotAct->GetActorValue(ActorValue::QHEALTH());
            float originalHealth = BuildABot::spOriginalInstanceData ? BuildABot::OriginalHealth : health;
            entryVal.SetNumber(health);
            IUUIIUtils::AddItemCardInfoEntry(infoObj, newEntryParam, PipboyInventoryData::ItemCardHealthKeySC, entryVal, health - originalHealth, health, originalHealth);
        }
        MenuObj.Invoke("RefreshItemCard", nullptr);
    } else {
        BuildABot::ItemCardUpdateQueued = true;
    }
}

void RobotModMenu::SetMouseRotation(bool aRotation) {
    BuildABot::inputHandler.bMouseRotation = aRotation;
}

BSEventNotifyControl RobotModMenu::ProcessEvent(const ActorCPMEvent &arEvt, BSTEventSource<ActorCPMEvent> *) {
    BSPointerHandle<TESObjectREFR> copy = arEvt.hevtSrc;
    BuildABot::HandleActorCastPermanentMagicEvent(copy);
    return Continue;
}

bool RobotModMenu::AddLooseModToModChoiceArray(BGSMod::Attachment::Mod *pmod, unsigned char crank) {
    bool modValid = !GetNodeSelectedModHasNoDetachKeyword(BuildABot::pCurrentModNode) && !BuildABot::SelectionDirectionalExcludedMods.GetIsElement(pmod)
        && (!BuildABot::pCurrentModNode || !pmod || BuildABot::CanModBePlacedAtIdx(*pmod, BuildABot::pCurrentModNode->QIndex()));
    if (modValid) {
        modValid = Find(ModChoiceArray, BSTTuple<BGSMod::Attachment::Mod *, unsigned char>(pmod, crank), 0,
                             [](const WorkbenchMenuBase::ModChoiceData &arModChoiceData, const BSTTuple<BGSMod::Attachment::Mod *, unsigned char> &arModAndRank) {
            return arModChoiceData.pMod == arModAndRank.First && arModChoiceData.cRank == arModAndRank.Second;
        }) == 0xFFFFFFFF;
        if (modValid)
            ExamineMenu::AddLooseModToModChoiceArray(pmod, 0);
    }
    return modValid;
}

bool RobotModMenu::GetNodeSelectedModHasNoDetachKeyword(BuildABot::ModTreeNode *apNode) {
    const BGSMod::Attachment::Mod *pselected = apNode ? apNode->QSelectedMod() : nullptr;
    if (pselected) {
        BGSKeyword *pnoDetachKeyword = static_cast<BGSKeyword *>(NoDetachKeyword.QForm());
        if (pnoDetachKeyword)
            return pselected->HasFilterKeyword(pnoDetachKeyword);
    }
    return false;
}

void RobotModMenu::CacheResistInfo() {
    CachedResistInfo.Clear(true);
    for (unsigned int i = 0; i < InventoryUserUIUtils::GetNumDamagePositions(); i++)
        SortedInsert(CachedResistInfo, BSTTuple<unsigned int, float>(i + 1, 0.0f), TupleUtils::FirstObjectSortingFunctor<unsigned int, float>());
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > sprobot(BuildABot::QBuildRobot());
    if (sprobot) {
        ActorValue::ForEachActorValue([&](const ActorValueInfo &arInfo) -> BSContainer::ForEachResult {
            float resistVal = sprobot->GetActorValue(arInfo);
            if (arInfo != ActorValue::QPOISON_RESISTANCE() && arInfo != ActorValue::QRAD_EXPOSURE_RESISTANCE()
                && arInfo != ActorValue::QRAD_INGESTION_RESISTANCE() && resistVal != 0.0f) {
                unsigned int resistIdx = InventoryUserUIUtils::GetDamageTypePosition(arInfo);
                unsigned int entryIdx = Find(CachedResistInfo, resistIdx, 0, DamageTypeFindFunc);
                if (entryIdx != 0xFFFFFFFF)
                    CachedResistInfo[entryIdx].Second += resistVal;
            }
            return BSContainer::Continue;
        }, ActorValue::RESISTANCE);
    }
}

void RobotModMenu::ShowCurrent3D() {
    UIUtils::SetText(ItemNameTextField, GetCurrentName(), false, false);
    bQueueItemHighlight = true;
}
