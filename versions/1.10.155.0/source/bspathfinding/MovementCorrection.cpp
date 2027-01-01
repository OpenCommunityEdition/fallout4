#include <string.h>
#include "bscore/win32/bsmemoryutility_win32.inl"
#include "bsmain/xinisetting.h"
#include "bspathfinding/imovementstate.h"
#include "bspathfinding/movementcorrection.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

SettingT<INISettingCollection> fTweeningMaxPercentSpeedDeltaSC("fTweeningMaxPercentSpeedDelta:Pathfinding", 0.2f);

MovementCorrection::MovementCorrection() : eCorrectionType(CORRECTION_TYPE_NONE), fCorrectionStartTime(0.0f), fCorrectionEndTime(0.0f),
                                       fCorrectionStartRotateTime(0.0f), fCorrectionEndRotateTime(0.0f), fTotalTime(0.0f) {}

MovementCorrection::~MovementCorrection() {}

MovementCorrection::MovementCorrection(const MovementCorrection &arCorrection) : eCorrectionType(arCorrection.eCorrectionType),
    fCorrectionStartTime(arCorrection.fCorrectionStartTime), fCorrectionEndTime(arCorrection.fCorrectionEndTime),
    fCorrectionStartRotateTime(arCorrection.fCorrectionStartRotateTime),
    fCorrectionEndRotateTime(arCorrection.fCorrectionEndRotateTime), fTotalTime(arCorrection.fTotalTime) {
    BSmemcpy(Parameters, 120, arCorrection.Parameters, 120);
}

const MovementCorrection &MovementCorrection::operator=(const MovementCorrection &arCorrection) {
    eCorrectionType = arCorrection.eCorrectionType;
    fCorrectionStartTime = arCorrection.fCorrectionStartTime;
    fCorrectionEndTime = arCorrection.fCorrectionEndTime;
    fCorrectionStartRotateTime = arCorrection.fCorrectionStartRotateTime;
    fCorrectionEndRotateTime = arCorrection.fCorrectionEndRotateTime;
    fTotalTime = arCorrection.fTotalTime;
    BSmemcpy(Parameters, 120, arCorrection.Parameters, 120);
    return *this;
}

void MovementCorrection::ClearCorrection() {
    eCorrectionType = CORRECTION_TYPE_NONE;
}

bool MovementCorrection::ComputeCorrection(const IMovementState &arState, MovementCorrectionData &arOutCorrection) const {
    switch (eCorrectionType) {
    case CORRECTION_TYPE_FIXED_DELTA:
        return ComputeCorrectionFixedDelta(arState, arOutCorrection);
    case CORRECTION_TYPE_TARGET_POS_VEL_AND_IDLE:
        return ComputeCorrectionTargetPosVelAndIdle(arState, arOutCorrection);
    case CORRECTION_TYPE_UPDATE_TO_FACE_TARGET:
        return ComputeCorrectionTargetPosVelAndIdle(arState, arOutCorrection);
    }
    return false;
}
