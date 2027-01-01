#include "game/ai/actor.h"
#include "game/ai/actorpackage.h"
#include "game/ai/actorstate.h"
#include "game/ai/aiprocess.h"
#include "shared/ai/bgsprocedurehover.h"
#include "shared/ai/bgsprocesscontext.h"
#include "shared/pathfinding/pathing/pathingrequest.h"

namespace {

void UpdateActorSpeed(Actor &arActor) {
    AIProcess *pproc = arActor.GetCurrentAIProcess();
    if (pproc) {
        ActorPackage *pactorPackC = pproc->GetActorPackageThatIsRunning();
        int emoveModeC = pactorPackC
            && pactorPackC->GetUsePrefSpeed() ? arActor.GetMoveModeForMaxSpeed(pactorPackC->QPreferredSpeed()) : 65;
        pproc->SetActorsAnimation(&arActor, emoveModeC, true);
    }
}

}  // namespace

unsigned int BGSProcedureHover::GetNumParamsExpected() const {
    return 2;
}

bool BGSProcedureHover::GetContinueWhenDone() const {
    return true;
}

BGSProcedureHoverExecState::BGSProcedureHoverExecState() : pTargetLocation(0) {
    spPathRequest = 0;
    bHasPathingRequest = false;
}

void BGSProcedureHoverExecState::CleanUp(BGSProcedureCleanUpContext &arCleanUpContext) {
}

BGSProcedureHoverExecState::~BGSProcedureHoverExecState() {
    BGSProcedureHoverExecState::RecycleChildren();
}
