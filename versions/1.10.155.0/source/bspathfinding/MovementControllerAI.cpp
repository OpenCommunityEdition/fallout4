#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstsingleton.h"
#include "bscore/bsttuple.h"
#include "bspathfinding/imovementinterface.h"
#include "bspathfinding/imovementqueryanimdeltas.h"
#include "bspathfinding/imovementquerydesireddeltas.h"
#include "bspathfinding/imovementstate.h"
#include "bspathfinding/ipipelinestageinterface.h"
#include "bspathfinding/movementagent.h"
#include "bspathfinding/movementagentdatatracker.h"
#include "bspathfinding/movementarbiter.h"
#include "bspathfinding/movementcontrollerai.h"
#include "bspathfinding/movementcontrollerai.local.h"
#include "bspathfinding/movementmanager.h"
#include "bssystem/bsfixedstring.h"

IMovementInterface::~IMovementInterface() {}

IPipelineStageInterface::~IPipelineStageInterface() {}

IMovementQueryAnimDeltas::~IMovementQueryAnimDeltas() {}

IMovementQueryDesiredDeltas::~IMovementQueryDesiredDeltas() {}

MovementControllerAI::~MovementControllerAI() {
    DestroyAllAgents();
}

const IMovementState &MovementControllerAI::QCurrentState() const {
    const IMovementInterface *pInterface = GetInterface(MovementManager::CurrentMovementStateInterfaceName);
    if (!pInterface)
        return BSTSingletonImplicit<NullMovementState>::QInstance();
    return *static_cast<const IMovementState *>(pInterface);
}

void MovementControllerAI::Init() {}

namespace {

bool FindArbiterByNameFunctor(const MovementArbiter *apArbiter, const BSFixedString &arName) {
    return apArbiter && apArbiter->GetArbiterType() == arName;
}

bool FindArbiterByStageFunctor(const MovementArbiter *apArbiter, const BSFixedString &arStage) {
    return apArbiter && apArbiter->GetPipelineStage() == arStage;
}

bool FindAgentByNameFunctor(const MovementAgent *apAgent, const BSFixedString &arName) {
    return apAgent && apAgent->GetAgentType() == arName;
}

}  // namespace

void MovementControllerAI::SetDataTracker(IMovementControllerDataTracker &arTracker) {
    pDataTracker = &arTracker;
}

namespace {

unsigned int ArrayIndexMapping(unsigned int auiIndex) {
    return auiIndex;
}

unsigned int TupleFirstIndexMapping(const BSTTuple<unsigned int, unsigned int> &arTuple) {
    return arTuple.First;
}

AddAgentToArbiters::AddAgentToArbiters(MovementControllerAI &arMovementController,
                                       const BSScrapArray<BSTTuple<unsigned int, unsigned int> > &arArbitersA) :
                                       rMovementController(arMovementController), rArbitersA(arArbitersA) {}

AddAgentToArbiters::AddAgentToArbiter::AddAgentToArbiter(MovementAgent *apAgent) : spAgent(apAgent) {}

BSContainer::ForEachResult AddAgentToArbiters::AddAgentToArbiter::operator()(MovementArbiter *apArbiter) {
    apArbiter->AddAgent(spAgent);
    return BSContainer::Continue;
}

}  // namespace

MovementControllerAI::KillAgentFunctor::KillAgentFunctor(MovementControllerAI &arMovementController,
                                                         const BSScrapArray<BSTTuple<unsigned int,
                                                         unsigned int> > &arArbitersActiveInDescription) :
                                                         rMovementController(arMovementController),
                                                         rArbitersActiveInDescription(arArbitersActiveInDescription) {}

MovementControllerAI::KillAgentFunctor::DetachAgentFromArbiter::DetachAgentFromArbiter(MovementAgent *apAgent) : spAgent(apAgent) {}

BSContainer::ForEachResult MovementControllerAI::KillAgentFunctor::DetachAgentFromArbiter::operator()(MovementArbiter *apArbiter) {
    if (spAgent->GetPipelineStageInterface(apArbiter->GetPipelineStage()))
        apArbiter->RemoveAgent(spAgent);
    return BSContainer::Continue;
}

void MovementControllerAI::PreUpdateSmallDelta() {}

void MovementControllerAI::PostUpdateSmallDelta() {}
