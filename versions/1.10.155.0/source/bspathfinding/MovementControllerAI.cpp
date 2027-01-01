#include "bscore/bscoretypes.h"
#include "bscore/bsreadwritelock.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstsmallarray.h"
#include "bscore/bsttuple.h"
#include "bspathfinding/imovementinterface.h"
#include "bspathfinding/imovementmessageinterface.h"
#include "bspathfinding/imovementmotiondrivencontrol.h"
#include "bspathfinding/imovementqueryanimdeltas.h"
#include "bspathfinding/imovementquerydesireddeltas.h"
#include "bspathfinding/imovementselectidle.h"
#include "bspathfinding/imovementsettweener.h"
#include "bspathfinding/imovementstate.h"
#include "bspathfinding/ipipelinestageinterface.h"
#include "bspathfinding/movementagent.h"
#include "bspathfinding/movementagentdatatracker.h"
#include "bspathfinding/movementarbiter.h"
#include "bspathfinding/movementcontrollerai.h"
#include "bspathfinding/movementcontrollerai.local.h"
#include "bspathfinding/movementmanager.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstpointerandflags.h"
#include "bssystem/bstsmartpointer.h"

IMovementInterface::~IMovementInterface() {}

IPipelineStageInterface::~IPipelineStageInterface() {}

IMovementControllerDataTracker::~IMovementControllerDataTracker() {
}

MovementControllerNullDataTracker::~MovementControllerNullDataTracker() {
}

const BSFixedString IMovementSelectIdle::TypeString("IMovementSelectIdle");
const BSFixedString IMovementSetTweener::TypeString("IMovementSetTweener");
const BSFixedString IMovementMessageInterface::TypeString("IMovementMessageInterface");
const BSFixedString IMovementQueryAnimDeltas::TypeString("IMovementQueryAnimDeltasInterface");
const BSFixedString IMovementQueryDesiredDeltas::TypeString("IMovementQueryDesiredDeltasInterface");
const BSFixedString IMovementMotionDrivenControl::TypeString("IMovementMotionDrivenControl");

IMovementQueryAnimDeltas::~IMovementQueryAnimDeltas() {}

IMovementQueryDesiredDeltas::~IMovementQueryDesiredDeltas() {}

MovementControllerAI::ActiveArbiterSmartPtr::ActiveArbiterSmartPtr(const BSTSmartPointer<MovementArbiter> &arspObj, bool abActive) : BaseClass(arspObj) {
    SetFlag(0, abActive);
}

MovementControllerAI::ActiveArbiterSmartPtr::ActiveArbiterSmartPtr(const ActiveArbiterSmartPtr &arOther) : BaseClass(arOther) {}

void MovementControllerAI::ActiveArbiterSmartPtr::SetActive(bool abActive) { SetFlag(0, abActive); }

MovementControllerAI::ActiveAgentSmartPtr::ActiveAgentSmartPtr(const BSTSmartPointer<MovementAgent> &arspObj, bool abActive) : BaseClass(arspObj) {
    SetFlag(0, abActive);
}

MovementControllerAI::ActiveAgentSmartPtr::ActiveAgentSmartPtr(const ActiveAgentSmartPtr &arOther) : BaseClass(arOther) {}

void MovementControllerAI::ActiveAgentSmartPtr::SetActive(bool abActive) { SetFlag(0, abActive); }

MovementControllerAI::MovementControllerAI(unsigned int aMyID) {
    MyID = aMyID;
    pDataTracker = &BSTSingletonImplicit<MovementControllerNullDataTracker>::QInstance();
}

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
