#pragma once
#include "havok/animation/physicsbridge/ragdoll/controller/hknpragdollcontroller.h"

class hknpRagdoll;

class hknpRagdollMotorController : public hknpRagdollController {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hknpRagdollMotorController);
    hknpRagdollMotorController(hknpRagdoll *, bool);
    virtual ~hknpRagdollMotorController();
    virtual void driveToPose();
protected:
    int updateMotors();
    bool m_motorsEnabled;  // 0x40
};
