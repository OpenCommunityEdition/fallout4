#pragma once
#include "havok/behavior/utilities/physics/interface/hkbragdollcontroller.h"

class hkbnpRagdollInterface;
class hknpRagdollKeyFrameHierarchyController;
struct hkbRagdollControllerData;

class hkbnpRagdollRigidBodyController : public hkbRagdollController {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkbnpRagdollRigidBodyController);
    hkbnpRagdollRigidBodyController(hkbnpRagdollInterface *);
    virtual ~hkbnpRagdollRigidBodyController();
    virtual void driveToPose(const hkbRagdollControllerData &, float);
protected:
    hknpRagdollKeyFrameHierarchyController * m_controller;  // 0x10
};
