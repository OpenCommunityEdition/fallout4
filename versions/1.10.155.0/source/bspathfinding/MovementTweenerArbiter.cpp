#include "bscore/bstarray.h"
#include "bsmain/xinisetting.h"
#include "bspathfinding/bspathingstream.h"
#include "bspathfinding/imovementquerytweener.h"
#include "bspathfinding/imovementregisteragent.h"
#include "bspathfinding/imovementsettweener.h"
#include "bspathfinding/imovementtweeneragent.h"
#include "bspathfinding/ipipelinestageinterface.h"
#include "bspathfinding/movementagent.h"
#include "bspathfinding/movementagentdatatracker.h"
#include "bspathfinding/movementarbiter.h"
#include "bspathfinding/movementcorrection.h"
#include "bspathfinding/movementtweeneragentoutputdata.h"
#include "bspathfinding/movementtweenerarbiter.h"
#include "bspathfinding/movementtweenerdata.h"
#include "bspathfinding/movementupdatedata.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nitransform.h"

MovementTweenerAgent::MovementTweenerAgent() {}

MovementTweenerAgent::~MovementTweenerAgent() {}

IPipelineStageInterface *MovementTweenerAgent::GetPipelineStageInterface(const BSFixedString &arStage) {
    if (arStage == IMovementTweenerAgent::StageString && this)
        return this;
    return 0;
}

const BSFixedString &MovementTweenerAgent::GetTweenerAgentType() const {
    return GetAgentType();
}

const BSFixedString IMovementQueryTweener::TypeString("IMovementQueryTweener");
const BSFixedString IMovementTweenerAgent::StageString("Tweener Stage");

namespace {

SettingT<INISettingCollection> bUseTweenedAnimationsSC("bUseTweenedAnimations:Pathfinding", true);

}  // namespace

const BSFixedString &MovementTweenerArbiter::GetPipelineStage() const {
    return IMovementTweenerAgent::StageString;
}

const BSFixedString &MovementTweenerArbiter::GetArbiterType() const {
    static BSFixedString typeString("Tweener Arbiter");
    return typeString;
}

const BSFixedString &MovementTweenerArbiter::QClassArbiterType() {
    static BSFixedString typeString("Tweener Arbiter");
    return typeString;
}

unsigned char MovementTweenerArbiter::GetArbiterSaveType() const {
    return 4;
}

unsigned char MovementTweenerArbiter::QClassArbiterSaveType() {
    return 4;
}

void MovementTweenerArbiter::UnregisterWithController() {
    if (pRegisterInterface) {
        pRegisterInterface->UnregisterInterface(IMovementSetTweener::TypeString);
        pRegisterInterface->UnregisterInterface(IMovementQueryTweener::TypeString);
        pRegisterInterface = 0;
    }
}

void MovementTweenerArbiter::Init(BSPathingStreamRead &arPathingStreamRead) {
    State.AccumTranslation = NiPoint3::ZERO;
    State.AccumRotation = NiPoint3::ZERO;
}

void MovementTweenerArbiter::ResetAccumulatedData() {
    State.AccumTranslation = NiPoint3::ZERO;
    State.AccumRotation = NiPoint3::ZERO;
}

void MovementTweenerArbiter::UpdateSmallDelta(MovementUpdateDataSmallDelta &arUpdateData) {
    Update(arUpdateData.QHandlerOutputData(), *const_cast<MovementTweenerOutputData *>(&arUpdateData.QTweenerOutputData()));
}

void MovementTweenerArbiter::UpdateLargeDelta(MovementUpdateDataLargeDelta &arMovementUpdateDataLargeDelta) {}

bool MovementTweenerArbiter::SetupTweenerForNextAnim(const MovementCorrection &arCorrection) {
    ErrorCorrection = arCorrection;
    return true;
}

void MovementTweenerArbiter::ClearTweenerData() {
    ErrorCorrection.ClearCorrection();
}

bool MovementTweenerArbiter::GetTransform(NiTransform &arRetTransform) const {
    arRetTransform.m_Translate = State.AccumTranslation;
    arRetTransform.m_Rotate.FromEulerAnglesZXY(State.AccumRotation.z, State.AccumRotation.x, State.AccumRotation.y);
    arRetTransform.m_fScale = 1.0f;
    return true;
}

bool MovementTweenerArbiter::GetSpeeds(NiPoint3 &arRetSpeedVector, float &afRetRotationSpeed) const {
    arRetSpeedVector = State.LastFrameSpeedVector;
    afRetRotationSpeed = State.fLastFrameRotationSpeed;
    return true;
}

const MovementCorrection &MovementTweenerArbiter::GetCorrection() const {
    return ErrorCorrection;
}

bool MovementTweenerArbiter::AddAgent(const BSTSmartPointer<MovementAgent> &aspAgent) {
    bool bret = false;
    if (aspAgent.GetPtr()) {
        IMovementTweenerAgent *ptweenerInterface = static_cast<IMovementTweenerAgent *>(aspAgent->GetPipelineStageInterface(GetPipelineStage()));
        bret = ptweenerInterface ? true : false;
        if (bret)
            pAgentsA.Add(ptweenerInterface);
    }
    return bret;
}

void MovementTweenerArbiter::RemoveAllAgents() {
    pAgentsA.Clear();
}

void MovementTweenerArbiter::SetDataTracker(IMovementAgentDataTracker<IMovementTweenerAgent, MovementTweenerAgentOutputData> &arTracker) {
    pDataTracker = &arTracker;
}
