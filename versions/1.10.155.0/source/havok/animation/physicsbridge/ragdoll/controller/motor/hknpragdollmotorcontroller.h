#pragma once
#include "havok/animation/physicsbridge/ragdoll/controller/hknpragdollcontroller.h"

class hknpRagdoll;

class hknpRagdollMotorController : public hknpRagdollController {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpRagdollMotorController(hknpRagdoll *, bool);
    virtual ~hknpRagdollMotorController();
    virtual void driveToPose();
protected:
    int updateMotors();
    bool m_motorsEnabled;  // 0x40
};
