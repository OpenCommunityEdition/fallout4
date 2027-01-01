#include "havok/behavior/utilities/physics/interface/hkbcharactercontroller.h"
#include "havok/behavior/utilities/physics/interface/hkbragdollcontroller.h"
#include "havok/behavior/utilities/physics/nullphysicsinterface/hkbnullphysicsinterface.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/behavior/behavior/character/hkbcharactersetup.h"
#include "havok/source/behavior/utilities/physics/hkbphysicsbasetypes.h"
#include "havok/source/behavior/utilities/physics/interface/hkbragdollinterface.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/geometry/localframe/hklocalframe.h"
#include "havok/source/common/base/types/properties/hksimpleproperty.h"
#include "havok/source/common/serialize/util/hkrootlevelcontainer.h"

hkbRagdollInterface *hkbNullPhysicsInterface::createRagdollInterface(const hkbCharacterSetup *apHkbCharacterSetup,
                                                                     const hkRootLevelContainer &arRootLevelContainer) const {
    return 0;
}

hkbCharacterController *hkbNullPhysicsInterface::createCharacterController(const hkbCharacterControllerSetup &arHkbCharacterControllerSetup, const hkbCharacterControllerInstanceSetup &arHkbCharacterControllerInstanceSetup) const {
    return 0;
}

hkbRagdollController *hkbNullPhysicsInterface::createRagdollController(const hkbRagdollControllerSetup &arHkbRagdollControllerSetup,
                                                                       const hkbRagdollControllerInstanceSetup &arHkbRagdollControllerInstanceSetup) const {
    return 0;
}

void hkbNullPhysicsInterface::getNearbyRigidBodies(const hkVector4f &arVector4f, float afValue, unsigned int auiValue,
                                                   hkArray<hkReferencedObject *, hkContainerHeapAllocator> &arArray) const {}

void hkbNullPhysicsInterface::step(float afValue) {}

void hkbNullPhysicsInterface::setRigidBodyTransformImpl(hkReferencedObject *apReferencedObject,
                                                        const hkQsTransformf &arQsTransformf) const {}

const hkLocalFrame *hkbNullPhysicsInterface::getRigidBodyLocalFrameImpl(hkReferencedObject *apReferencedObject) const {
    return 0;
}

void hkbNullPhysicsInterface::setRigidBodyAngularVelocityImpl(hkReferencedObject *apReferencedObject, const hkVector4f &arVector4f) const {}

void hkbNullPhysicsInterface::setRigidBodyLinearVelocityImpl(hkReferencedObject *apReferencedObject, const hkVector4f &arVector4f) const {}

hkbRigidBodySetup::Type hkbNullPhysicsInterface::getRigidBodyTypeImpl(hkReferencedObject *apReferencedObject) const {
    return hkbRigidBodySetup::INVALID;
}

void hkbNullPhysicsInterface::setRigidBodyTypeImpl(hkReferencedObject *apReferencedObject, hkbRigidBodySetup::Type aeType,
                                                   hkbRagdollInterface *apHkbRagdollInterface) const {}

unsigned int hkbNullPhysicsInterface::getRigidBodyCollisionFilterInfoImpl(hkReferencedObject *apReferencedObject) const {
    return 0;
}

void hkbNullPhysicsInterface::setRigidBodyCollisionFilterInfoImpl(hkReferencedObject *apReferencedObject, unsigned int auiValue) const {}

void hkbNullPhysicsInterface::disableRigidBodyCollisionImpl(hkReferencedObject *apReferencedObject,
                                                            hkReferencedObject *apReferencedObject2, int aiValue) const {}

hkSimplePropertyValue hkbNullPhysicsInterface::getRigidBodyPropertyImpl(hkReferencedObject *apReferencedObject,
                                                                        unsigned short ausValue) const {
    return hkSimplePropertyValue(0);
}

void hkbNullPhysicsInterface::setRigidBodyPropertyImpl(hkReferencedObject *apReferencedObject, unsigned short ausValue,
                                                       hkSimplePropertyValue aSimplePropertyValue) const {}

hkReferencedObject *hkbNullPhysicsInterface::createConstraintImpl(const hkbConstraintSetup &arHkbConstraintSetup,
                                                                  const hkbConstraintInstanceSetup &arHkbConstraintInstanceSetup) {
    return 0;
}

void hkbNullPhysicsInterface::removeConstraintImpl(hkReferencedObject *apReferencedObject) {}

void hkbNullPhysicsInterface::lock() {}

void hkbNullPhysicsInterface::unlock() {}
