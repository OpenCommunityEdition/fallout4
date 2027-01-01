#include "bscore/bstarray.h"
#include "bscore/bstsmallarray.h"
#include "bsmain/xinisetting.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/bspathingstream.h"
#include "bspathfinding/imovementregisteragent.h"
#include "bspathfinding/imovementstaticavoider.h"
#include "bspathfinding/movementerror.h"
#include "bspathfinding/movementpathmanageragentstaticavoider.h"
#include "bssystem/bsfixedstring.h"
#ifdef BETAVERSION
#include "bspathfinding/imovementdebugrenderinginterface.h"
#endif

namespace {

SettingT<INISettingCollection> bStaticAvoidanceTriggerMovementBlockedSC("bStaticAvoidanceTriggerMovementBlocked:Pathfinding", false);
SettingT<INISettingCollection> fTotalTimeThresholdC("fTotalTimeThreshold:Pathfinding", 1.0f);
SettingT<INISettingCollection> fTotalTimePaddingC("fTotalTimePadding:Pathfinding", 0.5f);
SettingT<INISettingCollection> fTotalDisplacementThresholdRadiusMultC("fTotalDisplacementThresholdRadiusMult:Pathfinding", 0.66f);
SettingT<INISettingCollection> fAcceptableErrorRatioC("fAcceptableErrorRatio:Pathfinding", 0.9f);
SettingT<INISettingCollection> fDefaultAvoidNodeCostC("fDefaultAvoidNodeCost:Pathfinding", 32.0f);
SettingT<INISettingCollection> fDefaultStaticAvoidNodeRadiusSC("fDefaultStaticAvoidNodeRadius:Pathfinding", 32.0f);

}  // namespace

IMovementSetStaticAvoider::~IMovementSetStaticAvoider() {}

IMovementQueryStaticAvoider::~IMovementQueryStaticAvoider() {}

MovementPathManagerAgentStaticAvoider::MovementPathManagerAgentStaticAvoider() : MyID(0), pRegisterInterface(0),
                                                                             fErrorDistanceThreshold(0.0f), fErrorTimeThreshold(0.0f),
                                                                             eState(IDLE) {}

const BSFixedString &MovementPathManagerAgentStaticAvoider::GetAgentType() const {
    static BSFixedString typeString("Static Avoider");
    return typeString;
}

const BSFixedString &MovementPathManagerAgentStaticAvoider::QClassAgentType() {
    static BSFixedString typeString("Static Avoider");
    return typeString;
}

unsigned char MovementPathManagerAgentStaticAvoider::GetAgentSaveType() const {
    return 18;
}

unsigned char MovementPathManagerAgentStaticAvoider::QClassAgentSaveType() {
    return 18;
}

void MovementPathManagerAgentStaticAvoider::UnregisterWithController() {
    if (pRegisterInterface) {
        pRegisterInterface->UnregisterInterface(IMovementQueryStaticAvoider::TypeString);
        pRegisterInterface->UnregisterInterface(IMovementSetStaticAvoider::TypeString);
        pRegisterInterface = 0;
    }
}

#ifdef BETAVERSION
IMovementDebugRenderingInterface *MovementPathManagerAgentStaticAvoider::GetDebugRenderingInterface() {
    if (this)
        return this;
    return 0;
}
#endif

void MovementPathManagerAgentStaticAvoider::Init(BSPathingStreamRead &arPathingStreamRead) {
    ResetErrorTracker();
}

void MovementPathManagerAgentStaticAvoider::ClearPath() {
    spRequest = 0;
}

bool MovementPathManagerAgentStaticAvoider::GetHadTimeToFindErrors() const {
    return ErrorTracker.QBuffering();
}

const MovementErrorTracker &MovementPathManagerAgentStaticAvoider::GetErrorTracker() const {
    return ErrorTracker;
}
