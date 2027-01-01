#include "bscore/bsassert.h"
#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bsmain/bspointerhandle.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bsstorage.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/savegame/bgssaveloadstructs.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "game/savegame/buffers/bgssaveloadbuffer.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "shared/ai/package.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/bgskeywordform.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/character/bgsscene.h"
#include "shared/tesforms/character/bgsscene.local.h"
#include "shared/tesforms/character/bgssceneaction.h"
#include "shared/tesforms/character/bgssceneactionplayerdialogue.h"
#include "shared/tesforms/character/bgssceneactionradio.h"
#include "shared/tesforms/character/bgssceneactionstartscene.h"
#include "shared/tesforms/character/bgsscenephase.h"
#include "shared/tesforms/character/tesquest.h"
#include "shared/tesforms/character/tesqueststage.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/tesforms/world/tesobjectrefr_events.h"

static bool bRandomscenerunning = false;
static float fAnotherRandomSceneTimer = 0.0f;
extern bool bRandomscenerunning;
extern float fAnotherRandomSceneTimer;
extern BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hPlayer;

namespace {

SceneResultsCallBack::SceneResultsCallBack() : uiSceneFormID(0) {}

SceneResultsCallBack::SceneResultsCallBack(unsigned int auiSceneFormID) : uiSceneFormID(auiSceneFormID) {}

bool SceneResultsCallBack::Save(BSStorage &arkStorage) const {
    bool bSave = REFREventCallbacks::IEventCallback::Save(arkStorage);
    BGSNumericIDIndex kNumericIDIndex;
    kNumericIDIndex.SetNumericID(uiSceneFormID);
    return bSave && arkStorage.Write(3, &kNumericIDIndex.cData1) == BSStorageDefs::NONE;
}

const BSFixedString &SceneResultsCallBack::GetType() const {
    return sCallbackTypeC;
}

const BSFixedString SceneResultsCallBack::sCallbackTypeC("SceneResults");

}  // namespace

CalculateActorScenePackageFunctor::CalculateActorScenePackageFunctor(BGSScene *apParentScene) : pParentScene(apParentScene), pActor(0) {}

CalculateDialogueActionPlayerFOVFunctor::CalculateDialogueActionPlayerFOVFunctor(BGSScene *apParentScene) : pParentScene(apParentScene),
                                                                                 fFOV(0.0f) {}

CompleteReferenceCurrentActionFunctor::CompleteReferenceCurrentActionFunctor(BGSScene *apParentScene) : pParentScene(apParentScene),
                                                                             pRef(0) {}

SCENE_QUESTSTAGEDATA::SCENE_QUESTSTAGEDATA() : usBeginStageID(TESQuestStage::usInvalidStageIndexC),
                                           usEndStageID(TESQuestStage::usInvalidStageIndexC) {}

void BGSScene::CopyInheritedPhasesAndActions() {
    if (!m_uFlags.GetBit(BOOL_INHERITED_PHASES) && pTemplateScene) {
        unsigned int uiphaseCount = pTemplateScene->QPhases().QSize();
        for (unsigned int i = 0; i < uiphaseCount; ++i) {
            BGSScenePhase *pphase = pTemplateScene->QPhases()[i];
            if (pphase && pphase->QWalkAwayPhase() && pphase->QInheritPhase()) {
                AddPhase(pphase, 0xFFFFFFFF);
                unsigned int uiphaseIndex = PhasesA.QSize() - 1;
                pTemplateScene->QActions().ForEach([&](BGSSceneAction *apAction) -> BSContainer::ForEachResult {
                    if (apAction->QStartPhase() <= i && i <= apAction->QEndPhase()) {
                        BGSSceneAction *pnewAction = BGSSceneAction::CreateAction(apAction->GetActionType());
                        pnewAction->Copy(apAction);
                        AddAction(pnewAction);
                        pnewAction->SetStartPhase(uiphaseIndex);
                        pnewAction->SetEndPhase(uiphaseIndex);
                    }
                    return BSContainer::Continue;
                });
            }
        }
    }
    SetBit(true, BOOL_INHERITED_PHASES);
}

