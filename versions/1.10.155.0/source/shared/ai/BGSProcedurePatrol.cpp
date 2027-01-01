#include "bscore/bsscraparray.h"
#include "bscore/bstsingleton.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bsmain/setting.h"
#include "bspathfinding/bspathinggoal.h"
#include "bspathfinding/bspathinglocation.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/bspathingsolution.h"
#include "bspathfinding/bspathmanager.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/ai/actorpackage.h"
#include "game/ai/aiprocess.h"
#include "game/ai/custompackages/patrolpackage.h"
#include "shared/ai/bgsnamedpackagedata.h"
#include "shared/ai/bgspackagedata.h"
#include "shared/ai/bgsprocedure.h"
#include "shared/ai/bgsprocedurepatrol.h"
#include "shared/ai/bgsprocedurepatrol.local.h"
#include "shared/ai/bgsproceduresleep.h"
#include "shared/ai/bgsprocedureuseidlemarker.h"
#include "shared/ai/ipackagedata.h"
#include "shared/ai/iproceduretreeitem.h"
#include "shared/ai/packagedatapatrol.h"
#include "shared/extradata/extradatalist.h"
#include "shared/misc/xgamesetting.h"
#include "shared/pathfinding/pathing/pathingrequest.h"
#include "shared/tesforms/objects/tesfurniture.h"
#include "shared/tesforms/world/tesobjectrefr.h"

extern SettingT<GameSettingCollection> fAIPatrolMinSecondsAtNormalFurniture;
#undef BS_FILE
#define BS_FILE "..\\Shared\\AI\\BGSProcedurePatrol.cpp"

namespace {

BuildPathingLocationArrayFromRefs::BuildPathingLocationArrayFromRefs(BSScrapArray<BSPathingLocation> &arLocationsA) :
                                                                     rLocationsA(arLocationsA) {}

}  // namespace

unsigned int BGSProcedurePatrol::GetNumParamsExpected() const {
    return 7;
}

float BGSProcedurePatrol::GetWaitTimeForPatrolPoint(const BGSPackageDataList &arPackageDataList, const TESObjectREFR *apRef) const {
    float ftime = 0.0f;
    if (apRef) {
        PatrolRefData *ppatrolRefData = apRef->QExtra().GetPatrolRefData();
        if (ppatrolRefData) {
            if (ppatrolRefData->GetTimeAtRef() >= ftime)
                ftime = ppatrolRefData->GetTimeAtRef();
        } else {
            const IPackageData *entry = Parameters.GetParam(6, arPackageDataList);
            if (entry) {
                ftime = static_cast<const BGSPackageDataFloat *>(entry)->QData();
            } else if (const_cast<TESObjectREFR *>(apRef)->IsFurniture() && apRef->GetObjectReference()
                && !static_cast<TESFurniture *>(apRef->GetObjectReference())->IsSpecial())
                ftime = fAIPatrolMinSecondsAtNormalFurniture.uValue.f;
        }
    }
    return ftime;
}

BGSProcedurePatrolExecState::BGSProcedurePatrolExecState() : fStandardPatrolPointRadius(0.0f), pPatrolData(0),
    pUseIdleMarkerExecState(0), pSitSleepExecState(0), bPathThroughMarker(false), bCompleted(false), bInitInFlight(false) {
    AutoMemContext tempMemContext(MC_AI_PROCESS, true, BS_FILE, 790);
    PatrolActorPackageData *data = new PatrolActorPackageData;
    pPatrolData = data;
}

namespace {

void SetDesiredMoveModeAndPathingSpeed(Actor &arActor, AIProcess &arProcess, PathingRequest *apRequest, float afCurrentDistanceSqrC,
    float afPatrolPointRadiusC) {
    int emoveMode = 65;
    ActorPackage *pactorPack = arProcess.GetActorPackageThatIsRunning();
    bool bcouldRun = pactorPack ? pactorPack->GetUsePrefSpeed() : false;
    bool farFromGoal = false;
    if (bcouldRun) {
        farFromGoal = afCurrentDistanceSqrC > 4096.0f;
        if (farFromGoal) {
            float fdistanceSq = afPatrolPointRadiusC * afPatrolPointRadiusC;
            float scaledRadius = fdistanceSq * 4.0f;
            emoveMode = arProcess.CalculateMoveMode(&arActor, afCurrentDistanceSqrC, fdistanceSq, scaledRadius, false, false);
        }
    }
    arProcess.SetActorsAnimation(&arActor, emoveMode, farFromGoal);
    if (apRequest)
        apRequest->SetNormalizedSpeedAtGoal(arActor.GetNormalizedSpeedFromMoveMode(false, false));
}

}  // namespace

bool BGSProcedurePatrolExecState::QHasPatrolPoints() const {
    return pPatrolData->QHasPatrolPoints();
}

void BGSProcedurePatrolExecState::RecycleChildren() {
    PatrolActorPackageData *pPatrolData2 = pPatrolData;
    delete pPatrolData2;
    BGSProcedureUseIdleMarkerExecState *pUseIdleMarkerExecState2 = pUseIdleMarkerExecState;
    pPatrolData = 0;
    if (pUseIdleMarkerExecState2) {
        const BSFixedString &kType = pUseIdleMarkerExecState2->QType();
        const IBSTCreator<IProcedureTreeExecState> *pFactory =
            BSTSingletonImplicit<BSTFactoryManager<BSFixedString, IBSTCreator<IProcedureTreeExecState>, 256,
            BSTSingletonImplicit> >::QInstance().GetFactory(kType);
        if (pFactory)
            pFactory->Destroy(pUseIdleMarkerExecState2);
    }
    BGSProcedureSitSleepExecState *pSitSleepExecState2 = pSitSleepExecState;
    pUseIdleMarkerExecState = 0;
    if (pSitSleepExecState2) {
        const BSFixedString &kType2 = pSitSleepExecState2->QType();
        const IBSTCreator<IProcedureTreeExecState> *pFactory2 =
            BSTSingletonImplicit<BSTFactoryManager<BSFixedString, IBSTCreator<IProcedureTreeExecState>, 256,
            BSTSingletonImplicit> >::QInstance().GetFactory(kType2);
        if (pFactory2)
            pFactory2->Destroy(pSitSleepExecState2);
    }
    pSitSleepExecState = 0;
}
