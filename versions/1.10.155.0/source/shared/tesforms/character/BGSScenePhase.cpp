#include "bscore/bsthashmap.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/playercharacter.h"
#include "game/ai/processlists.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/tescondition.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/character/bgsscene.h"
#include "shared/tesforms/character/bgsscenephase.h"
#include "shared/tesforms/character/bgsscenephase.local.h"
#include "shared/tesforms/character/tesquest.h"
#include "shared/tesforms/character/tesqueststage.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/tesforms/world/tesobjectrefr_events.h"

#undef BS_FILE
#define BS_FILE "..\\Shared\\TESForms\\Character\\BGSScenePhase.cpp"
extern NiPointer<PlayerCharacter> pPlayer;
namespace ScenePhaseInternal {
extern BSTHashMap<const BGSScenePhase *, SCENE_QUESTSTAGEDATA> AllQuestStageDataMap;
}

namespace {

ScenePhaseResultsCallBack::ScenePhaseResultsCallBack() : uiSceneFormID(0), uiPhaseID(0) {}

ScenePhaseResultsCallBack::ScenePhaseResultsCallBack(unsigned int auiSceneFormID, unsigned int auiPhaseID) : uiSceneFormID(auiSceneFormID),
                                                     uiPhaseID(auiPhaseID) {}

const BSFixedString &ScenePhaseResultsCallBack::GetType() const {
    return sCallbackTypeC;
}

const BSFixedString ScenePhaseResultsCallBack::sCallbackTypeC("ScenePhaseResults");

}  // namespace

BGSScenePhase::BGSScenePhase() {
    AutoMemContext memContext(MC_GAME_SCENEDATA, true, BS_FILE, 98);
    iPhaseFlags = 0;
    bScriptEndRun = false;
    bRunEnd = false;
    bActive = false;
}

BGSScenePhase::~BGSScenePhase() {}

bool BGSScenePhase::Load(TESFile *apFile) {
    unsigned int iconditions = 0;
    bool bsuccess = true;
    bool bResult = false;
    while (!bResult && bsuccess) {
        apFile->NextChunk();
        switch (apFile->GetTESChunk()) {
        case HNAM_ID:
            bResult = true;
            break;
        case NO_CHUNK:
            bsuccess = false;
            break;
        case CIDA_ID:
            if (iconditions)
                CompletionConditions.Load(apFile);
            else
                StartConditions.Load(apFile);
            break;
        case FNAM_ID:
            apFile->GetChunkData(&iPhaseFlags, 2);
            break;
        case SCQS_ID: {
            SCENE_QUESTSTAGEDATA kdata;
            apFile->GetChunkData(&kdata, 4);
            SetQuestStages(kdata.usBeginStageID, kdata.usEndStageID);
            break;
        }
        case NEXT_ID:
            if (!iconditions)
                iconditions = 1;
            break;
        }
    }
    return bsuccess;
}

void BGSScenePhase::ClearData() {
    StartConditions.ClearAllConditionItems();
    CompletionConditions.ClearAllConditionItems();
    iPhaseFlags = 0;
    SetQuestStages(TESQuestStage::usInvalidStageIndexC, TESQuestStage::usInvalidStageIndexC);
}

void BGSScenePhase::GetQuestStages(unsigned short &arusBeginStage, unsigned short &arusEndStage) const {
    SCENE_QUESTSTAGEDATA kstageData;
    ScenePhaseInternal::AllQuestStageDataMap.GetAt(this, kstageData);
    arusBeginStage = kstageData.usBeginStageID;
    arusEndStage = kstageData.usEndStageID;
}

bool BGSScenePhase::CheckStartConditions(BGSScene *apParent) const {
    ConditionCheckParams kConditionCheckParams(pPlayer, 0, apParent ? apParent->QParentQuest() : 0);
    return StartConditions.IsTrue(kConditionCheckParams);
}

bool BGSScenePhase::StartPhase(BGSScene *apParent, unsigned int auiPhaseIndex) {
    bool bstarted = false;
    if (!bActive) {
        ConditionCheckParams conditionParams(pPlayer, nullptr, apParent ? apParent->QParentQuest() : nullptr);
        if (StartConditions.IsTrue(conditionParams) && !bScriptEndRun) {
            bRunEnd = false;
            unsigned short usbeginStage, usendStage;
            GetQuestStages(usbeginStage, usendStage);
            BSTSmartPointer<REFREventCallbacks::IEventCallback> spcallback(new ScenePhaseResultsCallBack(apParent->GetFormID(), auiPhaseIndex));
            TESObjectREFR_Events::SendScenePhase(apParent->GetFormID(), auiPhaseIndex, TESScenePhaseEvent::PHASE_BEGIN, usbeginStage,
                                                 spcallback);
            bScriptEndRun = true;
        } else if (bRunEnd) {
            bScriptEndRun = false;
            bRunEnd = false;
            bActive = true;
            bstarted = true;
        }
    }
    return bstarted;
}

void BGSScenePhase::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    apLoadGameBuffer->LoadDataEndian(&bRunEnd, 1, 1);
    apLoadGameBuffer->LoadDataEndian(&bScriptEndRun, 1, 1);
    apLoadGameBuffer->LoadDataEndian(&bActive, 1, 1);
}

void BGSScenePhase::Revert(BGSLoadFormBuffer *apLoadFormBuffer) {
    bScriptEndRun = false;
    bRunEnd = false;
    bActive = false;
}
