#pragma once
#include "gamebryo/corelibs/nimain/nipoint3.h"

class MovementVector;
class NiPoint3;

class MovementVector {
public:
    enum TYPE {
        EULER_ANGLES,
        DIRECTION_VECTOR,
    };
    MovementVector(const MovementVector & arVec) : EulerAngles(arVec.EulerAngles), fSpeed(arVec.fSpeed) {}
    MovementVector(MovementVector::TYPE aeType, const NiPoint3 & arVector, float afSpeed);
    MovementVector() : EulerAngles(NiPoint3::ZERO), fSpeed(0.0f) {}
    ~MovementVector() {}
    const MovementVector & operator=(const MovementVector & arVec) {
        EulerAngles = arVec.EulerAngles;
        fSpeed = arVec.fSpeed;
        return *this;
    }
    void GetDirection(NiPoint3 & arRetDirection) const;
    const NiPoint3A & QEulerAngles() const { return EulerAngles; }
    float QSpeed() const { return fSpeed; }
    void SetEulerAngles(float afPitch, float afRoll, float afHeading) {
        EulerAngles.x = afPitch;
        EulerAngles.y = afRoll;
        EulerAngles.z = afHeading;
    }
    void SetEulerAngles(const NiPoint3 & arEulerAngles) {
        EulerAngles.x = arEulerAngles.x;
        EulerAngles.y = arEulerAngles.y;
        EulerAngles.z = arEulerAngles.z;
    }
    void SetDirection(const NiPoint3 & arDirection);
    void SetSpeed(float afSpeed) { fSpeed = afSpeed; }
    void SetDirectionAndSpeed(const NiPoint3 & arDirectionAndSpeed);
    void SetDirectionAndSpeed(const NiPoint3 & arDirection, float afSpeed);
    void SetEulerAnglesAndSpeed(float afPitch, float afRoll, float afHeading, float afSpeed) {
        EulerAngles.x = afPitch;
        EulerAngles.y = afRoll;
        fSpeed = afSpeed;
        EulerAngles.z = afHeading;
    }
    void SetEulerAnglesAndSpeed(const NiPoint3 & arEulerAngles, float afSpeed) {
        EulerAngles.x = arEulerAngles.x;
        EulerAngles.y = arEulerAngles.y;
        EulerAngles.z = arEulerAngles.z;
        fSpeed = afSpeed;
    }
    void MakeVector(NiPoint3 & arRetVector) const;
private:
    NiPoint3A EulerAngles;  // 0x0
    float fSpeed;  // 0x10
};
