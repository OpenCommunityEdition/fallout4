#pragma once
#include "havok/behavior/utilities/physics/interface/hkbragdollcontroller.h"

class hkbnpRagdollInterface;
class hknpRagdollKeyFrameHierarchyController;
struct hkbRagdollControllerData;

class hkbnpRagdollRigidBodyController : public hkbRagdollController {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkbnpRagdollRigidBodyController(hkbnpRagdollInterface *);
    virtual ~hkbnpRagdollRigidBodyController();
    virtual void driveToPose(const hkbRagdollControllerData &, float);
protected:
    hknpRagdollKeyFrameHierarchyController * m_controller;  // 0x10
};