void BGSScene::ClearData() {
    bool bclearData = !GetTemporary();
    for (BGSScenePhase *pphase : PhasesA) {
        // The phases of the template belong to the template.
        if (!pTemplateScene || (pphase && !pphase->QInheritPhase())) {
            if (bclearData && pphase)
                pphase->ClearData();
            TESDataHandler::QInstance().ForEachFormOfType(SCEN_ID, [=](TESForm *apForm) -> BSContainer::ForEachResult {
                BGSScene *pscene = static_cast<BGSScene *>(apForm);
                if (pscene->pTemplateScene == this)
                    pscene->RemovePhase(pphase);
                return BSContainer::Continue;
            });
            delete pphase;
        }
    }
    PhasesA.Clear(true);

    for (unsigned int i = 0; i < ActionsA.QSize(); ++i) {
        if (bclearData && ActionsA[i])
            ActionsA[i]->ClearData();
        delete ActionsA[i];
    }
    ActionsA.Clear(true);
    ActorsA.Clear(true);
    ActorFlagsA.Clear(true);
    ActorProgressionFlagsA.Clear(true);
    RepeatConditions.ClearAllConditionItems();

    if (bclearData)
        SetQuestStages(TESQuestStage::usInvalidStageIndexC, TESQuestStage::usInvalidStageIndexC);

    BGSKeywordForm *pkeyworddata;
    if (AllKeywordDataMap.GetAt(this, pkeyworddata)) {
        delete pkeyworddata;
        AllKeywordDataMap.Remove(this);
    }
    pTemplateScene = nullptr;
}

void BGSScene::RemovePhase(BGSScenePhase *apPhase) {
    unsigned int ipos = Find(PhasesA, apPhase);
    if (ipos != 0xFFFFFFFF)
        PhasesA.Remove(ipos);
}

BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > BGSScene::GetLastSpeaker() {
    if (iSpeakerID == 0xFFFFFFFE)
        return BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >(hPlayer);
    return pParentQuest->GetAliasedRef(iSpeakerID);
}

BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > BGSScene::GetLastTarget() {
    return hTargetRef;
}

BSContainer::ForEachResult BGSScene::ResetSpeechChallengeInfosFunctor::operator()(BGSSceneAction *apAction) {
    if (apAction->GetActionType() == SAT_PLAYER_DIALOGUE)
        static_cast<BGSSceneActionPlayerDialogue *>(apAction)->ResetSpeechChallengeInfo();
    return BSContainer::Continue;
}

bool BGSScene::IsScenePackageActionActive(TESPackage *apPackage, Actor *apActor) {
    bool bActive = false;
    BGSSceneAction **pLast = 0;
    BGSSceneAction **pFirst = pLast;
    if (ActionsA.QSize())
        pFirst = &ActionsA.GetFirst();
    if (ActionsA.QSize())
        pLast = &(&ActionsA.GetFirst())[ActionsA.QSize()];
    for (BGSSceneAction **ppAction = pFirst; ppAction != pLast; ++ppAction) {
        BGSSceneAction *pAction = *ppAction;
        if (pAction && pAction->QActive()) {
            bActive = pAction->IsPackageActive(this, apPackage, apActor);
            if (bActive)
                break;
        }
    }
    return bActive;
}

BSContainer::ForEachResult BGSScene::IsScenePackageActionActiveFunctor::operator()(BGSSceneAction *apAction) {
    if (apAction && apAction->QActive())
        bActive = apAction->IsPackageActive(pParentScene, pPackage, pActor);
    return static_cast<BSContainer::ForEachResult>(!bActive);
}

