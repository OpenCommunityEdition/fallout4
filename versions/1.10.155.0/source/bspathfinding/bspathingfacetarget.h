#pragma once
#include "gamebryo/corelibs/nimain/nipoint3.h"

class BSPathingStreamRead;
class BSPathingStreamWrite;
class NiPoint3A;
struct BSPathingFaceTarget;
struct IMovementState;

struct BSPathingFaceTarget {
    enum FACE_TARGET_TYPE {
        FACE_TARGET_NONE,
        FACE_TARGET_ANGLE,
        FACE_TARGET_POINT,
        FACE_TARGET_POINT_HEADING,
    };
    BSPathingFaceTarget(float afAngle, float afToleranceCCW, float afToleranceCW) :
        eType(FACE_TARGET_ANGLE),
        Point(NiPoint3::INFINITY_POINT3),
        fAngle(afAngle),
        fAngleToleranceCCW(afToleranceCCW),
        fAngleToleranceCW(afToleranceCW) {
    }
    BSPathingFaceTarget(const NiPoint3 & arPoint, float afToleranceCCW, float afToleranceCW, bool abHeadingOnly);
    BSPathingFaceTarget(const BSPathingFaceTarget &);
    BSPathingFaceTarget() :
        eType(FACE_TARGET_NONE),
        Point(NiPoint3::INFINITY_POINT3),
        fAngle(0.0f),
        fAngleToleranceCCW(FLT_MAX),
        fAngleToleranceCW(FLT_MAX) {
    }
    const BSPathingFaceTarget & operator=(const BSPathingFaceTarget & arTarget) {
        eType = arTarget.eType;
        fAngle = arTarget.fAngle;
        Point.x = arTarget.Point.x;
        Point.y = arTarget.Point.y;
        Point.z = arTarget.Point.z;
        fAngleToleranceCCW = arTarget.fAngleToleranceCCW;
        fAngleToleranceCW = arTarget.fAngleToleranceCW;
        return *this;
    }
    void Write(BSPathingStreamWrite & arStream) const;
    void Read(BSPathingStreamRead & arStream);
    bool HasFaceTarget() const;
    void ComputeTargetAngle(const NiPoint3A & arSourceLocationC, const NiPoint3A & arSourceOrientationC, const NiPoint3A & arActorLocationC, const NiPoint3A & arActorEulerC, NiPoint3 & arRetAngle, bool abAllowRoll) const;
    void ComputeTargetAngle(const IMovementState & arState, NiPoint3 & arRetAngle) const;
    bool IsWithinTolerance(const IMovementState & arState) const;
    BSPathingFaceTarget::FACE_TARGET_TYPE eType;  // 0x0
    NiPoint3 Point;  // 0x4
    float fAngle;  // 0x10
    float fAngleToleranceCCW;  // 0x14
    float fAngleToleranceCW;  // 0x18
};
