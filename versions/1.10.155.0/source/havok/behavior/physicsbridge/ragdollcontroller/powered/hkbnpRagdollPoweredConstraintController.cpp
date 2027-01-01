#include "havok/animation/physicsbridge/ragdoll/controller/motor/hknpragdollmotorcontroller.h"
#include "havok/behavior/physicsbridge/ragdollcontroller/powered/hkbnpragdollpoweredconstraintcontroller.h"

hkbnpRagdollPoweredConstraintController::~hkbnpRagdollPoweredConstraintController() {
    delete m_controller;
}
