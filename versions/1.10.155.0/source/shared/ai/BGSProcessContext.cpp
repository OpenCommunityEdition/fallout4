#include "shared/ai/bgsprocesscontext.h"
#include "shared/ai/iaitarget.h"
#include "shared/ai/iprocedure.h"
#include "shared/tesforms/gameplay/bgslistform.h"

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
