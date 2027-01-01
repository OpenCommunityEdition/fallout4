#include "bsanimation/bsragdollutils.h"
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/animation/animation/rig/hkaskeleton.h"
#include "havok/source/animation/physicsbridge/ragdoll/hknpragdoll.h"
#include "havok/source/behavior/utilities/physics/interface/hkbphysicsinterface.h"
#include "havok/source/behavior/utilities/physics/interface/hkbragdollinterface.h"

hkbnpSerializedRagdollInterfaceClass::hkbnpSerializedRagdollInterfaceClass() : hkClass("hkbnpSerializedRagdollInterfaceClass", 0, 0, 0, 0,
                                                                           0, 0, 0, 0, 0, 0, 0, 0) {}

const hkClass *hkbnpSerializedRagdollInterface::getClassType() const {
    return &hkbnpSerializedRagdollInterfaceClass::sInstance;
}

hkbnpSerializedRagdollInterface::hkbnpSerializedRagdollInterface(hknpRagdollData *apRagdollData) : pRagdollData(apRagdollData) {}

bool hkbnpSerializedRagdollInterface::isInWorld() const {
    return false;
}

hkbRagdollInterface *hkbnpSerializedRagdollInterface::clone() const {
    return 0;
}

void hkbnpSerializedRagdollInterface::scaleBy(float afValue) {}

hkReferencedObject *hkbnpSerializedRagdollInterface::getRigidBodyOfBone(int aiValue) const {
    return 0;
}

hkReferencedObject *hkbnpSerializedRagdollInterface::getConstraintOfBone(int aiValue) const {
    return 0;
}

void hkbnpSerializedRagdollInterface::updateConstraints() {}

void hkbnpSerializedRagdollInterface::setSkeleton(hkaSkeleton *apHkaSkeleton) {}

void hkbnpSerializedRagdollInterface::getPoseWorldSpace(hkQsTransformf *apQsTransformf) const {}

void hkbnpSerializedRagdollInterface::setPoseWorldSpace(const hkQsTransformf *apQsTransformf) {}

void hkbnpSerializedRagdollInterface::addToWorld(hkbPhysicsInterface *apHkbPhysicsInterface) const {}

void hkbnpSerializedRagdollInterface::removeFromWorld() const {}

void hkbnpSerializedRagdollInterface::setRigidBodyDisabled(hkReferencedObject *apReferencedObject, bool abValue) {}

bool hkbnpSerializedRagdollInterface::isRigidBodyDisabled(hkReferencedObject *apReferencedObject) const {
    return false;
}

hkResult hkbnpSerializedRagdollInterface::addRagdollToWorld(hkbPhysicsInterface *apHkbPhysicsInterface) {
    return hkResult(HK_FAILURE);
}

void hkbnpSerializedRagdollInterface::setDisabledRigidBodiesSize(short asValue) {}

bool hkbnpSerializedRagdollInterface::isAnyRigidBodyDisabled() const {
    return false;
}

bool hkbnpSerializedRagdollInterface::isBoneDisabled(int aiValue) const {
    return false;
}

int hkbnpSerializedRagdollInterface::getDisabledRigidBodySize() const {
    return 0;
}

hkbnpRagdollSkeletonRemapDataClass::hkbnpRagdollSkeletonRemapDataClass() : hkClass("hkbnpRagdollSkeletonRemapDataClass", 0, 0, 0, 0, 0, 0,
                                                                       0, 0, 0, 0, 0, 0) {}

const hkClass *hkbnpRagdollSkeletonRemapData::getClassType() const {
    return &hkbnpRagdollSkeletonRemapDataClass::sInstance;
}

hkbnpRagdollScaledSkeletonClass::hkbnpRagdollScaledSkeletonClass() : hkClass("hkbnpRagdollScaledSkeletonClass", 0, 0, 0, 0, 0, 0, 0, 0, 0,
                                                                 0, 0, 0) {}

const hkClass *hkbnpRagdollScaledSkeleton::getClassType() const {
    return &hkbnpRagdollScaledSkeletonClass::sInstance;
}

hkbnpRagdollScaledSkeleton::hkbnpRagdollScaledSkeleton(float afScale) : fScale(afScale) {}
