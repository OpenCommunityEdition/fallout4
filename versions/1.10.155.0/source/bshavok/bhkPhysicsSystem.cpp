#include "bscore/bsassert.h"
#include "bscore/bsscraparray.h"
#include "bshavok/bhkphysicssystem.h"
#include "bshavok/bhkworld.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/animation/animation/rig/hkapose.h"
#include "havok/source/animation/physicsbridge/ragdoll/hknpragdoll.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/localarray/hklocalarray.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/physics/physics/dynamics/body/hknpbody.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/source/physics/physics/dynamics/constraint/hknpconstraintcinfo.h"
#include "havok/source/physics/physics/dynamics/material/hknpmaterial.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotioncinfo.h"
#include "havok/source/physics/physics/extensions/physicssystem/hknpphysicssystem.h"

namespace bhkStream { unsigned int LoadBinary(NiStream &arStream, void *&arpData, const hkClass &arClass); }
#undef BS_FILE
#define BS_FILE "bhkPhysicsSystem.cpp"
namespace bhkStream { unsigned int SaveBinary(NiStream &, const void *, const hkClass &); }

hknpPhysicsSystem *bhkPhysicsSystem::CreateInstanceImpl(bhkWorld &arWorld, const hkTransformf &arInitialTransf) {
    return arWorld.CreatePhysicsSystemInstance(*spSystemData, arInitialTransf);
}

bool bhkPhysicsSystem::CreateInstance(bhkWorld &arWorld, const hkTransformf &arInitialTransf) {
    bool bcreated = false;
    if (!spSystemInstance.val() && spSystemData.val()) {
        spSystemInstance.setAndDontIncrementRefCount(CreateInstanceImpl(arWorld, arInitialTransf));
        bcreated = true;
    } else {
        ChangeWorld(arWorld, arInitialTransf);
    }
    return bcreated;
}

void bhkPhysicsSystem::LinkObject(NiStream &arStream) {
    NiObject::LinkObject(arStream);
}

bool bhkPhysicsSystem::RegisterStreamables(NiStream &arStream) {
    return NiObject::RegisterStreamables(arStream);
}

void bhkPhysicsSystem::SaveBinary(NiStream &arStream) {
    BSASSERT(339, spSystemData != 0, "System data should be non-null!");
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
    BSASSERT(429, spSystemData != 0, "nullptr system data found in GetBodyCinfo");
    BSASSERT(430, static_cast<unsigned int>(static_cast<int>(auiBodyIdx)) < spSystemData->m_bodyCinfos.getSize(),
        "Invalid body index passed for system data.");
    return spSystemData->m_bodyCinfos[static_cast<int>(auiBodyIdx)];
}

const hknpMotionCinfo &bhkPhysicsSystem::GetMotionCinfo(unsigned int auiMotionIdx) const {
    BSASSERT(438, spSystemData != 0, "nullptr system data found in GetBodyCinfo");
    BSASSERT(439, static_cast<unsigned int>(static_cast<int>(auiMotionIdx)) < spSystemData->m_motionCinfos.getSize(),
        "Invalid motion index passed for system data.");
    return spSystemData->m_motionCinfos[static_cast<int>(auiMotionIdx)];
}

const hknpMaterial &bhkPhysicsSystem::GetMaterialCinfo(unsigned int auiMaterialIdx) const {
    BSASSERT(447, spSystemData != 0, "nullptr system data found in GetBodyCinfo");
    BSASSERT(448, static_cast<unsigned int>(static_cast<int>(auiMaterialIdx)) < spSystemData->m_materials.getSize(),
        "Invalid material index passed for system data.");
    return spSystemData->m_materials[static_cast<int>(auiMaterialIdx)];
}

bool bhkPhysicsSystem::ContainsBodyId(hknpBodyId aBodyId) const {
    bool containsBody = false;
    if (spSystemInstance.val())
        containsBody = spSystemInstance->getBodyIds().indexOf(aBodyId) != -1;
    return containsBody;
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
    BSASSERT(616, spSystemData != 0, "nullptr system data found in GetConstraintCinfo");
    BSASSERT(617, static_cast<unsigned int>(static_cast<int>(auiConstraintIdx)) < spSystemData->m_constraintCinfos.getSize(),
        "Invalid constraint index passed for system data.");
    return spSystemData->m_constraintCinfos[static_cast<int>(auiConstraintIdx)];
}

hknpPhysicsSystemData *bhkPhysicsSystem::AccessSystemData() {
    return spSystemData;
}

bool bhkPhysicsSystem::IsSameInstance(hknpPhysicsSystem *apSystemInstance) const {
    return spSystemInstance == apSystemInstance;
}

void bhkRagdollSystem::LoadBinary(NiStream &arStream) {
    void *psystemData = 0;
    bhkStream::LoadBinary(arStream, psystemData, hknpRagdollData::staticClass());
    hknpPhysicsSystemData *fresh = static_cast<hknpPhysicsSystemData *>(psystemData);
    spSystemData.setAndDontIncrementRefCount(fresh);
}

void bhkRagdollSystem::SaveBinary(NiStream &arStream) {
    BSASSERT(673, spSystemData != 0, "System data should be non-null!");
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

hknpPhysicsSystem *bhkRagdollSystem::CreateInstanceImpl(bhkWorld &arWorld, const hkTransformf &arInitialTransf) {
    return arWorld.CreateRagdollInstance(*static_cast<hknpRagdollData *>(spSystemData.val()), arInitialTransf);
}

bhkPhysicsSystem *bhkRagdollSystem::CreateUniqueSystem(const BSScrapArray<unsigned int> &arBodyIdxA) {
    return bhkPhysicsSystem::CreateUniqueSystem(arBodyIdxA);
}

bool bhkRagdollSystem::RemoveSubSystemFromWorld(const hkLocalArray<hknpBodyId> &arBodyIdA) {
    return bhkPhysicsSystem::RemoveSubSystemFromWorld(arBodyIdA);
}

bool bhkRagdollSystem::GetPoseWorldSpace(hkaPose &arPoseOut) const {
    hknpRagdoll *pragdoll = static_cast<hknpRagdoll *>(spSystemInstance.val());
    if (pragdoll) {
        pragdoll->getPoseWorldSpace(arPoseOut.accessUnsyncedPoseModelSpace().begin());
        return true;
    }
    return false;
}
