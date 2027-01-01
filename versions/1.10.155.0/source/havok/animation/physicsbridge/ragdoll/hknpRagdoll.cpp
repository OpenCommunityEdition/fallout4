#include "havok/source/animation/animation/rig/hkaskeleton.h"
#include "havok/source/animation/physicsbridge/ragdoll/hknpragdoll.h"
#include "havok/source/common/base/container/array/hkarray.h"

hknpRagdollData::hknpRagdollData() {}

hknpRagdollData::hknpRagdollData(hkFinishLoadedObjectFlag aFinishLoadedObjectFlag) : hknpPhysicsSystemData(aFinishLoadedObjectFlag),
                                 m_skeleton(aFinishLoadedObjectFlag), m_boneToBodyMap(aFinishLoadedObjectFlag) {}

void hknpRagdollData::checkConsistency() const {}

hknpRagdoll::~hknpRagdoll() {}