BSContainer::ForEachResult BGSScene::RestartAllCurrentPhaseActionsFunctor::operator()(BGSSceneAction *apAction) {
    if (apAction && apAction->QActive() && !apAction->QComplete() && apAction->GetActionType() != SAT_DIALOGUE &&
        apAction->GetActionType() != SAT_PLAYER_DIALOGUE && apAction->GetActionType() != SAT_NPC_RESPONSE_DIALOGUE)
        apAction->StartAction(pParentScene);
    return BSContainer::Continue;
}

BSContainer::ForEachResult BGSScene::ResetAllSceneActionsFunctor::operator()(BGSSceneAction *apAction) {
    if (apAction)
        apAction->Revert(0);
    return BSContainer::Continue;
}

float BGSScene::GetSceneActionPercent(unsigned int auiID) const {
    BGSSceneAction *pActionFromID = GetActionFromID(auiID);
    if (pActionFromID)
        return pActionFromID->GetActionPercentDone(this);
    return 0.0f;
}

void BGSScene::SaveGameStaticData(BGSSaveGameBuffer *apSaveGameBuffer) {
    apSaveGameBuffer->SaveData(&bRandomscenerunning, 1, 0);
    apSaveGameBuffer->SaveData(&fAnotherRandomSceneTimer, 4, 0);
}

void BGSScene::LoadGameStaticData(BGSLoadGameBuffer *apLoadGameBuffer) {
    apLoadGameBuffer->LoadDataEndian(&bRandomscenerunning, 1, 1);
    apLoadGameBuffer->LoadDataEndian(&fAnotherRandomSceneTimer, 4, 4);
}

void BGSScene::RevertStaticData(BGSLoadGameBuffer *apLoadGameBuffer) {
    bRandomscenerunning = false;
    fAnotherRandomSceneTimer = 0.0f;
}

void BGSScene::InterruptScene() {
    m_uFlags.SetBit(true, 0x100000);
}

void BGSScene::InitLoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    for (unsigned int i = 0; i < ActionsA.QSize(); ++i)
        ActionsA[i]->InitLoadGame(this, apLoadGameBuffer);
}

void BGSScene::EvaluateOutsideActorAction(const TESObjectREFR *apRef, ACTOR_ACTION_TYPE aeAction, bool abActionDone) {
    if (apRef) {
        unsigned int uiReferencesSceneID = GetReferencesSceneID(apRef);
        if (uiReferencesSceneID != 0xFFFFFFFF)
            EvaluateProgressionFlag(GetSceneProgressionType(uiReferencesSceneID, aeAction), abActionDone, aeAction);
    }
}

void BGSScene::SetPausedAction(ACTOR_ACTION_TYPE aeAction, bool abValue) {
    switch (aeAction) {
    case ACTOR_ACTION_OBSERVE_COMBAT:
        m_uFlags.SetBit(abValue, 256);
        break;
    case ACTOR_ACTION_PLAYER_DIALOGUE:
        m_uFlags.SetBit(abValue, 128);
        break;
    case ACTOR_ACTION_COMBAT:
        m_uFlags.SetBit(abValue, 64);
        break;
    }
}

BSContainer::ForEachResult BGSScene::SetSoundForRadioActionFunctor::operator()(BGSSceneAction *apAction) {
    if (apAction && apAction->GetActionType() == SAT_RADIO && apAction->QActive() && !apAction->QComplete()) {
        unsigned int id = apAction->QActor();
        TESQuest *source = pParentScene->QParentQuest();
        if (source->GetAliasedRef(id) == pRef->GetHandle()) {
            static_cast<BGSSceneActionRadio *>(apAction)->SetTopicSound(pSound);
            static_cast<BGSSceneActionRadio *>(apAction)->SetSoundID(iID);
        }
    }
    return BSContainer::Continue;
}

