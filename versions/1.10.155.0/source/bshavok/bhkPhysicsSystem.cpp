#include "bscore/bsscraparray.h"
#include "bshavok/bhkphysicssystem.h"
#include "bshavok/bhkworld.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/animation/physicsbridge/ragdoll/hknpragdoll.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/localarray/hklocalarray.h"
#include "havok/source/physics/physics/dynamics/body/hknpbody.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/source/physics/physics/dynamics/constraint/hknpconstraintcinfo.h"
#include "havok/source/physics/physics/dynamics/material/hknpmaterial.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotioncinfo.h"
#include "havok/source/physics/physics/extensions/physicssystem/hknpphysicssystem.h"

namespace bhkStream { unsigned int SaveBinary(NiStream &, const void *, const hkClass &); }

hknpPhysicsSystem *bhkPhysicsSystem::CreateInstanceImpl(bhkWorld &arWorld, const hkTransformf &arInitialTransf) {
    return arWorld.CreatePhysicsSystemInstance(*spSystemData, arInitialTransf);
}

void bhkPhysicsSystem::LinkObject(NiStream &arStream) {
    NiObject::LinkObject(arStream);
}

bool bhkPhysicsSystem::RegisterStreamables(NiStream &arStream) {
    return NiObject::RegisterStreamables(arStream);
}

void bhkPhysicsSystem::SaveBinary(NiStream &arStream) {
    bhkStream::SaveBinary(arStream, spSystemData, hknpPhysicsSystemData::staticClass());
}

namespace CreateNS_bhkPhysicsSystem {

NiObject *Create() {
    return bhkPhysicsSystem::CreateObject();
}

}  // namespace CreateNS_bhkPhysicsSystem

bool bhkPhysicsSystem::IsEqual(NiObject *pObject) {
    return NiObject::IsEqual(pObject);
}

const hknpBodyCinfo &bhkPhysicsSystem::GetBodyCinfo(unsigned int auiBodyIdx) const {
    return spSystemData->m_bodyCinfos[static_cast<int>(auiBodyIdx)];
}

const hknpMotionCinfo &bhkPhysicsSystem::GetMotionCinfo(unsigned int auiMotionIdx) const {
    return spSystemData->m_motionCinfos[static_cast<int>(auiMotionIdx)];
}

const hknpMaterial &bhkPhysicsSystem::GetMaterialCinfo(unsigned int auiMaterialIdx) const {
    return spSystemData->m_materials[static_cast<int>(auiMaterialIdx)];
}

unsigned int bhkPhysicsSystem::GetNumBodies() const {
    if (spSystemData)
        return spSystemData->m_bodyCinfos.getSize();
    return 0;
}

unsigned int bhkPhysicsSystem::GetNumConstraintCinfo() const {
    if (spSystemData)
        return spSystemData->m_constraintCinfos.getSize();
    return 0;
}

unsigned int bhkPhysicsSystem::GetNumMotionCinfo() const {
    if (spSystemData)
        return spSystemData->m_motionCinfos.getSize();
    return 0;
}

const hknpConstraintCinfo &bhkPhysicsSystem::GetConstraintCinfo(unsigned int auiConstraintIdx) const {
    return spSystemData->m_constraintCinfos[static_cast<int>(auiConstraintIdx)];
}

hknpPhysicsSystemData *bhkPhysicsSystem::AccessSystemData() {
    return spSystemData;
}

bool bhkPhysicsSystem::IsSameInstance(hknpPhysicsSystem *apSystemInstance) const {
    return spSystemInstance == apSystemInstance;
}

void bhkRagdollSystem::SaveBinary(NiStream &arStream) {
    bhkStream::SaveBinary(arStream, spSystemData, hknpRagdollData::staticClass());
}

namespace CreateNS_bhkRagdollSystem {

NiObject *Create() {
    return bhkRagdollSystem::CreateObject();
}

}  // namespace CreateNS_bhkRagdollSystem

void bhkRagdollSystem::LinkObject(NiStream &arStream) {
    NiObject::LinkObject(arStream);
}

bool bhkRagdollSystem::RegisterStreamables(NiStream &arStream) {
    return NiObject::RegisterStreamables(arStream);
}

bool bhkRagdollSystem::IsEqual(NiObject *pObject) {
    return NiObject::IsEqual(pObject);
}

bhkPhysicsSystem *bhkRagdollSystem::CreateUniqueSystem(const BSScrapArray<unsigned int> &arBodyIdxA) {
    return bhkPhysicsSystem::CreateUniqueSystem(arBodyIdxA);
}

bool bhkRagdollSystem::RemoveSubSystemFromWorld(const hkLocalArray<hknpBodyId> &arBodyIdA) {
    return bhkPhysicsSystem::RemoveSubSystemFromWorld(arBodyIdA);
}
