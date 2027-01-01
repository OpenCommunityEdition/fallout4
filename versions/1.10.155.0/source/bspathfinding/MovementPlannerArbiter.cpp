#include "bscore/bstarray.h"
#include "bsmain/xinisetting.h"
#include "bspathfinding/bspathingstream.h"
#include "bspathfinding/imovementparameters.h"
#include "bspathfinding/imovementplanneragent.h"
#include "bspathfinding/imovementplannersetarbitration.h"
#include "bspathfinding/imovementregisteragent.h"
#include "bspathfinding/ipipelinestageinterface.h"
#include "bspathfinding/movementagent.h"
#include "bspathfinding/movementagentdatatracker.h"
#include "bspathfinding/movementarbiter.h"
#include "bspathfinding/movementarbitrationscheme.h"
#include "bspathfinding/movementmodifiers.h"
#include "bspathfinding/movementplanneragentreturndata.h"
#include "bspathfinding/movementplannerarbiter.h"
#include "bspathfinding/movementplannerarbiter.local.h"
#include "bspathfinding/movementtypes.h"
#include "bspathfinding/movementupdatedata.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#ifdef BETAVERSION
#include "bspathfinding/imovementdebugrenderinginterface.h"
#endif

SettingT<INISettingCollection> fMinCollisionTimeSC("fMinCollisionTime:Pathfinding", 0.25f);
SettingT<INISettingCollection> fMaxCollisionTimeSC("fMaxCollisionTime:Pathfinding", 1.0f);
SettingT<INISettingCollection> bFacePathVectorSC("bFacePathVector:Pathfinding", true);
SettingT<INISettingCollection> fSlowDownMultiplierSC("fSlowDownMultiplier:Pathfinding", 0.5f);

MovementPlannerAgent::MovementPlannerAgent() {}

MovementPlannerAgent::~MovementPlannerAgent() {}

IPipelineStageInterface *MovementPlannerAgent::GetPipelineStageInterface(const BSFixedString &arStage) {
    if (arStage == IMovementPlannerAgent::StageString && this)
        return this;
    return 0;
}

const BSFixedString &MovementPlannerAgent::GetPlannerAgentType() const {
    return GetAgentType();
}

const BSFixedString IMovementPlannerSetArbitration::TypeString("IMovementPlannerSetArbitration");
const BSFixedString IMovementPlannerAgent::StageString("Planner Stage");

MovementPlannerAgentReturnDataSmallDelta::~MovementPlannerAgentReturnDataSmallDelta() {}

const BSFixedString &MovementPlannerArbiter::GetPipelineStage() const {
    return IMovementPlannerAgent::StageString;
}

const BSFixedString &MovementPlannerArbiter::GetArbiterType() const {
    static BSFixedString typeString("Planner Arbiter");
    return typeString;
}

const BSFixedString &MovementPlannerArbiter::QClassArbiterType() {
    static BSFixedString typeString("Planner Arbiter");
    return typeString;
}

unsigned char MovementPlannerArbiter::GetArbiterSaveType() const {
    return 2;
}

unsigned char MovementPlannerArbiter::QClassArbiterSaveType() {
    return 2;
}

void MovementPlannerArbiter::Init(BSPathingStreamRead &arPathingStreamRead) {
    State.fTimeSinceLastUnblockedTranslation = 0.0f;
}

void MovementPlannerArbiter::RegisterWithController(IMovementControllerRegisterInterface &arRegisterInterface) {
    pRegisterInterface = &arRegisterInterface;
    arRegisterInterface.RegisterInterface(IMovementPlannerSetArbitration::TypeString, *this);
}

void MovementPlannerArbiter::UnregisterWithController() {
    if (pRegisterInterface) {
        pRegisterInterface->UnregisterInterface(IMovementPlannerSetArbitration::TypeString);
        pRegisterInterface = 0;
    }
}

#ifdef BETAVERSION
IMovementDebugRenderingInterface *MovementPlannerArbiter::GetDebugRenderingInterface() {
    if (this)
        return this;
    return 0;
}
#endif

void MovementPlannerArbiter::SetTranslationArbitration(const BSTSmartPointer<MovementArbitrationScheme<MovementVector>,
                                                       BSTSmartPointerIntrusiveRefCount> &aspTranslationArbitration) {
    spTranslationArbitrationScheme = aspTranslationArbitration;
}

void MovementPlannerArbiter::SetAngleArbitration(const BSTSmartPointer<MovementArbitrationScheme<NiPoint3>,
                                                 BSTSmartPointerIntrusiveRefCount> &aspAngleArbitration) {
    spAngleArbitrationScheme = aspAngleArbitration;
}

void MovementPlannerArbiter::SetMovementParametersArbitration(const BSTSmartPointer<MovementArbitrationScheme<BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount> >, BSTSmartPointerIntrusiveRefCount> &aspMovementParametersArbitration) {
    spParametersArbitrationScheme = aspMovementParametersArbitration;
}

void MovementPlannerArbiter::DoNotArbitrateNextFrame() {
    State.bArbitrateResults = false;
}

bool MovementPlannerArbiter::GetArbitrateNextFrame() const {
    return State.bArbitrateResults;
}

void MovementPlannerArbiter::UpdateSmallDelta(MovementUpdateDataSmallDelta &arUpdateData) {
    UpdateSmallDelta(arUpdateData.QPlannerUpdateData(), arUpdateData.QHandlerUpdateData());
}

bool MovementPlannerArbiter::AddAgent(const BSTSmartPointer<MovementAgent> &aspAgent) {
    bool bret = false;
    if (aspAgent.GetPtr()) {
        IPipelineStageInterface *pAgent = aspAgent->GetPipelineStageInterface(GetPipelineStage());
        bret = pAgent != 0;
        if (bret)
            pAgentsA.Add(*reinterpret_cast<IMovementPlannerAgent **>(&pAgent));
    }
    return bret;
}

void MovementPlannerArbiter::RemoveAllAgents() {
    pAgentsA.Clear();
}

void MovementPlannerArbiter::SetDataTracker(IMovementAgentDataTracker<IMovementPlannerAgent,
                                            MovementPlannerAgentReturnDataSmallDelta> &arTracker) {
    pDataTracker = &arTracker;
}

namespace {

VelocitySample::VelocitySample(float afHeading, float afSpeed, bool abCheckObstacles) : fHeading(afHeading), fSpeed(afSpeed),
                               bCheckObstacles(abCheckObstacles) {}

}  // namespace

float MovementPlannerArbiter::GetTimeSinceLastUnblockedTranslation() const {
    return State.fTimeSinceLastUnblockedTranslation;
}