BSContainer::ForEachResult BGSScene::GetOnlyStartSceneActionActiveInPhaseFunctor::operator()(BGSSceneAction *apAction) {
    if (apAction) {
        BGSSceneActionStartScene *pSceneActionStartScene = pAction;
        if (apAction != pSceneActionStartScene) {
            unsigned __int64 uiValue = apAction->QActionCanEnd();
            if (!uiValue) {
                if (!apAction->QComplete()) {
                    unsigned short uiOtherValue = apAction->QEndPhase();
                    BGSSceneActionStartScene *pOtherSceneActionStartScene = pAction;
                    unsigned short uiNewValue = pOtherSceneActionStartScene->QEndPhase();
                    if (uiNewValue == uiOtherValue) {
                        bOnlyAction = false;
                        return BSContainer::Continue;
                    }
                    return BSContainer::Continue;
                }
                return BSContainer::Continue;
            }
            return BSContainer::Continue;
        }
        return BSContainer::Continue;
    }
    return BSContainer::Continue;
}

void BGSScene::StartWalkAway() {
    while (iCurrentActivePhase < PhasesA.QSize()) {
        if (PhasesA[iCurrentActivePhase]->QWalkAwayPhase())
            return;
        ++iCurrentActivePhase;
    }
}

void BGSScene::ValidateQuestStage(unsigned short ausStageIndex, const char *asStageErrorName) const {
    if (ausStageIndex != TESQuestStage::usInvalidStageIndexC) {
        if (pParentQuest) {
            if (!pParentQuest->GetHasStage(ausStageIndex)) {
                BSWARNING(WARN_MASTERFILE,
                          "Scene %s (%08X) cannot set quest stage %u on %s because the parent quest %s (%08X) doesn't have a stage with that "
                          "index.",
                          GetFormEditorID(), GetFormID(), ausStageIndex, asStageErrorName, QParentQuest()->GetFormEditorID(),
                          QParentQuest()->GetFormID());
            }
        } else {
            BSWARNING(WARN_MASTERFILE, "Scene %s (%08X) cannot set a quest stage on %s because it has no parent quest.", GetFormEditorID(),
                      GetFormID(), asStageErrorName);
        }
    }
}

void BGSScene::SetAltered(bool abVal) {
    if (!GetTemporary() && abVal && GetInitialized() && QParentQuest())
        QParentQuest()->SetAltered(true);
    TESForm::SetAltered(abVal);
}

bool BGSScene::BelongsInGroup(FORM *apGroupFORM, bool abAllowParentGroups, bool abCurrentOnly) {
    bool bretval = false;
    bool bResult = apGroupFORM && apGroupFORM->form == formEnumString[2].iFormString;
    if (bResult) {
        TESQuest *powner = QParentQuest();
        if (powner) {
            if (abAllowParentGroups)
                bretval = powner->BelongsInGroup(apGroupFORM, abAllowParentGroups, abCurrentOnly);
            if (!bretval) {
                if (apGroupFORM->iFormID == 10 && powner->FormIDMatchesWithoutIndex(apGroupFORM->flags)) {
                    bretval = true;
                } else if (!apGroupFORM->iFormID && apGroupFORM->flags == formEnumString[126].iFormString)
                    bretval = true;
            }
        }
    }
    return bretval;
}

void BGSScene::CreateGroupData(FORM *apOutGroupFORM, FORM_GROUP *apParentGroup) {
    if (apOutGroupFORM) {
        apOutGroupFORM->form = 0;
        if (apParentGroup) {
            TESQuest *powner = QParentQuest();
            if (powner && !apParentGroup->GroupData.iFormID && apParentGroup->GroupData.flags == formEnumString[80].iFormString) {
                apOutGroupFORM->form = formEnumString[2].iFormString;
                apOutGroupFORM->iFormID = 10;
                apOutGroupFORM->flags = powner->GetFormID();
                apOutGroupFORM->length = 0;
                apOutGroupFORM->iVersionControl = 0;
            }
        }
    }
}
