#include "bscore/bsscraparray.h"
#include "bshavok/bhkphysicssystem.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "havok/source/common/base/container/localarray/hklocalarray.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"

void bhkPhysicsSystem::LinkObject(NiStream &arStream) {
    NiObject::LinkObject(arStream);
}

bool bhkPhysicsSystem::RegisterStreamables(NiStream &arStream) {
    return NiObject::RegisterStreamables(arStream);
}

namespace CreateNS_bhkPhysicsSystem {

NiObject *Create() {
    return bhkPhysicsSystem::CreateObject();
}

}  // namespace CreateNS_bhkPhysicsSystem

bool bhkPhysicsSystem::IsEqual(NiObject *pObject) {
    return NiObject::IsEqual(pObject);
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
