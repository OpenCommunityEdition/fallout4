#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/nimeshparticlesystem.h"
#include "gamebryo/corelibs/niparticle/niparticlesystem.h"

NiMeshParticleSystem::NiMeshParticleSystem() {
    m_fTime = 0.0f;
    m_bUpdateControllers = true;
}

void NiMeshParticleSystem::CopyMembers(NiMeshParticleSystem *pkDest, NiCloningProcess &kCloning) {
    NiParticleSystem::CopyMembers(pkDest, kCloning);
    pkDest->m_fTime = m_fTime;
    pkDest->m_bUpdateControllers = m_bUpdateControllers;
}

namespace CreateNS_NiMeshParticleSystem {

NiObject *Create() {
    return NiMeshParticleSystem::CreateObject();
}

}  // namespace CreateNS_NiMeshParticleSystem

void NiMeshParticleSystem::LoadBinary(NiStream &kStream) {
    NiParticleSystem::LoadBinary(kStream);
}

void NiMeshParticleSystem::LinkObject(NiStream &kStream) {
    NiParticleSystem::LinkObject(kStream);
}

bool NiMeshParticleSystem::RegisterStreamables(NiStream &kStream) {
    return NiParticleSystem::RegisterStreamables(kStream);
}

void NiMeshParticleSystem::SaveBinary(NiStream &kStream) {
    NiParticleSystem::SaveBinary(kStream);
}

bool NiMeshParticleSystem::IsEqual(NiObject *pkObject) {
    return NiParticleSystem::IsEqual(pkObject);
}
