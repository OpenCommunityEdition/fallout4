#include "bscore/bsautolock.h"
#include "bscore/bsreadwritelock.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bspathfinding/imovementquerydesireddeltas.h"
#include "bspathfinding/imovementregisteragent.h"
#include "bspathfinding/movementhandleragentupdatedata.h"
#include "bspathfinding/movementhandleroutputdata.h"
#include "bspathfinding/movementlargedelta.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/pathfinding/movement/imovementplayercontrols.h"
#include "shared/pathfinding/movement/movementhandleragentplayercontrols.h"

namespace { extern SettingT<INISettingCollection> fLockToWalkTimeSC; }
namespace { extern SettingT<INISettingCollection> fLockCooldownFromRunTimeSC; }

const BSFixedString IMovementPlayerControls::TypeString("IMovementPlayerControls");
const BSFixedString IMovementPlayerControlsFilter::TypeString("IMovementPlayerControlsFilter");

const PlayerControlsMovementData &PlayerControlsMovementData::operator=(const PlayerControlsMovementData &arData) {
    MovementRotation = arData.MovementRotation;
    RotationSpeed = arData.RotationSpeed;
    fMovementSpeed = arData.fMovementSpeed;
    TargetAngle_WS = arData.TargetAngle_WS;
    return *this;
}

namespace {

SettingT<INISettingCollection> bDoPlayerControlsPickIdleSC("bDoPlayerControlsPickIdle:Controls", true);
SettingT<INISettingCollection> fDefaultAngleThresholdSC("fDefaultAngleThreshold:Controls", 60.0f);
SettingT<INISettingCollection> fDefaultWalkSpeedPercentageThresholdSC("fDefaultWalkSpeedPercentageThreshold:Controls", 0.4f);
SettingT<INISettingCollection> fLockToWalkTimeSC("fLockToWalkTime:Controls", 0.5f);
SettingT<INISettingCollection> fLockCooldownFromRunTimeSC("fLockCooldownFromRunTime:Controls", 0.1f);
SettingT<INISettingCollection> fLockedWalkAccelerationMultSC("fAccelerationDampeningMult:Controls", 1.0f);
SettingT<INISettingCollection> ThirdPersonAngularAccelerationMultSC("fThirdPersonAngularAccelerationMult:Controls", 1.5f);
SettingT<INISettingCollection> ThirdPersonTransitionExtraAngularSpeed("fThirdPersonTransitionExtraAngularSpeed", 90.0f);

}  // namespace

const BSFixedString IMovementSetPlayerControls::TypeString("Set Player Controls");

MovementHandlerAgentPlayerControls::MovementHandlerAgentPlayerControls() : LastSelectedIdleToDirection(0.0f),
                                                                       CurrentFrameToDirection(0.0f), NewIdleSelectionDelay(0.0f),
                                                                       DisableLargeDeltaTimer(0.0f), pRegisterInterface(0),
                                                                       eInputType(IMovementSetPlayerControls::PLAYER_CONTROLLED_INPUT_ALL),
                                                                       DelayRunToWalkTime(0.0f), DampenOutput(false),
                                                                       DampenAccelerationMultiplier(1.0f), StartMovementDelayTime(0.0f),
                                                                       DampenTimeReducedTime(0.0f), LastFrozenTime(0.0f),
                                                                       TimeUntilRun(fLockToWalkTimeSC.Float()),
                                                                       TimeSinceRun(fLockCooldownFromRunTimeSC.Float()),
                                                                       WaitingForAnimation(false), LargeDeltaAnimFailed(false) {}

MovementHandlerAgentPlayerControls::~MovementHandlerAgentPlayerControls() {
    if (pRegisterInterface) {
        pRegisterInterface->UnregisterInterface(IMovementSetPlayerControls::TypeString);
        pRegisterInterface->UnregisterInterface(IMovementQueryDesiredDeltas::TypeString);
        pRegisterInterface = 0;
    }
}

void MovementHandlerAgentPlayerControls::UnregisterWithController() {
    if (pRegisterInterface) {
        pRegisterInterface->UnregisterInterface(IMovementSetPlayerControls::TypeString);
        pRegisterInterface->UnregisterInterface(IMovementQueryDesiredDeltas::TypeString);
        pRegisterInterface = 0;
    }
}

const BSFixedString &MovementHandlerAgentPlayerControls::GetAgentType() const {
    static BSFixedString typeString("Player Controls");
    return typeString;
}

const BSFixedString &MovementHandlerAgentPlayerControls::QClassAgentType() {
    static BSFixedString typeString("Player Controls");
    return typeString;
}

unsigned char MovementHandlerAgentPlayerControls::GetAgentSaveType() const {
    return 128;
}

unsigned char MovementHandlerAgentPlayerControls::QClassAgentSaveType() {
    return 128;
}

const BSFixedString &MovementHandlerAgentPlayerControls::GetTweenerAgentType() const {
    return GetAgentType();
}

void MovementHandlerAgentPlayerControls::UpdateLargeDelta(MovementHandlerAgentUpdateDataLargeDelta &arMovementHandlerAgentUpdateDataLargeDelta) {}

void MovementHandlerAgentPlayerControls::SetDampenAccelerationMultiplier(float aDampenAccelerationMultiplier) {
    DampenAccelerationMultiplier = aDampenAccelerationMultiplier;
}

void MovementHandlerAgentPlayerControls::SetInputType(IMovementSetPlayerControls::PLAYER_CONTROLLED_INPUT aeInputType) {
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> autoLock(Lock);
    eInputType = aeInputType;
}

void MovementHandlerAgentPlayerControls::GetDesiredAngle(NiPoint3 &arOutEuler) const {
    arOutEuler = NiPoint3::ZERO;
}
