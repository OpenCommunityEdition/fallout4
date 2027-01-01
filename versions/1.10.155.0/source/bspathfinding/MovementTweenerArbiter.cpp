#include "bsmain/xinisetting.h"
#include "bspathfinding/bspathingstream.h"
#include "bspathfinding/imovementquerytweener.h"
#include "bspathfinding/imovementregisteragent.h"
#include "bspathfinding/imovementsettweener.h"
#include "bspathfinding/imovementtweeneragent.h"
#include "bspathfinding/ipipelinestageinterface.h"
#include "bspathfinding/movementagentdatatracker.h"
#include "bspathfinding/movementtweeneragentoutputdata.h"
#include "bspathfinding/movementtweenerarbiter.h"
#include "bspathfinding/movementupdatedata.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

MovementTweenerAgent::MovementTweenerAgent() {}

MovementTweenerAgent::~MovementTweenerAgent() {}

IPipelineStageInterface *MovementTweenerAgent::GetPipelineStageInterface(const BSFixedString &arStage) {
    if (arStage == IMovementTweenerAgent::StageString && this)
        return this;
    return 0;
}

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

void MovementTweenerArbiter::UpdateLargeDelta(MovementUpdateDataLargeDelta &arMovementUpdateDataLargeDelta) {}

void MovementTweenerArbiter::SetDataTracker(IMovementAgentDataTracker<IMovementTweenerAgent, MovementTweenerAgentOutputData> &arTracker) {
    pDataTracker = &arTracker;
}
