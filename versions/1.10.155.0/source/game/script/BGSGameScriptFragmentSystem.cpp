#include "bscore/bsautolock.h"
#include "bscore/bsspinlock.h"
#include "bscore/memorycontexttracker.h"
#include "bsscript/bsscriptboundscript.h"
#include "game/script/bgsgamescriptfragmentsystem.h"

#undef BS_FILE
#define BS_FILE "Script\\BGSGameScriptFragmentSystem.cpp"

namespace GameScript {

void FragmentSystem::SetQuestFragment(unsigned int auiQuestFormID, unsigned int auiStageID, unsigned int auiItemID,
                                      const BSFixedString &asObjectName, const BSFixedString &asFunctionName) {
    AutoMemContext tempMemContext(MC_VM_BINDING, true, BS_FILE, 26);
    BSAutoLock<BSSpinLock> kLock(kQuestFragmentSpinLock);
    BSTSmartPointer<QuestFragments> kQuest;
    GetOrCreateQuestFragments(auiQuestFormID, kQuest);
    BSTSmartPointer<QuestStageFragments> kStage;
    if (!kQuest->kStageFragments.GetAt(auiStageID, kStage) || !kStage) {
        kStage = BSTSmartPointer<QuestStageFragments>(new QuestStageFragments);
        kQuest->kStageFragments.SetAt(auiStageID, kStage);
    }
    BSTSmartPointer<Fragment> kFragment(new Fragment(asObjectName, asFunctionName));
    kStage->kItemFragments.SetAt(auiItemID, kFragment);
}

bool FragmentSystem::GetQuestFragment(unsigned int auiQuestFormID, unsigned int auiStageID, unsigned int auiItemID,
                                      BSFixedString &arsObjectName, BSFixedString &arsFunctionName) const {
    BSAutoLock<BSSpinLock> kLock(kQuestFragmentSpinLock);
    BSTSmartPointer<QuestFragments> kQuest;
    bool bFound = kQuestFragments.GetAt(auiQuestFormID, kQuest) && kQuest;
    BSTSmartPointer<QuestStageFragments> kStage;
    bFound = bFound && kQuest->kStageFragments.GetAt(auiStageID, kStage) && kStage;
    BSTSmartPointer<Fragment> kFragment;
    bFound = bFound && kStage->kItemFragments.GetAt(auiItemID, kFragment) && kFragment;
    arsObjectName = bFound ? kFragment->QObjectName() : BSFixedString::QEmptyString();
    arsFunctionName = bFound ? kFragment->QFunctionName() : BSFixedString::QEmptyString();
    return bFound;
}

void FragmentSystem::SetTopicInfoBeginFragment(unsigned int auiTopicInfoFormID, const BSFixedString &asObjectName,
                                               const BSFixedString &asFunctionName) {
    AutoMemContext tempMemContext(MC_VM_BINDING, true, BS_FILE, 72);
    BSAutoLock<BSSpinLock> kLock(kTopicInfoFragmentSpinLock);
    BSTSmartPointer<BeginEndFragments> pFragments;
    GetOrCreateTopicInfoFragments(auiTopicInfoFormID, pFragments);
    pFragments->pBeginFragment = new Fragment(asObjectName, asFunctionName);
}

void FragmentSystem::SetTopicInfoEndFragment(unsigned int auiTopicInfoFormID, const BSFixedString &asObjectName,
                                             const BSFixedString &asFunctionName) {
    AutoMemContext tempMemContext(MC_VM_BINDING, true, BS_FILE, 85);
    BSAutoLock<BSSpinLock> kLock(kTopicInfoFragmentSpinLock);
    BSTSmartPointer<BeginEndFragments> pFragments;
    GetOrCreateTopicInfoFragments(auiTopicInfoFormID, pFragments);
    pFragments->pEndFragment = new Fragment(asObjectName, asFunctionName);
}

bool FragmentSystem::GetTopicInfoBeginFragment(unsigned int auiTopicInfoFormID, BSFixedString &arsObjectName,
                                               BSFixedString &arsFunctionName) const {
    BSAutoLock<BSSpinLock> kLock(kTopicInfoFragmentSpinLock);
    BSTSmartPointer<BeginEndFragments> pFragments;
    bool bFound = kTopicInfoFragments.GetAt(auiTopicInfoFormID, pFragments) && pFragments && pFragments->pBeginFragment;
    arsObjectName = bFound ? pFragments->pBeginFragment->QObjectName() : BSFixedString::QEmptyString();
    arsFunctionName = bFound ? pFragments->pBeginFragment->QFunctionName() : BSFixedString::QEmptyString();
    return bFound;
}

bool FragmentSystem::GetTopicInfoEndFragment(unsigned int auiTopicInfoFormID, BSFixedString &arsObjectName,
                                             BSFixedString &arsFunctionName) const {
    BSAutoLock<BSSpinLock> kLock(kTopicInfoFragmentSpinLock);
    BSTSmartPointer<BeginEndFragments> pFragments;
    bool bFound = kTopicInfoFragments.GetAt(auiTopicInfoFormID, pFragments) && pFragments && pFragments->pEndFragment;
    arsObjectName = bFound ? pFragments->pEndFragment->QObjectName() : BSFixedString::QEmptyString();
    arsFunctionName = bFound ? pFragments->pEndFragment->QFunctionName() : BSFixedString::QEmptyString();
    return bFound;
}

void FragmentSystem::SetSceneBeginFragment(unsigned int auiSceneFormID, const BSFixedString &asObjectName, const BSFixedString &asFunctionName) {
    AutoMemContext tempMemContext(MC_VM_BINDING, true, BS_FILE, 132);
    BSAutoLock<BSSpinLock> kLock(kSceneFragmentSpinLock);
    BSTSmartPointer<SceneFragments> pFragments;
    GetOrCreateSceneFragments(auiSceneFormID, pFragments);
    pFragments->pBeginFragment = new Fragment(asObjectName, asFunctionName);
}

void FragmentSystem::SetSceneEndFragment(unsigned int auiSceneFormID, const BSFixedString &asObjectName, const BSFixedString &asFunctionName) {
    AutoMemContext tempMemContext(MC_VM_BINDING, true, BS_FILE, 145);
    BSAutoLock<BSSpinLock> kLock(kSceneFragmentSpinLock);
    BSTSmartPointer<SceneFragments> pFragments;
    GetOrCreateSceneFragments(auiSceneFormID, pFragments);
    pFragments->pEndFragment = new Fragment(asObjectName, asFunctionName);
}

void FragmentSystem::SetSceneActionFragment(unsigned int auiSceneFormID, unsigned int auiActionID, const BSFixedString &asObjectName,
                                            const BSFixedString &asFunctionName) {
    AutoMemContext tempMemContext(MC_VM_BINDING, true, BS_FILE, 160);
    BSAutoLock<BSSpinLock> kLock(kSceneFragmentSpinLock);
    BSTSmartPointer<SceneFragments> pFragments;
    GetOrCreateSceneFragments(auiSceneFormID, pFragments);
    pFragments->kActionFragments.SetAt(auiActionID, new Fragment(asObjectName, asFunctionName));
}

void FragmentSystem::SetScenePhaseBeginFragment(unsigned int auiSceneFormID, unsigned int auiPhaseIndex, const BSFixedString &asObjectName,
                                                const BSFixedString &asFunctionName) {
    AutoMemContext tempMemContext(MC_VM_BINDING, true, BS_FILE, 175);
    BSAutoLock<BSSpinLock> kLock(kSceneFragmentSpinLock);
    BSTSmartPointer<SceneFragments> pFragments;
    GetOrCreateSceneFragments(auiSceneFormID, pFragments);
    BSTSmartPointer<BeginEndFragments> pBeginEndFragments;
    if (!pFragments->kPhaseFragments.GetAt(auiPhaseIndex, pBeginEndFragments) || !pBeginEndFragments) {
        pBeginEndFragments = BSTSmartPointer<BeginEndFragments>(new BeginEndFragments);
        pFragments->kPhaseFragments.SetAt(auiPhaseIndex, pBeginEndFragments);
    }
    pBeginEndFragments->pBeginFragment = new Fragment(asObjectName, asFunctionName);
}

void FragmentSystem::SetScenePhaseEndFragment(unsigned int auiSceneFormID, unsigned int auiPhaseIndex, const BSFixedString &asObjectName,
                                              const BSFixedString &asFunctionName) {
    AutoMemContext tempMemContext(MC_VM_BINDING, true, BS_FILE, 196);
    BSAutoLock<BSSpinLock> kLock(kSceneFragmentSpinLock);
    BSTSmartPointer<SceneFragments> pFragments;
    GetOrCreateSceneFragments(auiSceneFormID, pFragments);
    BSTSmartPointer<BeginEndFragments> pBeginEndFragments;
    if (!pFragments->kPhaseFragments.GetAt(auiPhaseIndex, pBeginEndFragments) || !pBeginEndFragments) {
        pBeginEndFragments = BSTSmartPointer<BeginEndFragments>(new BeginEndFragments);
        pFragments->kPhaseFragments.SetAt(auiPhaseIndex, pBeginEndFragments);
    }
    pBeginEndFragments->pEndFragment = new Fragment(asObjectName, asFunctionName);
}

bool FragmentSystem::GetSceneBeginFragment(unsigned int auiSceneFormID, BSFixedString &arsObjectName, BSFixedString &arsFunctionName) const {
    BSAutoLock<BSSpinLock> kLock(kSceneFragmentSpinLock);
    BSTSmartPointer<SceneFragments> pFragments;
    bool bFound = kSceneFragments.GetAt(auiSceneFormID, pFragments) && pFragments && pFragments->pBeginFragment;
    arsObjectName = bFound ? pFragments->pBeginFragment->QObjectName() : BSFixedString::QEmptyString();
    arsFunctionName = bFound ? pFragments->pBeginFragment->QFunctionName() : BSFixedString::QEmptyString();
    return bFound;
}

bool FragmentSystem::GetSceneEndFragment(unsigned int auiSceneFormID, BSFixedString &arsObjectName, BSFixedString &arsFunctionName) const {
    BSAutoLock<BSSpinLock> kLock(kSceneFragmentSpinLock);
    BSTSmartPointer<SceneFragments> pFragments;
    bool bFound = kSceneFragments.GetAt(auiSceneFormID, pFragments) && pFragments && pFragments->pEndFragment;
    arsObjectName = bFound ? pFragments->pEndFragment->QObjectName() : BSFixedString::QEmptyString();
    arsFunctionName = bFound ? pFragments->pEndFragment->QFunctionName() : BSFixedString::QEmptyString();
    return bFound;
}

bool FragmentSystem::GetSceneActionFragment(unsigned int auiSceneFormID, unsigned int auiActionID, BSFixedString &arsObjectName,
                                            BSFixedString &arsFunctionName) const {
    BSAutoLock<BSSpinLock> kLock(kSceneFragmentSpinLock);
    BSTSmartPointer<SceneFragments> pFragments;
    bool bFound = kSceneFragments.GetAt(auiSceneFormID, pFragments) && pFragments;
    BSTSmartPointer<Fragment> pFragment;
    bFound = bFound && pFragments->kActionFragments.GetAt(auiActionID, pFragment) && pFragment;
    arsObjectName = bFound ? pFragment->QObjectName() : BSFixedString::QEmptyString();
    arsFunctionName = bFound ? pFragment->QFunctionName() : BSFixedString::QEmptyString();
    return bFound;
}

bool FragmentSystem::GetScenePhaseBeginFragment(unsigned int auiSceneFormID, unsigned int auiPhaseIndex, BSFixedString &arsObjectName,
                                                BSFixedString &arsFunctionName) const {
    BSAutoLock<BSSpinLock> kLock(kSceneFragmentSpinLock);
    BSTSmartPointer<SceneFragments> pFragments;
    bool bFound = kSceneFragments.GetAt(auiSceneFormID, pFragments) && pFragments;
    BSTSmartPointer<BeginEndFragments> pBeginEndFragment;
    bFound = bFound && pFragments->kPhaseFragments.GetAt(auiPhaseIndex, pBeginEndFragment) && pBeginEndFragment &&
             pBeginEndFragment->pBeginFragment;
    arsObjectName = bFound ? pBeginEndFragment->pBeginFragment->QObjectName() : BSFixedString::QEmptyString();
    arsFunctionName = bFound ? pBeginEndFragment->pBeginFragment->QFunctionName() : BSFixedString::QEmptyString();
    return bFound;
}

bool FragmentSystem::GetScenePhaseEndFragment(unsigned int auiSceneFormID, unsigned int auiPhaseIndex, BSFixedString &arsObjectName,
                                              BSFixedString &arsFunctionName) const {
    BSAutoLock<BSSpinLock> kLock(kSceneFragmentSpinLock);
    BSTSmartPointer<SceneFragments> pFragments;
    bool bFound = kSceneFragments.GetAt(auiSceneFormID, pFragments) && pFragments;
    BSTSmartPointer<BeginEndFragments> pBeginEndFragment;
    bFound = bFound && pFragments->kPhaseFragments.GetAt(auiPhaseIndex, pBeginEndFragment) && pBeginEndFragment &&
             pBeginEndFragment->pEndFragment;
    arsObjectName = bFound ? pBeginEndFragment->pEndFragment->QObjectName() : BSFixedString::QEmptyString();
    arsFunctionName = bFound ? pBeginEndFragment->pEndFragment->QFunctionName() : BSFixedString::QEmptyString();
    return bFound;
}

void FragmentSystem::SetPackageBeginFragment(unsigned int auiPackageFormID, const BSFixedString &asObjectName,
                                             const BSFixedString &asFunctionName) {
    AutoMemContext tempMemContext(MC_VM_BINDING, true, BS_FILE, 314);
    BSAutoLock<BSSpinLock> kLock(kPackageFragmentSpinLock);
    BSTSmartPointer<PackageFragments> pFragments;
    GetOrCreatePackageFragments(auiPackageFormID, pFragments);
    pFragments->pBeginFragment = new Fragment(asObjectName, asFunctionName);
}

void FragmentSystem::SetPackageEndFragment(unsigned int auiPackageFormID, const BSFixedString &asObjectName,
                                           const BSFixedString &asFunctionName) {
    AutoMemContext tempMemContext(MC_VM_BINDING, true, BS_FILE, 327);
    BSAutoLock<BSSpinLock> kLock(kPackageFragmentSpinLock);
    BSTSmartPointer<PackageFragments> pFragments;
    GetOrCreatePackageFragments(auiPackageFormID, pFragments);
    pFragments->pEndFragment = new Fragment(asObjectName, asFunctionName);
}

void FragmentSystem::SetPackageChangeFragment(unsigned int auiPackageFormID, const BSFixedString &asObjectName,
                                              const BSFixedString &asFunctionName) {
    AutoMemContext tempMemContext(MC_VM_BINDING, true, BS_FILE, 340);
    BSAutoLock<BSSpinLock> kLock(kPackageFragmentSpinLock);
    BSTSmartPointer<PackageFragments> pFragments;
    GetOrCreatePackageFragments(auiPackageFormID, pFragments);
    pFragments->pChangeFragment = new Fragment(asObjectName, asFunctionName);
}

bool FragmentSystem::GetPackageBeginFragment(unsigned int auiPackageFormID, BSFixedString &arsObjectName, BSFixedString &arsFunctionName) const {
    BSAutoLock<BSSpinLock> kLock(kPackageFragmentSpinLock);
    BSTSmartPointer<PackageFragments> pFragments;
    bool bFound = kPackageFragments.GetAt(auiPackageFormID, pFragments) && pFragments && pFragments->pBeginFragment;
    arsObjectName = bFound ? pFragments->pBeginFragment->QObjectName() : BSFixedString::QEmptyString();
    arsFunctionName = bFound ? pFragments->pBeginFragment->QFunctionName() : BSFixedString::QEmptyString();
    return bFound;
}

bool FragmentSystem::GetPackageEndFragment(unsigned int auiPackageFormID, BSFixedString &arsObjectName, BSFixedString &arsFunctionName) const {
    BSAutoLock<BSSpinLock> kLock(kPackageFragmentSpinLock);
    BSTSmartPointer<PackageFragments> pFragments;
    bool bFound = kPackageFragments.GetAt(auiPackageFormID, pFragments) && pFragments && pFragments->pEndFragment;
    arsObjectName = bFound ? pFragments->pEndFragment->QObjectName() : BSFixedString::QEmptyString();
    arsFunctionName = bFound ? pFragments->pEndFragment->QFunctionName() : BSFixedString::QEmptyString();
    return bFound;
}

bool FragmentSystem::GetPackageChangeFragment(unsigned int auiPackageFormID, BSFixedString &arsObjectName,
                                              BSFixedString &arsFunctionName) const {
    BSAutoLock<BSSpinLock> kLock(kPackageFragmentSpinLock);
    BSTSmartPointer<PackageFragments> pFragments;
    bool bFound = kPackageFragments.GetAt(auiPackageFormID, pFragments) && pFragments && pFragments->pChangeFragment;
    arsObjectName = bFound ? pFragments->pChangeFragment->QObjectName() : BSFixedString::QEmptyString();
    arsFunctionName = bFound ? pFragments->pChangeFragment->QFunctionName() : BSFixedString::QEmptyString();
    return bFound;
}

void FragmentSystem::SetPerkEntryFragment(unsigned int auiPerkFormID, unsigned int auiEntryID, const BSFixedString &asObjectName,
                                          const BSFixedString &asFunctionName) {
    AutoMemContext tempMemContext(MC_VM_BINDING, true, BS_FILE, 406);
    BSAutoLock<BSSpinLock> kLock(kPerkFragmentSpinLock);
    BSTSmartPointer<PerkFragments> pFragments;
    GetOrCreatePerkFragments(auiPerkFormID, pFragments);
    pFragments->kEntryFragments.SetAt(auiEntryID, new Fragment(asObjectName, asFunctionName));
}

bool FragmentSystem::GetPerkEntryFragment(unsigned int auiPerkFormID, unsigned int auiEntryID, BSFixedString &arsObjectName,
                                          BSFixedString &arsFunctionName) const {
    BSAutoLock<BSSpinLock> kLock(kPerkFragmentSpinLock);
    BSTSmartPointer<PerkFragments> pFragments;
    bool bFound = kPerkFragments.GetAt(auiPerkFormID, pFragments) && pFragments;
    BSTSmartPointer<Fragment> pFragment;
    bFound = bFound && pFragments->kEntryFragments.GetAt(auiEntryID, pFragment) && pFragment;
    arsObjectName = bFound ? pFragment->QObjectName() : BSFixedString::QEmptyString();
    arsFunctionName = bFound ? pFragment->QFunctionName() : BSFixedString::QEmptyString();
    return bFound;
}

void FragmentSystem::SetTerminalMenuItemFragment(unsigned int auiTerminalFormID, unsigned int auiMenuItemID,
                                                 const BSFixedString &asObjectName, const BSFixedString &asFunctionName) {
    AutoMemContext tempMemContext(MC_VM_BINDING, true, BS_FILE, 442);
    BSAutoLock<BSSpinLock> kLock(kTerminalFragmentSpinLock);
    BSTSmartPointer<TerminalFragments> pFragments;
    GetOrCreateTerminalFragments(auiTerminalFormID, pFragments);
    pFragments->kMenuItemFragments.SetAt(auiMenuItemID, new Fragment(asObjectName, asFunctionName));
}

bool FragmentSystem::GetTerminalMenuItemFragment(unsigned int auiTerminalFormID, unsigned int auiMenuItemID, BSFixedString &arsObjectName,
                                                 BSFixedString &arsFunctionName) const {
    BSAutoLock<BSSpinLock> kLock(kTerminalFragmentSpinLock);
    BSTSmartPointer<TerminalFragments> pFragments;
    bool bFound = kTerminalFragments.GetAt(auiTerminalFormID, pFragments) && pFragments;
    BSTSmartPointer<Fragment> pFragment;
    bFound = bFound && pFragments->kMenuItemFragments.GetAt(auiMenuItemID, pFragment) && pFragment;
    arsObjectName = bFound ? pFragment->QObjectName() : BSFixedString::QEmptyString();
    arsFunctionName = bFound ? pFragment->QFunctionName() : BSFixedString::QEmptyString();
    return bFound;
}

void FragmentSystem::SetFragmentBoundInfo(unsigned int auiFormID, BSTSmartPointer<BSScript::BoundScript> &akBoundScript) {
    BSAutoLock<BSSpinLock> kLock(kBindInfoSpinLock);
    if (akBoundScript)
        kBoundScripts.SetAt(auiFormID, akBoundScript);
    else
        kBoundScripts.Remove(auiFormID);
}

bool FragmentSystem::GetFragmentBoundInfo(unsigned int auiFormID, BSTSmartPointer<BSScript::BoundScript> &arBoundScript) const {
    BSAutoLock<BSSpinLock> kLock(kBindInfoSpinLock);
    bool bFound = kBoundScripts.GetAt(auiFormID, arBoundScript) && arBoundScript;
    if (!bFound)
        arBoundScript = 0;
    return bFound;
}

void FragmentSystem::ClearFragments(unsigned int auiFormID) {
    kQuestFragmentSpinLock.Lock();
    kQuestFragments.Remove(auiFormID);
    kQuestFragmentSpinLock.Unlock();

    kTopicInfoFragmentSpinLock.Lock();
    kTopicInfoFragments.Remove(auiFormID);
    kTopicInfoFragmentSpinLock.Unlock();

    kSceneFragmentSpinLock.Lock();
    kSceneFragments.Remove(auiFormID);
    kSceneFragmentSpinLock.Unlock();

    kPackageFragmentSpinLock.Lock();
    kPackageFragments.Remove(auiFormID);
    kPackageFragmentSpinLock.Unlock();

    kPerkFragmentSpinLock.Lock();
    kPerkFragments.Remove(auiFormID);
    kPerkFragmentSpinLock.Unlock();

    kTerminalFragmentSpinLock.Lock();
    kTerminalFragments.Remove(auiFormID);
    kTerminalFragmentSpinLock.Unlock();
}

void FragmentSystem::GetOrCreateQuestFragments(unsigned int auiQuestFormID, BSTSmartPointer<QuestFragments> &apFragments) {
    if (!kQuestFragments.GetAt(auiQuestFormID, apFragments) || !apFragments) {
        AutoMemContext tempMemContext(MC_VM_BINDING, true, BS_FILE, 531);
        apFragments = BSTSmartPointer<QuestFragments>(new QuestFragments);
        kQuestFragments.SetAt(auiQuestFormID, apFragments);
    }
}

void FragmentSystem::GetOrCreateTopicInfoFragments(unsigned int auiTopicInfoFormID, BSTSmartPointer<BeginEndFragments> &apFragments) {
    if (!kTopicInfoFragments.GetAt(auiTopicInfoFormID, apFragments) || !apFragments) {
        AutoMemContext tempMemContext(MC_VM_BINDING, true, BS_FILE, 544);
        apFragments = BSTSmartPointer<BeginEndFragments>(new BeginEndFragments);
        kTopicInfoFragments.SetAt(auiTopicInfoFormID, apFragments);
    }
}

void FragmentSystem::GetOrCreateSceneFragments(unsigned int auiSceneFormID, BSTSmartPointer<SceneFragments> &apFragments) {
    if (!kSceneFragments.GetAt(auiSceneFormID, apFragments) || !apFragments) {
        AutoMemContext tempMemContext(MC_VM_BINDING, true, BS_FILE, 557);
        apFragments = BSTSmartPointer<SceneFragments>(new SceneFragments);
        kSceneFragments.SetAt(auiSceneFormID, apFragments);
    }
}

void FragmentSystem::GetOrCreatePackageFragments(unsigned int auiPackageFormID, BSTSmartPointer<PackageFragments> &apFragments) {
    if (!kPackageFragments.GetAt(auiPackageFormID, apFragments) || !apFragments) {
        AutoMemContext tempMemContext(MC_VM_BINDING, true, BS_FILE, 570);
        apFragments = BSTSmartPointer<PackageFragments>(new PackageFragments);
        kPackageFragments.SetAt(auiPackageFormID, apFragments);
    }
}

void FragmentSystem::GetOrCreatePerkFragments(unsigned int auiPerkFormID, BSTSmartPointer<PerkFragments> &apFragments) {
    if (!kPerkFragments.GetAt(auiPerkFormID, apFragments) || !apFragments) {
        AutoMemContext tempMemContext(MC_VM_BINDING, true, BS_FILE, 583);
        apFragments = BSTSmartPointer<PerkFragments>(new PerkFragments);
        kPerkFragments.SetAt(auiPerkFormID, apFragments);
    }
}

void FragmentSystem::GetOrCreateTerminalFragments(unsigned int auiTerminalFormID, BSTSmartPointer<TerminalFragments> &apFragments) {
    if (!kTerminalFragments.GetAt(auiTerminalFormID, apFragments) || !apFragments) {
        AutoMemContext tempMemContext(MC_VM_BINDING, true, BS_FILE, 596);
        apFragments = BSTSmartPointer<TerminalFragments>(new TerminalFragments);
        kTerminalFragments.SetAt(auiTerminalFormID, apFragments);
    }
}

}  // namespace GameScript
