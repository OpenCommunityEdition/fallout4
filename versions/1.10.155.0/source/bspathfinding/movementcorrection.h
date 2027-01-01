#pragma once
#include "gamebryo/corelibs/nimain/nipoint3.h"

class BSPathingStreamRead;
class BSPathingStreamWrite;
class MovementCorrection;
struct IMovementState;
struct IdleResultMovementData;
struct MovementCorrectionData;

struct MovementCorrectionData {
    NiPoint3 TargetLocation;  // 0x0
    NiPoint3 TargetRotation;  // 0xc
    NiPoint3 TranslationCorrection;  // 0x18
    NiPoint3 RotationCorrection;  // 0x24
    NiPoint3 StartVelocity;  // 0x30
    NiPoint3 EndVelocity;  // 0x3c
    NiPoint3 StartRotSpeed;  // 0x48
    NiPoint3 EndRotSpeed;  // 0x54
    float fCorrectionStartTime;  // 0x60
    float fCorrectionEndTime;  // 0x64
    float fCorrectionStartRotateTime;  // 0x68
    float fCorrectionEndRotateTime;  // 0x6c
    float fTotalTime;  // 0x70
};

class MovementCorrection {
public:
    enum CORRECTION_TYPE {
        CORRECTION_TYPE_NONE,
        CORRECTION_TYPE_TARGET_POS_VEL_AND_IDLE,
        CORRECTION_TYPE_FIXED_DELTA,
        CORRECTION_TYPE_UPDATE_TO_FACE_TARGET,
    };
    MovementCorrection(const MovementCorrection & arCorrection);
    MovementCorrection();
    ~MovementCorrection();
    const MovementCorrection & operator=(const MovementCorrection & arCorrection);
    void SetupCorrectionTargetPosVelAndIdle(const IdleResultMovementData & arAnimData, const NiPoint3 & arTargetLocation, const NiPoint3 & arTargetOrientation, const NiPoint3 & arTargetVelocity, const NiPoint3 & arTargetRotSpeed);
    void SetupCorrectionFixedDelta(const IdleResultMovementData & arAnimData, const NiPoint3 & arTranslation, const NiPoint3 & arRotation);
    void SetupCorrectionUpdateToFaceTarget(const IdleResultMovementData & arAnimData, const NiPoint3 & arTargetLocation, const NiPoint3 & arTargetOrientation, const NiPoint3 & arTargetVelocity, const NiPoint3 & arTargetRotSpeed);
    void ClearCorrection();
    bool ComputeCorrection(const IMovementState & arState, MovementCorrectionData & arOutCorrection) const;
    void Write(BSPathingStreamWrite & arStream) const;
    void Read(BSPathingStreamRead & arStream);
    bool SetTargetLocation(const NiPoint3 & arTargetLocation);
    bool QHasCorrection() const { return eCorrectionType != CORRECTION_TYPE_NONE; }
    MovementCorrection::CORRECTION_TYPE QCorrectionType() const { return eCorrectionType; }
    float QCorrectionEndTime() const { return BSMAX(fCorrectionEndTime, fCorrectionEndRotateTime); }
private:
    bool ComputeCorrectionTargetPosVelAndIdle(const IMovementState & arState, MovementCorrectionData & arOutCorrection) const;
    bool ComputeCorrectionFixedDelta(const IMovementState & arState, MovementCorrectionData & arOutCorrection) const;
    static const unsigned int uiParameterCountSC;
    MovementCorrection::CORRECTION_TYPE eCorrectionType;  // 0x0
    NiPoint3 Parameters[10];  // 0x4
    float fCorrectionStartTime;  // 0x7c
    float fCorrectionEndTime;  // 0x80
    float fCorrectionStartRotateTime;  // 0x84
    float fCorrectionEndRotateTime;  // 0x88
    float fTotalTime;  // 0x8c
};
