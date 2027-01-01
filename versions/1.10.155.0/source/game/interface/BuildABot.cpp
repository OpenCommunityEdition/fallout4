#include "bscore/bsassert.h"
#include "bscore/bscoreutils.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstscrapset.h"
#include "bscore/bstset.h"
#include "bscore/bsttuple.h"
#include "bsdevices/bsinputevent.h"
#include "bshavok/bsconnectpoint.h"
#include "bsmain/bsnodevisitation.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlesmartpointer.h"
#include "bsmain/xinisetting.h"
#include "bsshader/bsfadenode.h"
#include "bsshader/bsshaderutil.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/ai/actorequipmanager.h"
#include "game/ai/aiprocess.h"
#include "game/ai/playercharacter.h"
#include "game/interface/buildabot.h"
#include "game/interface/buildabot.local.h"
#include "game/magic/magictarget.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "shared/animation/bgssynchronizedanimationmanager.local.h"
#include "shared/extradata/bgsobjectinstanceextra.h"
#include "shared/extradata/extradatalist.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/formcomponents/bgsattachparentarray.h"
#include "shared/formcomponents/bgskeywordform.h"
#include "shared/formcomponents/tescontainer.h"
#include "shared/magic/enchantmentitem.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/misc/handlemanager.h"
#include "shared/misc/vatseffectcontrol.h"
#include "shared/tesforms/character/bgsequipslot.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/character/tesnpc.h"
#include "shared/tesforms/gameplay/bgsdefaultobject.h"
#include "shared/tesforms/objects/bgsconstructibleobject.h"
#include "shared/tesforms/objects/bgsmod_object.h"
#include "shared/tesforms/objects/teslevitem.h"
#include "shared/tesforms/objects/tesobjectmisc.h"
#include "shared/tesforms/objects/tesobjectweap.h"
#include "shared/tesforms/world/tesobjectrefr.h"

namespace BuildABot { extern bool bEnabled; }
namespace BuildABot { extern bool QueuedPreviewMod; }
namespace BuildABot { extern BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hBuildRobot; }
namespace BuildABot { void QueuePreviewMod(const BGSMod::Attachment::Mod *, const BGSMod::Attachment::Mod *); }
namespace BuildABot { extern bool QueueRevertMod; }
#undef BS_FILE
#define BS_FILE "Interface\\BuildABot.cpp"

extern BGSDefaultObject RobotWorkBench_Codsworth;
extern BGSDefaultObject RobotWorkBench_Curie;
namespace BuildABot {
extern BGSLoadFormBuffer AnimLoadFormBuffer;
}
namespace BuildABot {
extern BSPointerHandle<TESObjectREFR> hBuildRobot;
}
namespace BuildABot {
extern BSTArray<BSTTuple<const BGSMod::Attachment::Mod *, unsigned char> > ModAndIdxRemovedFromCurrentNodeA;
}
namespace BuildABot {
extern BSTArray<BSTTuple<unsigned int, unsigned int> > CodsworthReplacementA;
}
namespace BuildABot {
extern BSTArray<BSTTuple<unsigned int, unsigned int> > CurieReplacementA;
}
namespace BuildABot {
extern BSTArray<BSTTuple<unsigned int, unsigned int> > DirectionalExclusionA;
}
namespace BuildABot {
extern BSTArray<BSTTuple<unsigned int, unsigned int> > ModExclusionA;
}
namespace BuildABot {
extern BSTHashMap<unsigned int, unsigned char> AssignedModToIndexMap;
}
namespace BuildABot {
extern BSTSet<const BGSKeyword *> EquipWeapFirstKeywords;
}
namespace BuildABot {
extern BSTSet<const BGSMod::Attachment::Mod *> SelectionDirectionalExcludedMods;
}
namespace BuildABot {
extern BSTSet<const BGSMod::Attachment::Mod *> SelectionExcludedMods;
}
namespace BuildABot {
extern BSTSmartPointer<TBO_InstanceData> spOriginalInstanceData;
}
namespace BuildABot {
extern BGSObjectInstanceExtra *pOriginalObjectInstanceExtra;
}
namespace BuildABot {
extern BGSMod::Attachment::Mod *pPreviousMod;
}
namespace BuildABot {
extern ModTreeNode *pCurrentModNode;
}
namespace BuildABot {
extern ModTreeNode *pModRootNode;
}
namespace BuildABot {
extern float OriginalCarryWeight;
}
namespace BuildABot {
extern float OriginalHealth;
}
namespace BuildABot {
extern bool InitializedAnimation;
}
namespace BuildABot {
extern bool PreviousModSet;
}
namespace BuildABot {
extern bool bModSlotListDirty;
}
namespace BuildABot {
extern bool bQueueAnimInit;
}
namespace BuildABot {
bool CanModBePlacedAtIdx(const BGSMod::Attachment::Mod &arMod, unsigned char aIndex);
}
namespace BuildABot {
void CollectModsUnderNode(const ModTreeNode &arNode, BSScrapArray<BSTTuple<const BGSMod::Attachment::Mod *, unsigned char> > &arModAndIdxA);
}
namespace BuildABot {
bool DoesEquipWeaponHaveOrderHint(const Actor &arRobot);
}
namespace BuildABot {
ModTreeNode *FindModTreeNode(ModTreeNode &arNode, const BGSKeyword *apKeyword, const unsigned char ucIdx);
}
namespace BuildABot {
ModTreeNode *FindModTreeNode(ModTreeNode &arNode, const BGSMod::Attachment::Mod *apMod, const unsigned char ucIdx);
}
namespace BuildABot {
BSPointerHandle<TESObjectREFR> QBuildRobot();
}
namespace BuildABot {
void RemoveInstanceDataEffects(TESObjectREFR &arRobot);
}
namespace BuildABot {
void SwapRace(TESObjectREFR &arRobot);
}
namespace BuildABot {
void UpdateActorModEffects(Actor &arRobot);
}
namespace BuildABot {
void UpdateSelectionExcludedMods();
}
namespace BuildABot { namespace VATSHighlightUtils {
extern BSTSet<NiPointer<BSGeometry> > FadedGeometrySet;
}}
namespace BuildABot { namespace VATSHighlightUtils {
extern float fCurrentRemoveFade;
}}
namespace BuildABot { namespace VATSHighlightUtils {
void SetHightlightedAvObject(NiAVObject *apObject);
}}

