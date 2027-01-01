#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/source/animation/animation/rig/hkabone.h"
#include "havok/source/animation/animation/rig/hkaskeleton.h"
#include "havok/source/animation/physicsbridge/ragdoll/hknpragdoll.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/physics/physics/dynamics/world/hknpworld.h"
#include "havok/source/physics/physics/extensions/physicssystem/hknpphysicssystem.h"

hknpRagdollData::hknpRagdollData() {}

hknpRagdollData::hknpRagdollData(hkFinishLoadedObjectFlag aFinishLoadedObjectFlag) : hknpPhysicsSystemData(aFinishLoadedObjectFlag),
                                 m_skeleton(aFinishLoadedObjectFlag), m_boneToBodyMap(aFinishLoadedObjectFlag) {}

void hknpRagdollData::checkConsistency() const {}

hknpRagdoll::hknpRagdoll(const hknpRagdollData *data, hknpWorld *world, const hkTransformf &transform,
    hknpWorld::AdditionMode additionMode, hkFlags<hknpWorld::AdditionFlagsEnum, unsigned char> additionFlags,
    hknpPhysicsSystem::Flags flags) : hknpPhysicsSystem(data, world, transform, additionMode, additionFlags, flags),
    m_skeleton(data->m_skeleton) {
    m_boneToBodyMap = data->m_boneToBodyMap;
}

hknpRagdoll::~hknpRagdoll() {}

void hknpRagdoll::getPoseWorldSpace(hkQsTransformf *apArg2) const {
    const_cast<hknpRagdoll *>(this)->getPoseWorldSpace(apArg2,
        *reinterpret_cast<const hkQsTransformf *>(hkQsTransformf_identityStorage), 0);
}

void hknpRagdoll::getPoseModelSpace(hkQsTransformf *poseModelSpaceOut, const hkQsTransformf &worldFromModel) const {
    getPoseWorldSpace(poseModelSpaceOut);
    int numBones = m_skeleton->m_bones.getSize();
    hkQsTransformf modelFromWorld;
    modelFromWorld.setInverse(worldFromModel);
    for (int i = 0; i < numBones; ++i)
        poseModelSpaceOut[i].setMul(modelFromWorld, poseModelSpaceOut[i]);
}
