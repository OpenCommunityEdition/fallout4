#include "havok/animation/physicsbridge/ragdoll/controller/hknpragdollcontroller.h"
#include "havok/animation/physicsbridge/ragdoll/controller/motor/hknpragdollmotorcontroller.h"
#include "havok/source/animation/physicsbridge/ragdoll/hknpragdoll.h"

hknpRagdollMotorController::hknpRagdollMotorController(hknpRagdoll *apHknpRagdoll, bool abValue) : hknpRagdollController(apHknpRagdoll,
                                                       abValue), m_motorsEnabled(true) {}

hknpRagdollMotorController::~hknpRagdollMotorController() {
    m_strength = 0.0f;
    m_motorsEnabled = true;
    updateMotors();
}
