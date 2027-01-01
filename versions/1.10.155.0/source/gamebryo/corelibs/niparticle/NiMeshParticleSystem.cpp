#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nimain/bsskininstance.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nicollisionobject.h"
#include "gamebryo/corelibs/nimain/nicullingprocess.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niparticles.h"
#include "gamebryo/corelibs/nimain/niparticlesdata.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"
#include "gamebryo/corelibs/niparticle/nimeshparticlesystem.h"
#include "gamebryo/corelibs/niparticle/nimeshpsysdata.h"
#include "gamebryo/corelibs/niparticle/niparticlesystem.h"

NiMeshParticleSystem::NiMeshParticleSystem(unsigned short usMaxNumParticles, bool bHasColors, bool bHasRotations, bool bWorldSpace,
    unsigned int uiPoolSize, unsigned int uiNumGenerations,
    bool bFillPoolsOnLoad) : NiParticleSystem(new NiMeshPSysData(usMaxNumParticles, bHasColors, bHasRotations, uiPoolSize,
    uiNumGenerations, bFillPoolsOnLoad), bWorldSpace) {
    m_fTime = 0.0f;
    m_bUpdateControllers = true;
}

NiMeshParticleSystem::NiMeshParticleSystem() {
    m_fTime = 0.0f;
    m_bUpdateControllers = true;
}

void NiMeshParticleSystem::OnVisible(NiCullingProcess &kCuller) {
    static_cast<NiMeshPSysData *>(m_spModelData.getPtr())->GetContainerNode()->OnVisible(kCuller);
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
