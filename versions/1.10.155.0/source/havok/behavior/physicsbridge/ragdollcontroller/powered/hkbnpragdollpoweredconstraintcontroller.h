#pragma once
#include "havok/behavior/utilities/physics/interface/hkbragdollcontroller.h"

class hkbnpRagdollInterface;
class hknpRagdollMotorController;
class hkpConstraintMotor;
struct hkbPoweredRagdollControlData;
struct hkbRagdollControllerData;

class hkbnpRagdollPoweredConstraintController : public hkbRagdollController {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkbnpRagdollPoweredConstraintController);
    hkbnpRagdollPoweredConstraintController(hkbnpRagdollInterface *);
    virtual ~hkbnpRagdollPoweredConstraintController();
    virtual void driveToPose(const hkbRagdollControllerData &, float);
protected:
    void updateJointMotors(const hkbPoweredRagdollControlData *, const int *, const float *);
    void setMotor(hkpConstraintMotor *, const hkbPoweredRagdollControlData &, float) const;
    hknpRagdollMotorController * m_controller;  // 0x10
};