namespace BuildABot {

ChangeRegistrationForTransformDelta::ChangeRegistrationForTransformDelta(Actor &arActor, bool abRegisterScene) : rActor(arActor),
                                                                         bRegisterScene(abRegisterScene) {}

ModTreeNode::ModTreeNode(ModTreeNode &arParent, const BGSKeyword &arKeyword, unsigned char aIdx, bool aAddEmptyAvailableEntry) :
    Name(arKeyword.GetDisplayName()), pParent(&arParent), pKeyword(&arKeyword), SelectedModIdx(0), ucIndex(aIdx) {
    if (aAddEmptyAvailableEntry)
        AvailableModA.Add(nullptr);
    TESDataHandler::QInstance().ForEachFormOfType(OMOD_ID, [&](TESForm *apForm) -> BSContainer::ForEachResult {
        const BGSMod::Attachment::Mod *pmod = static_cast<const BGSMod::Attachment::Mod *>(apForm);
        if (pmod && pmod->QTarget() == NPC__ID && pmod->QAttachPoint().GetKeyword() == &arKeyword && BGSConstructibleObject::FindRecipe(pmod)
            && CanModBePlacedAtIdx(*pmod, aIdx))
            AvailableModA.Add(pmod);
        return BSContainer::Continue;
    });
    BSASSERT(174, AvailableModA.QSize() > 0, "No mods available for passed keyword?");
}

ModTreeNode *ModTreeNode::AddChild(const BGSKeyword &arKeyword, unsigned char aIndex, bool aAddEmptyAvailableEntry) {
    ModTreeNode *pchild = nullptr;
    bool hasNodeAlready = false;
    ChildrenA.ForEach([&](ModTreeNode *apChildNode) -> BSContainer::ForEachResult {
        if (apChildNode && apChildNode->QKeyword() == &arKeyword && apChildNode->QIndex() == aIndex)
            hasNodeAlready = true;
        return hasNodeAlready ? BSContainer::Stop : BSContainer::Continue;
    });
    BSASSERT(200, !hasNodeAlready, "Modtree node already has child for passed keyword/index.");
    if (!hasNodeAlready) {
        pchild = new ModTreeNode(*this, arKeyword, aIndex, aAddEmptyAvailableEntry);
        ChildrenA.Add(pchild);
    }
    return pchild;
}

void ModTreeNode::SetSelectedMod(const BGSMod::Attachment::Mod *apSelectedMod) {
    const unsigned int modIdx = Find(AvailableModA, apSelectedMod);
    if (modIdx != 0xFFFFFFFF && modIdx != SelectedModIdx) {
        SelectedModIdx = modIdx;
        ClearArray(ChildrenA, true);
        if (AvailableModA[SelectedModIdx])
            RebuildChildArray();
    }
}

bool ModTreeNode::AddNodesFor3DConnectPoints(ModTreeNode &arRoot, NiAVObject *ap3d) {
    bool nodesAdded = false;
    BSTObjectArena<const BSConnectPoint::ChildOrigin *, BSTObjectArenaScrapAlloc, 32> connectChildOriginA;
    BSVisit::TraverseScenegraphGeometries(ap3d, [&](BSGeometry *apGeom) -> BSVisit::BSVisitControl {
        const BSConnectPoint::ChildOrigin *porigin = BSConnectPoint::ChildOrigin::Find(apGeom);
        if (porigin && porigin->QOrigin() && Find(connectChildOriginA, porigin) == 0xFFFFFFFF)
            connectChildOriginA.Add(porigin);
        return BSVisit::Continue;
    });

    connectChildOriginA.ForEach([&](const BSConnectPoint::ChildOrigin *apChildOrigin) -> BSContainer::ForEachResult {
        const BGSMod::Attachment::Mod *pmod = static_cast<const BGSMod::Attachment::Mod *>(TESForm::GetFormByNumericID(apChildOrigin->QID()));
        ModTreeNode *pmodeNode = FindModTreeNode(arRoot, pmod, apChildOrigin->QIndex());
        if (pmodeNode) {
            const BSConnectPoint::Parents *pconnectParents = BSConnectPoint::Parents::Find(apChildOrigin->QOrigin());
            if (pconnectParents) {
                // The names of the points for the second and further parts of a kind end in "|index".
                pconnectParents->ForEach([&](const BSTSmartPointer<BSConnectPoint::Parent> apParent) -> BSContainer::ForEachResult {
                    if (apParent->QName().QLength() > 2) {
                        const char *pnoPrefixChild = apParent->QName().QString() + 2;
                        const char *psuffix = strrchr(pnoPrefixChild, '|');
                        if (psuffix && BSstrlen(psuffix) > 1) {
                            const int index = atoi(psuffix + 1);
                            if (index) {
                                char childNameTemp[256] = "";
                                BSstrcpy(childNameTemp, sizeof(childNameTemp), pnoPrefixChild);
                                childNameTemp[psuffix - pnoPrefixChild] = '\0';
                                pmod->QAttachParents().ForEachKeyword([&](const BGSKeyword *apKeyword) -> BSContainer::ForEachResult {
                                    const char *pkeywordID = apKeyword->GetFormEditorID();
                                    const char *pkeywordName = strrchr(pkeywordID, '_');
                                    if (BSstristr(pkeywordName, childNameTemp)) {
                                        ModTreeNode *pchildModNode = FindModTreeNode(*pmodeNode, apKeyword, static_cast<unsigned char>(index));
                                        if (!pchildModNode) {
                                            pmodeNode->AddChild(*apKeyword, static_cast<unsigned char>(index), true);
                                            nodesAdded = true;
                                        }
                                    }
                                    return BSContainer::Continue;
                                });
                            }
                        }
                    }
                    return BSContainer::Continue;
                });
            }
        }
        return BSContainer::Continue;
    });
    return nodesAdded;
}

bool ModTreeNode::RemoveModsWithoutRecipes() {
    bool modRemoved = false;
    for (int i = AvailableModA.QSize() - 1; i >= 0; i--) {
        if (AvailableModA[i] && !BGSConstructibleObject::FindRecipe(AvailableModA[i])) {
            AvailableModA.Remove(i);
            modRemoved = true;
        }
    }
    if (modRemoved) {
        if (!AvailableModA.QEmpty())
            SetSelectedMod(AvailableModA[0]);
        else
            SelectedModIdx = 0;
    }
    return modRemoved;
}

void ModTreeNode::RebuildChildArray() {
    if (pParent && pParent->QIndex())
        ucIndex = pParent->QIndex();
    BSASSERT(473, ChildrenA.QEmpty(), "Should be empty");
    if (AvailableModA[SelectedModIdx]) {
        AvailableModA[SelectedModIdx]->QAttachParents().ForEachKeyword([&](BGSKeyword *apKeyword) -> BSContainer::ForEachResult {
            if (apKeyword)
                AddChild(*apKeyword, ucIndex, true);
            return BSContainer::Continue;
        });
    }
}

BSTArray<BSTTuple<unsigned int, unsigned int>, BSTArrayHeapAllocator> CodsworthReplacementA;
BSTArray<BSTTuple<unsigned int, unsigned int>, BSTArrayHeapAllocator> CurieReplacementA;
BSTArray<BSTTuple<unsigned int, unsigned int>, BSTArrayHeapAllocator> ModExclusionA;
BSTArray<BSTTuple<unsigned int, unsigned int>, BSTArrayHeapAllocator> DirectionalExclusionA;

void SetBuildRobot(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahBuildRobot) {
    hBuildRobot = ahBuildRobot;
}

BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QBuildRobot() {
    return hBuildRobot;
}

bool HasBuildRobot() {
    return hBuildRobot != BSUntypedPointerHandle<21, 5>::hNull;
}

bool QEnabled() {
    return bEnabled;
}

BGSLoadFormBuffer AnimLoadFormBuffer;

bool UpdateRobotAndModTreeSelection(TESObjectREFR &arRobot, BGSObjectInstanceExtra *apObjectInstanceExtra) {
    bool modTreeChanged = false;
    if (apObjectInstanceExtra && pModRootNode) {
        BGSObjectInstanceExtra *probotObjectInstanceExtra = static_cast<BGSObjectInstanceExtra *>(arRobot.QExtra().GetExtraData(EXTRA_OBJECTINSTANCE));
        apObjectInstanceExtra->ForEachAttachmentAndIndex([&](const BGSMod::Attachment::Mod &arMod, const unsigned char aIndex) -> BSContainer::ForEachResult {
            if (arMod.QAttachPoint().GetKeyword()) {
                ModTreeNode *pnode = FindModTreeNode(*pModRootNode, arMod.QAttachPoint().GetKeyword(), aIndex);
                if (pCurrentModNode != pnode && pnode && pnode->QSelectedMod() != &arMod) {
                    pnode->SetSelectedMod(&arMod);
                    if (probotObjectInstanceExtra != apObjectInstanceExtra && probotObjectInstanceExtra)
                        probotObjectInstanceExtra->AddMod(arMod, aIndex, 1, true);
                    modTreeChanged = true;
                }
            }
            return BSContainer::Continue;
        }, false);
    }
    return modTreeChanged;
}

void DetachMod3d(NiAVObject *ap3d, BGSObjectInstanceExtra *apObjectInstanceExtra, const BSTTuple<const BGSMod::Attachment::Mod *, unsigned char> &arModAndIdx) {
    BSTObjectArena<NiPointer<BSGeometry>, BSTObjectArenaScrapAlloc, 32> modGeomA;
    BSTObjectArena<NiPointer<BSFadeNode>, BSTObjectArenaScrapAlloc, 32> fadeNodeA;
    BSVisit::TraverseScenegraphAVObjects(ap3d, [&](NiAVObject *apAVObj) -> BSVisit::BSVisitControl {
        BSGeometry *pgeom = apAVObj->IsGeometry();
        if (pgeom) {
            const BSConnectPoint::ChildOrigin *pchildOrg = BSConnectPoint::ChildOrigin::Find(pgeom);
            if (pchildOrg) {
                const BGSMod::Attachment::Mod *pgeomMod = apObjectInstanceExtra->GetModFromID(pchildOrg->QID());
                if (pgeomMod == arModAndIdx.First && pchildOrg->QIndex() == arModAndIdx.Second)
                    modGeomA.Add(pgeom);
            }
        } else if (apAVObj->IsFadeNode()) {
            fadeNodeA.Add(static_cast<BSFadeNode *>(apAVObj));
        }
        return BSVisit::Continue;
    });
    for (BSGeometry *pgeom : modGeomA) {
        BSASSERT(1133, pgeom, "Should be null checked when gathered above.");
        if (pgeom->GetParent())
            pgeom->GetParent()->DetachChild(pgeom);
    }
    for (BSFadeNode *pfade : fadeNodeA) {
        BSASSERT(1140, pfade, "Should be null checked when gathered above.");
        pfade->UpdateGeomArray(-1);
    }
}

bool SwapMods(TESObjectREFR &arRobot, BSScrapArray<BSTTuple<const BGSMod::Attachment::Mod *, unsigned char> > &arModAndIdxA,
              const BSTArray<BSTTuple<unsigned int, unsigned int> > &arModSwapA) {
    BGSObjectInstanceExtra *pobjectInstanceExtra = static_cast<BGSObjectInstanceExtra *>(arRobot.QExtra().GetExtraData(EXTRA_OBJECTINSTANCE));
    bool foundOldMods = false;
    BSTArray<BSTTuple<const BGSMod::Attachment::Mod *, unsigned char>, BSScrapArrayAllocator>::Iterator modAndIdxIter = arModAndIdxA.begin();
    while (modAndIdxIter != arModAndIdxA.end()) {
        BSTTuple<const BGSMod::Attachment::Mod *, unsigned char> &rmodAndIdx = *modAndIdxIter;
        if (rmodAndIdx.First) {
            const unsigned int originalModFormID = rmodAndIdx.First->GetFormID();
            unsigned int swapIdx = Find(arModSwapA, originalModFormID, 0, [](const BSTTuple<unsigned int, unsigned int> &arModSwap, unsigned int auiFormID) {
                return auiFormID == arModSwap.First;
            });
            if (swapIdx != 0xFFFFFFFF) {
                foundOldMods = true;
                BGSMod::Attachment::Mod *preplacementMod = static_cast<BGSMod::Attachment::Mod *>(TESForm::GetFormByNumericID(arModSwapA[swapIdx].Second));
                pobjectInstanceExtra->RemoveMod(rmodAndIdx.First, rmodAndIdx.Second);
                DetachMod3d(arRobot.Get3D(), pobjectInstanceExtra, rmodAndIdx);
                if (preplacementMod) {
                    unsigned char assignedIndex = rmodAndIdx.Second;
                    AssignedModToIndexMap.GetAt(preplacementMod->GetFormID(), assignedIndex);
                    rmodAndIdx.First = preplacementMod;
                    rmodAndIdx.Second = assignedIndex;
                    pobjectInstanceExtra->AddMod(*preplacementMod, assignedIndex, 1, false);
                    // One mod can be replaced by several.
                    for (unsigned int additionalModIdx = swapIdx + 1;
                         additionalModIdx < arModSwapA.QSize() && arModSwapA[additionalModIdx].First == originalModFormID; additionalModIdx++) {
                        BGSMod::Attachment::Mod *padditionalMod = static_cast<BGSMod::Attachment::Mod *>(TESForm::GetFormByNumericID(arModSwapA[additionalModIdx].Second));
                        if (padditionalMod) {
                            unsigned char additionalAssignedIndex = rmodAndIdx.Second;
                            AssignedModToIndexMap.GetAt(padditionalMod->GetFormID(), additionalAssignedIndex);
                            BSTTuple<const BGSMod::Attachment::Mod *, unsigned char> additionalMod(padditionalMod, additionalAssignedIndex);
                            pobjectInstanceExtra->AddMod(*padditionalMod, additionalAssignedIndex, 1, false);
                            ++modAndIdxIter;
                            modAndIdxIter = arModAndIdxA.Insert(modAndIdxIter, additionalMod);
                        }
                    }
                } else {
                    modAndIdxIter = arModAndIdxA.RRemoveAt(modAndIdxIter);
                }
            }
        }
        ++modAndIdxIter;
    }
    if (foundOldMods) {
        RemoveInstanceDataEffects(arRobot);
        arRobot.Set3DUpdateFlag(static_cast<RESET_3D_FLAGS>(RESET_MODEL | RESET_SKIN | RESET_SCALE | RESET_SKELETON));
    }
    return foundOldMods;
}

void BuildModTree() {
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > sprobot(QBuildRobot());
    BGSObjectInstanceExtra *pobjectInstanceExtra = static_cast<BGSObjectInstanceExtra *>(sprobot->QExtra().GetExtraData(EXTRA_OBJECTINSTANCE));
    if (!pModRootNode && pobjectInstanceExtra) {
        BSScrapArray<BSTTuple<const BGSMod::Attachment::Mod *, unsigned char> > modAndIdxA;
        pobjectInstanceExtra->ForEachAttachmentAndIndex([&](const BGSMod::Attachment::Mod &arMod, unsigned char ucIdx) -> BSContainer::ForEachResult {
            BSTTuple<const BGSMod::Attachment::Mod *, unsigned char> modAndIdx(&arMod, ucIdx);
            modAndIdxA.Add(modAndIdx);
            return BSContainer::Continue;
        }, false);

        bool swapRace = false;
        if (RobotWorkBench_Codsworth.QForm() && RobotWorkBench_Codsworth.QForm() == sprobot->GetObjectReference())
            swapRace = SwapMods(*sprobot, modAndIdxA, CodsworthReplacementA);
        else if (RobotWorkBench_Curie.QForm() && RobotWorkBench_Curie.QForm() == sprobot->QExtra().GetLevCreaOriginalBase())
            swapRace = SwapMods(*sprobot, modAndIdxA, CurieReplacementA);
        for (int i = modAndIdxA.QSize() - 1; i >= 0; i--) {
            if (modAndIdxA[i].First && modAndIdxA[i].First->QModCollection()) {
                pobjectInstanceExtra->RemoveMod(modAndIdxA[i].First, modAndIdxA[i].Second);
                modAndIdxA.Remove(i);
            }
        }
        pModRootNode = ModTreeNode::BuildModTree(modAndIdxA);
        if (pModRootNode)
            ModTreeNode::AddNodesFor3DConnectPoints(*pModRootNode, sprobot->Get3D());
        UpdateSelectionExcludedMods();
        if (swapRace) {
            SwapRace(*sprobot);
            Actor *pactor = sprobot->IsActor();
            if (pactor) {
                UpdateActorModEffects(*pactor);
                pactor->CastPermanentMagic(true, true);
            }
        }
    }
}

ModTreeNode *FindModTreeNode(ModTreeNode &arNode, const BGSKeyword *apKeyword, const unsigned char ucIdx) {
    ModTreeNode *pfound = nullptr;
    if ((arNode.QIndex() == ucIdx || ucIdx == 0xFF) && arNode.QKeyword() == apKeyword)
        return &arNode;
    for (unsigned int ui = 0; ui < arNode.QChildrenA().QSize() && !pfound; ui++) {
        if (arNode.QChildrenA()[ui])
            pfound = FindModTreeNode(*arNode.QChildrenA()[ui], apKeyword, ucIdx);
    }
    return pfound;
}

ModTreeNode *FindModTreeNode(ModTreeNode &arNode, const BGSMod::Attachment::Mod *apMod, const unsigned char ucIdx) {
    ModTreeNode *pfound = nullptr;
    if (arNode.QIndex() == ucIdx && Find(arNode.QAvailableModA(), apMod) != 0xFFFFFFFF)
        return &arNode;
    for (unsigned int ui = 0; ui < arNode.QChildrenA().QSize() && !pfound; ui++) {
        BSASSERT(1388, arNode.QChildrenA()[ui], "Null mod tree node found in child array.");
        if (arNode.QChildrenA()[ui])
            pfound = FindModTreeNode(*arNode.QChildrenA()[ui], apMod, ucIdx);
    }
    return pfound;
}

InputHandler::InputHandler() : fTimeDelta(0.0f), bMouseRotation(false) {}

InputHandler::~InputHandler() {}

SettingT<INISettingCollection> fBuildABotMouseRotationScalar("fBuildABotMouseRotationScalar:Interface", 0.1f);

bool HasModsWithRecipes(const BSTArray<const BGSMod::Attachment::Mod *> &arModA) {
    bool hasRecipes = false;
    for (unsigned int ui = 0; ui < arModA.QSize() && !hasRecipes; ++ui)
        hasRecipes = arModA[ui] && BGSConstructibleObject::FindRecipe(arModA[ui]);
    return hasRecipes;
}

}  // namespace BuildABot

