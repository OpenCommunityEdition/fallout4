#include "bsanimation/bsragdollutils.h"
#include "bscore/bsassert.h"
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/animation/animation/rig/hkaskeleton.h"
#include "havok/source/animation/physicsbridge/ragdoll/hknpragdoll.h"
#include "havok/source/behavior/physicsbridge/ragdoll/hkbnpragdollinterface.h"
#include "havok/source/behavior/utilities/physics/interface/hkbphysicsinterface.h"
#include "havok/source/behavior/utilities/physics/interface/hkbragdollinterface.h"

#undef BS_FILE
#define BS_FILE "BSRagdollUtils.cpp"

hkbnpRagdollScaledSkeletonClass hkbnpRagdollScaledSkeletonClass::sInstance;
hkbnpRagdollSkeletonRemapDataClass hkbnpRagdollSkeletonRemapDataClass::sInstance;
hkbnpSerializedRagdollInterfaceClass hkbnpSerializedRagdollInterfaceClass::sInstance;

hkbnpSerializedRagdollInterfaceClass::hkbnpSerializedRagdollInterfaceClass() : hkClass("hkbnpSerializedRagdollInterfaceClass", 0, 0, 0, 0,
                                                                           0, 0, 0, 0, 0, 0, 0, 0) {}

const hkClass *hkbnpSerializedRagdollInterface::getClassType() const {
    return &hkbnpSerializedRagdollInterfaceClass::sInstance;
}

hkbnpSerializedRagdollInterface::hkbnpSerializedRagdollInterface(hknpRagdollData *apRagdollData) : pRagdollData(apRagdollData) {}

bool hkbnpSerializedRagdollInterface::isInWorld() const {
    BSASSERT(36, false, "hkbnpSerializedRagdollInterface only used for serialization purposes.");
    return false;
}

hkbRagdollInterface *hkbnpSerializedRagdollInterface::clone() const {
    BSASSERT(37, false, "hkbnpSerializedRagdollInterface only used for serialization purposes.");
    return 0;
}

void hkbnpSerializedRagdollInterface::scaleBy(float afValue) {
    BSASSERT(38, false, "hkbnpSerializedRagdollInterface only used for serialization purposes.");
}

hkReferencedObject *hkbnpSerializedRagdollInterface::getRigidBodyOfBone(int aiValue) const {
    BSASSERT(39, false, "hkbnpSerializedRagdollInterface only used for serialization purposes.");
    return 0;
}

hkReferencedObject *hkbnpSerializedRagdollInterface::getConstraintOfBone(int aiValue) const {
    BSASSERT(40, false, "hkbnpSerializedRagdollInterface only used for serialization purposes.");
    return 0;
}

void hkbnpSerializedRagdollInterface::updateConstraints() {
    BSASSERT(41, false, "hkbnpSerializedRagdollInterface only used for serialization purposes.");
}

void hkbnpSerializedRagdollInterface::setSkeleton(hkaSkeleton *apHkaSkeleton) {
    BSASSERT(43, false, "hkbnpSerializedRagdollInterface only used for serialization purposes.");
}

void hkbnpSerializedRagdollInterface::getPoseWorldSpace(hkQsTransformf *apQsTransformf) const {
    BSASSERT(44, false, "hkbnpSerializedRagdollInterface only used for serialization purposes.");
}

void hkbnpSerializedRagdollInterface::setPoseWorldSpace(const hkQsTransformf *apQsTransformf) {
    BSASSERT(45, false, "hkbnpSerializedRagdollInterface only used for serialization purposes.");
}

void hkbnpSerializedRagdollInterface::addToWorld(hkbPhysicsInterface *apHkbPhysicsInterface) const {
    BSASSERT(46, false, "hkbnpSerializedRagdollInterface only used for serialization purposes.");
}

void hkbnpSerializedRagdollInterface::removeFromWorld() const {
    BSASSERT(47, false, "hkbnpSerializedRagdollInterface only used for serialization purposes.");
}

void hkbnpSerializedRagdollInterface::setRigidBodyDisabled(hkReferencedObject *apReferencedObject, bool abValue) {
    BSASSERT(48, false, "hkbnpSerializedRagdollInterface only used for serialization purposes.");
}

bool hkbnpSerializedRagdollInterface::isRigidBodyDisabled(hkReferencedObject *apReferencedObject) const {
    BSASSERT(49, false, "hkbnpSerializedRagdollInterface only used for serialization purposes.");
    return false;
}

hkResult hkbnpSerializedRagdollInterface::addRagdollToWorld(hkbPhysicsInterface *apHkbPhysicsInterface) {
    BSASSERT(50, false, "hkbnpSerializedRagdollInterface only used for serialization purposes.");
    return hkResult(HK_FAILURE);
}

void hkbnpSerializedRagdollInterface::setDisabledRigidBodiesSize(short asValue) {}

bool hkbnpSerializedRagdollInterface::isAnyRigidBodyDisabled() const {
    BSASSERT(52, false, "hkbnpSerializedRagdollInterface only used for serialization purposes.");
    return false;
}

bool hkbnpSerializedRagdollInterface::isBoneDisabled(int aiValue) const {
    BSASSERT(53, false, "hkbnpSerializedRagdollInterface only used for serialization purposes.");
    return false;
}

int hkbnpSerializedRagdollInterface::getDisabledRigidBodySize() const {
    BSASSERT(54, false, "hkbnpSerializedRagdollInterface only used for serialization purposes.");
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

namespace BSRagdollUtils {

hkbnpRagdollInterface *GetNPRagdollInterface(hkbRagdollInterface *apRagdollInterface) {
    if (apRagdollInterface) {
        if (apRagdollInterface->getClassType() == &hkbnpSerializedRagdollInterfaceClass::sInstance)
            return 0;
    }
    return static_cast<hkbnpRagdollInterface *>(apRagdollInterface);
}

}  // namespace BSRagdollUtils
