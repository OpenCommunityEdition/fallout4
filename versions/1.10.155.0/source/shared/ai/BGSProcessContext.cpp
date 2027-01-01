#include "game/ai/actor.h"
#include "game/ai/actorpackage.h"
#include "shared/ai/bgsnamedpackagedata.h"
#include "shared/ai/bgsprocesscontext.h"
#include "shared/ai/iaitarget.h"
#include "shared/ai/iprocedure.h"
#include "shared/misc/enums.h"
#include "shared/tesforms/character/tesquest.h"
#include "shared/tesforms/gameplay/bgslistform.h"

BGSProcessParams::BGSProcessParams(Actor &arProcessingActor, ActorPackage &arActorPackage, TESQuest *apQuest,
                                   BGSPackageDataList &aPackageData, bool abEvaluateConditions, IVisitProcedures &arVisitor,
                                   float afSeconds, bool abPackageDone, bool abLoadIntoFurniture) : rProcessingActor(arProcessingActor),
                                   pQuest(apQuest), PackageData(aPackageData), rActorPackage(arActorPackage), rVisitor(arVisitor),
                                   fSeconds(afSeconds) {
    PROCESS_TYPE eProcessLevel2 = arProcessingActor.GetProcessLevel();
    bContinueProcessing = false;
    bProcedureControlsSpeedAtPathEnd = false;
    eProcessLevel = eProcessLevel2;
    bPackageDone = abPackageDone;
    bEvaluateConditions = abEvaluateConditions;
    bLoadIntoFurniture = abLoadIntoFurniture;
}

void BGSVisitProceduresInitActorLocation::SetInitialTarget(const IAITarget *apTarg) {
    if (apTarg) {
        pInitialTarget = apTarg;
        bLocationFound = true;
    }
}

void BGSVisitProceduresInitActorAnimPose::Visit(IProcedure *apProcedure, BGSProcessContext &arContext) const {
    apProcedure->InitActorAnimPose(arContext);
}

BGSVisitProceduresCheckGuardWarnTarget::BGSVisitProceduresCheckGuardWarnTarget(BGSListForm &arList) : rFormList(arList), bResult(false) {
}

void BGSProcessContext::SetNodeSucceeded() {
    bNodeDone = true;
    bNodeSucceeded = true;
    if (bSuccessCompletesPackage)
        rParams.SetPackageDone(true);
}

void BGSProcessContext::SetNodeFailed() {
    bNodeDone = true;
}