namespace BuildABot { namespace VATSHighlightUtils {

void SetHightlightedAvObject(NiAVObject *apObject) {
    VatsEffectControl::Enable(false, false);
    VatsEffectControl::AddTarget(BSTSmartPointer<VatsEffectTarget>(new VatsEffectTarget(apObject)));
}

void ClearHighlightedMod() {
    VatsEffectControl::ClearTargets();
    VatsEffectControl::Disable(true);
    FadedGeometrySet.ForEach([](BSGeometry *apGeom) -> BSContainer::ForEachResult {
        BSShaderUtil::SetMaterialAlpha(apGeom, 1.0f, false);
        return BSContainer::Continue;
    });
    FadedGeometrySet.Clear();
}

bool UpdateGeometry(const BGSMod::Attachment::Mod *apSelectedMod, const unsigned char ucModIndex) {
    bool geometryHighlighted = false;
    ClearHighlightedMod();
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > sprobot(QBuildRobot());
    BGSObjectInstanceExtra *pobjectInstanceExtra = static_cast<BGSObjectInstanceExtra *>(sprobot->QExtra().GetExtraData(EXTRA_OBJECTINSTANCE));
    BSTObjectArena<BSTTuple<const BGSMod::Attachment::Mod *, unsigned char>, BSTObjectArenaScrapAlloc, 32> selectionExcludedMods;
    if (SelectionExcludedMods.QSize() > 0) {
        BSScrapArray<BSTTuple<const BGSMod::Attachment::Mod *, unsigned char> > currentModsAndIndx(20);
        CollectModsUnderNode(*pModRootNode, currentModsAndIndx);
        SelectionExcludedMods.ForEach([&](const BGSMod::Attachment::Mod *apExludedMod) -> BSContainer::ForEachResult {
            currentModsAndIndx.ForEach([&](const BSTTuple<const BGSMod::Attachment::Mod *, unsigned char> &arModAndIdx) -> BSContainer::ForEachResult {
                if (arModAndIdx.First == apExludedMod) {
                    ModTreeNode *pmodEntry = FindModTreeNode(*pModRootNode, arModAndIdx.First, arModAndIdx.Second);
                    if (pmodEntry) {
                        BSScrapArray<BSTTuple<const BGSMod::Attachment::Mod *, unsigned char> > childrenOfExcludedModA(20);
                        CollectModsUnderNode(*pmodEntry, childrenOfExcludedModA);
                        childrenOfExcludedModA.ForEach([&](const BSTTuple<const BGSMod::Attachment::Mod *, unsigned char> &arChild) -> BSContainer::ForEachResult {
                            selectionExcludedMods.Add(arChild);
                            return BSContainer::Continue;
                        });
                    }
                }
                return BSContainer::Continue;
            });
            return BSContainer::Continue;
        });
    }

    BSVisit::TraverseScenegraphGeometries(sprobot->Get3D(), [apSelectedMod, ucModIndex, pobjectInstanceExtra, &geometryHighlighted,
                                                             &selectionExcludedMods](BSGeometry *apGeom) -> BSVisit::BSVisitControl {
        const BSConnectPoint::ChildOrigin *pchildOrg = BSConnectPoint::ChildOrigin::Find(apGeom);
        if (pchildOrg) {
            const BGSMod::Attachment::Mod *pgeomMod = pobjectInstanceExtra->GetModFromID(pchildOrg->QID());
            if (apSelectedMod == pgeomMod && ucModIndex == pchildOrg->QIndex()) {
                geometryHighlighted = true;
                SetHightlightedAvObject(apGeom);
            } else {
                BSTTuple<const BGSMod::Attachment::Mod *, unsigned char> modAndIdx(pgeomMod, pchildOrg->QIndex());
                if (Find(selectionExcludedMods, modAndIdx) != 0xFFFFFFFF) {
                    BSShaderUtil::SetMaterialAlpha(apGeom, fCurrentRemoveFade, false);
                    FadedGeometrySet.AddElement(NiPointer<BSGeometry>(apGeom));
                }
            }
        }
        return BSVisit::Continue;
    });
    return geometryHighlighted;
}

}}  // namespace BuildABot::VATSHighlightUtils

