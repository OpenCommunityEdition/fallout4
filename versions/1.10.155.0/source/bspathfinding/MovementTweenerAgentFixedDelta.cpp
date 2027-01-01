#include "bsmain/xinisetting.h"
#include "bspathfinding/bspathingstream.h"
#include "bspathfinding/imovementregisteragent.h"
#include "bspathfinding/imovementsettweener.h"
#include "bspathfinding/imovementtweeneragent.h"
#include "bspathfinding/movementcorrection.h"
#include "bspathfinding/movementtweeneragentfixeddelta.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

SettingT<INISettingCollection> fTweenerAnimDurationOffsetS("fTweenerAnimDurationOffset:Pathfinding", 0.1f);
const BSFixedString IMovementSetCorrectionData::TypeString("Fixed Delta Set Correction Data");
const BSFixedString IMovementQueryTweenerState::TypeString("Fixed Delta Query Tweener State");

IMovementSetCorrectionData::~IMovementSetCorrectionData() {}

IMovementQueryTweenerState::~IMovementQueryTweenerState() {}

MovementTweenerAgentFixedDelta::MovementTweenerAgentFixedDelta() : MyID(0), NormalizedTranslation(NiPoint3::ZERO),
    StartVelocity(NiPoint3::ZERO), EndVelocity(NiPoint3::ZERO), NormalizedRotation(NiPoint3::ZERO), StartRotSpeed(NiPoint3::ZERO),
    EndRotSpeed(NiPoint3::ZERO), fStartTime(0.0f), fEndTime(0.0f), fStartRotateTime(0.0f), fEndRotateTime(0.0f), fClipTime(0.0f),
    pRegisterInterface(0) {
}

MovementTweenerAgentFixedDelta::~MovementTweenerAgentFixedDelta() {
    if (pRegisterInterface) {
        pRegisterInterface->UnregisterInterface(IMovementSetCorrectionData::TypeString);
        pRegisterInterface->UnregisterInterface(IMovementQueryTweenerState::TypeString);
        pRegisterInterface = 0;
    }
}

void MovementTweenerAgentFixedDelta::Init(BSPathingStreamRead &) {
    State.Init();
    NormalizedRotation = NiPoint3::ZERO;
    NormalizedTranslation = NiPoint3::ZERO;
    StartVelocity = NiPoint3::ZERO;
    EndVelocity = NiPoint3::ZERO;
    StartRotSpeed = NiPoint3::ZERO;
    EndRotSpeed = NiPoint3::ZERO;
    fStartTime = 0.0f;
    fEndTime = 0.0f;
    fStartRotateTime = 0.0f;
    fEndRotateTime = 0.0f;
    fClipTime = 0.0f;
}

void MovementTweenerAgentFixedDelta::UnregisterWithController() {
    if (pRegisterInterface) {
        pRegisterInterface->UnregisterInterface(IMovementSetCorrectionData::TypeString);
        pRegisterInterface->UnregisterInterface(IMovementQueryTweenerState::TypeString);
        pRegisterInterface = 0;
    }
}

const BSFixedString &MovementTweenerAgentFixedDelta::GetAgentType() const {
    static BSFixedString typeString("Fixed Delta");
    return typeString;
}

const BSFixedString &MovementTweenerAgentFixedDelta::QClassAgentType() {
    static BSFixedString typeString("Fixed Delta");
    return typeString;
}

unsigned char MovementTweenerAgentFixedDelta::GetAgentSaveType() const {
    return 19;
}

unsigned char MovementTweenerAgentFixedDelta::QClassAgentSaveType() {
    return 19;
}

void MovementTweenerAgentFixedDelta::SetCorrectionData(const MovementCorrectionData &arCorrection) {
    SetCorrection(arCorrection.TranslationCorrection, arCorrection.RotationCorrection, arCorrection.StartVelocity,
        arCorrection.EndVelocity, arCorrection.StartRotSpeed, arCorrection.EndRotSpeed, arCorrection.fCorrectionStartTime,
        arCorrection.fCorrectionEndTime, arCorrection.fCorrectionStartRotateTime, arCorrection.fCorrectionEndRotateTime,
        arCorrection.fTotalTime);
}
