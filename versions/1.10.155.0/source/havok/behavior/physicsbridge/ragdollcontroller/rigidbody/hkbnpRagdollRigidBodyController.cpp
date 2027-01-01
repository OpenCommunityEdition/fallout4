#include "havok/animation/physicsbridge/ragdoll/controller/keyframehierarchy/hknpragdollkeyframehierarchycontroller.h"
#include "havok/behavior/physicsbridge/ragdollcontroller/rigidbody/hkbnpragdollrigidbodycontroller.h"
#include "havok/behavior/physicsbridge/ragdollcontroller/rigidbody/hkbnpragdollrigidbodycontroller.local.h"
#include "havok/source/animation/physicsbridge/ragdoll/hknpragdoll.h"
#include "havok/source/physics/physics/dynamics/world/hknpworld.h"

namespace {

RagdollKeyFrameHierarchyController::RagdollKeyFrameHierarchyController(hknpRagdoll *apHknpRagdoll, hknpWorld *apHknpWorld) :
                                                                       hknpRagdollKeyFrameHierarchyController(apHknpRagdoll, apHknpWorld,
                                                                       false) {}

}  // namespace

hkbnpRagdollRigidBodyController::~hkbnpRagdollRigidBodyController() {
    delete m_controller;
}