namespace BuildABot {

void ShowOriginalMods() {}

void BuildMod(bool aGiveLooseModsToPlayer) {
    bModSlotListDirty = true;
    pPreviousMod = nullptr;
    PreviousModSet = false;
    spOriginalInstanceData = nullptr;
    OriginalHealth = 0.0f;
    OriginalCarryWeight = 0.0f;
    ModAndIdxRemovedFromCurrentNodeA.Clear(true);
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > sprobot(QBuildRobot());
    if (sprobot) {
        Actor *probotAct = sprobot->IsActor();
        if (probotAct) {
            OriginalHealth = probotAct->GetActorValue(ActorValue::QHEALTH());
            OriginalCarryWeight = probotAct->GetMaxCarryWeight();
        }
        BGSObjectInstanceExtra *pobjectInstanceExtra = static_cast<BGSObjectInstanceExtra *>(sprobot->QExtra().GetExtraData(EXTRA_OBJECTINSTANCE));
        if (SelectionExcludedMods.QSize() > 0 && pModRootNode) {
            BSScrapArray<BSTTuple<const BGSMod::Attachment::Mod *, unsigned char> > currentModsAndIndx(20);
            CollectModsUnderNode(*pModRootNode, currentModsAndIndx);
            currentModsAndIndx.ForEach([&](const BSTTuple<const BGSMod::Attachment::Mod *, unsigned char> &arModAndIdx) -> BSContainer::ForEachResult {
                const bool excluded = SelectionExcludedMods.GetIsElement(arModAndIdx.First);
                if (excluded) {
                    ModTreeNode *pmodEntry = FindModTreeNode(*pModRootNode, arModAndIdx.First, arModAndIdx.Second);
                    if (pmodEntry) {
                        BSScrapArray<BSTTuple<const BGSMod::Attachment::Mod *, unsigned char> > modAndIdxForRemovalA(20);
                        CollectModsUnderNode(*pmodEntry, modAndIdxForRemovalA);
                        for (const BSTTuple<const BGSMod::Attachment::Mod *, unsigned char> &entry : modAndIdxForRemovalA) {
                            DetachMod3d(sprobot->Get3D(), pobjectInstanceExtra, entry);
                            if (entry.First)
                                pobjectInstanceExtra->RemoveMod(entry.First, entry.Second);
                        }
                        pmodEntry->SetSelectedMod(nullptr);
                    }
                }
                return BSContainer::Continue;
            });
        }

        if (aGiveLooseModsToPlayer && pOriginalObjectInstanceExtra) {
            pOriginalObjectInstanceExtra->ForEachAttachmentIndexAndRank([&](const BGSMod::Attachment::Mod &arMod, const unsigned char aIndex,
                                                                            const unsigned char aRank) -> BSContainer::ForEachResult {
                bool found = false;
                TESObjectMISC *plooseMod = arMod.GetLooseMod();
                if (plooseMod && !arMod.HasFilterKeyword(static_cast<BGSKeyword *>(BGSDefaultObjectManager::GetDefaultObject(DO_CRAFTING_NULL_MOD)))) {
                    pobjectInstanceExtra->ForEachAttachmentIndexAndRank([&](const BGSMod::Attachment::Mod &arNewItemMod, const unsigned char aNewItemIdx,
                                                                            const unsigned char) -> BSContainer::ForEachResult {
                        if (&arNewItemMod == &arMod && aNewItemIdx == aIndex)
                            found = true;
                        return found ? BSContainer::Stop : BSContainer::Continue;
                    }, false);
                    if (!found) {
                        BSTSmartPointer<ExtraDataList> spextra;
                        spextra = new ExtraDataList;
                        spextra->SetModRank(aRank);
                        pPlayer->AddInventoryItem(plooseMod, spextra, 1, nullptr, nullptr, nullptr);
                    }
                }
                return BSContainer::Continue;
            }, false);
        }
    }
    delete pOriginalObjectInstanceExtra;
    pOriginalObjectInstanceExtra = nullptr;
}

bool QModPreviewQueued() {
    return QueuedPreviewMod;
}

void UpdateSelectionExcludedMods() {
    if (pModRootNode) {
        SelectionExcludedMods.Clear();
        SelectionDirectionalExcludedMods.Clear();
        BSScrapArray<BSTTuple<const BGSMod::Attachment::Mod *, unsigned char> > currentModsAndIndx(20);
        CollectModsUnderNode(*pModRootNode, currentModsAndIndx);
        BSTScrapSet<unsigned int> currentMods;
        currentModsAndIndx.ForEach([&](const BSTTuple<const BGSMod::Attachment::Mod *, unsigned char> &arModAndIdx) -> BSContainer::ForEachResult {
            if (arModAndIdx.First)
                currentMods.AddElement(arModAndIdx.First->GetFormID());
            return BSContainer::Continue;
        });
        ModExclusionA.ForEach([&](const BSTTuple<unsigned int, unsigned int> &arModExlusion) -> BSContainer::ForEachResult {
            if (currentMods.GetIsElement(arModExlusion.First)) {
                const BGSMod::Attachment::Mod *premovalMod = static_cast<const BGSMod::Attachment::Mod *>(TESForm::GetFormByNumericID(arModExlusion.Second));
                if (premovalMod) {
                    if (currentMods.GetIsElement(arModExlusion.Second))
                        SelectionExcludedMods.AddElement(premovalMod);
                    if (Find(DirectionalExclusionA, arModExlusion) != 0xFFFFFFFF)
                        SelectionDirectionalExcludedMods.AddElement(premovalMod);
                }
            }
            return BSContainer::Continue;
        });
    }
}

void RevertMod() {
    QueuePreviewMod(0, 0);
    QueueRevertMod = true;
}

bool DoesEquipWeaponHaveOrderHint(const Actor &arRobot) {
    bool hasEquippedWeapWithHint = false;
    if (arRobot.GetCurrentAIProcess()) {
        arRobot.GetCurrentAIProcess()->ForEachEquippedItem([&](const EquippedItem &arEquippedItem) -> BSContainer::ForEachResult {
            if (arEquippedItem.QEquipSlot() && arEquippedItem.QEquipSlot()->QItemSlot()) {
                const BGSKeywordForm *pkeydata = BGSKeywordForm::GetFormAsKeywordForm(arEquippedItem.QItem().QObject());
                const IKeywordFormBase *pkeywordBase = pkeydata ? pkeydata->GetInstanceKeywordData(arEquippedItem.QItem().QInstanceData()) : nullptr;
                if (pkeywordBase) {
                    EquipWeapFirstKeywords.ForEach([&](const BGSKeyword *apKeyword) -> BSContainer::ForEachResult {
                        hasEquippedWeapWithHint = pkeywordBase->HasKeyword(apKeyword, nullptr);
                        return hasEquippedWeapWithHint ? BSContainer::Stop : BSContainer::Continue;
                    });
                }
            }
            return BSContainer::Continue;
        });
    }
    return hasEquippedWeapWithHint;
}

void RemoveInstanceDataEffects(TESObjectREFR &arRobot) {
    const TESNPC::InstanceData *pinstdata = static_cast<const TESNPC::InstanceData *>(arRobot.GetInstanceData());
    if (pinstdata) {
        BSTArray<EnchantmentItem *> *penchantments = pinstdata->GetEnchantmentArray();
        Actor *pactor = arRobot.IsActor();
        if (penchantments && pactor) {
            penchantments->ForEach([&](EnchantmentItem *apEnch) -> BSContainer::ForEachResult {
                pactor->Dispel(apEnch, BSPointerHandle<Actor>(BSUntypedPointerHandle<21, 5>::hNull), nullptr);
                return BSContainer::Continue;
            });
        }
        if (pinstdata->pForcedInventory) {
            pinstdata->pForcedInventory->ForEach([&](TESBoundObject *apObj) -> BSContainer::ForEachResult {
                if (apObj) {
                    if (apObj->GetFormType() == LVLI_ID) {
                        arRobot.RemoveAllFromLeveledItem(apObj);
                    } else {
                        if (apObj->GetFormType() == WEAP_ID) {
                            const BGSInventoryItem *pweapitem = arRobot.GetInventoryItem(apObj);
                            const TESObjectWEAP::InstanceData *pweapinstdata =
                                pweapitem ? static_cast<const TESObjectWEAP::InstanceData *>(pweapitem->GetInstanceData(0)) : nullptr;
                            arRobot.RemoveAllFromLeveledItem(static_cast<TESObjectWEAP *>(apObj)->QAddAmmoList(pweapinstdata));
                        }
                        TESObjectREFR::RemoveItemData removeData(apObj, 1, IRR_NONE, 0xFFFFFFFF, nullptr, nullptr, nullptr);
                        arRobot.RemoveItem(removeData);
                    }
                }
                return BSContainer::Continue;
            });
        }
    }
}

void UpdateActorModEffects(Actor &arRobot) {
    const bool hadWeapOrderHint = DoesEquipWeaponHaveOrderHint(arRobot);
    RemoveInstanceDataEffects(arRobot);
    arRobot.QExtra().RemoveExtra(EXTRA_INSTANCE_DATA);
    arRobot.QExtra().CreateInstanceData(arRobot.GetObjectReference(), true);
    arRobot.InitLeveledItems();
    const TESNPC::InstanceData *pinstdata = static_cast<const TESNPC::InstanceData *>(arRobot.GetInstanceData());
    const BSTArray<TESBoundObject *> *pforcedA = pinstdata ? pinstdata->pForcedInventory : nullptr;
    if (pforcedA) {
        // The weapons whose keywords ask for it are equipped first.
        BSScrapArray<TESBoundObject *> forcedInvItemA;
        pforcedA->ForEach([&](TESBoundObject *apObj) -> BSContainer::ForEachResult {
            if (apObj && TESContainer::ContainerCanHoldForm(apObj)) {
                bool added = false;
                if (apObj->GetFormType() == WEAP_ID) {
                    EquipWeapFirstKeywords.ForEach([&](const BGSKeyword *apKeyword) -> BSContainer::ForEachResult {
                        if (static_cast<TESObjectWEAP *>(apObj)->HasKeyword(apKeyword, nullptr)) {
                            forcedInvItemA.Insert(0u, apObj);
                            added = true;
                        }
                        return added ? BSContainer::Stop : BSContainer::Continue;
                    });
                }
                if (!added)
                    forcedInvItemA.Add(apObj);
            }
            return BSContainer::Continue;
        });
        forcedInvItemA.ForEach([&](TESBoundObject *apObj) -> BSContainer::ForEachResult {
            ActorEquipManager::QInstance().EquipObject(&arRobot, apObj, 0, 1, nullptr, false, false, false, true, false);
            return BSContainer::Continue;
        });
        if (hadWeapOrderHint != DoesEquipWeaponHaveOrderHint(arRobot)) {
            bQueueAnimInit = true;
            AnimLoadFormBuffer.DeleteBuffer();
            AnimLoadFormBuffer.Reset();
            InitializedAnimation = false;
        }
    }
}

}  // namespace BuildABot
