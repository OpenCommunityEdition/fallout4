#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/bsskininstance.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nicollisionobject.h"
#include "gamebryo/corelibs/nimain/nicullingprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niparticlesdata.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"
#include "gamebryo/corelibs/niparticle/bsstripparticlesystem.h"
#include "gamebryo/corelibs/niparticle/bsstrippsysdata.h"
#include "gamebryo/corelibs/niparticle/niparticlesystem.h"
#include "gamebryo/corelibs/niparticle/nipsysdata.h"

#undef BS_FILE
#define BS_FILE "BSStripParticleSystem.cpp"

BSStripParticleSystem::BSStripParticleSystem(unsigned short usMaxNumParticles, bool bHasColors, unsigned short usMaxNumSegments,
                                             float afStartCapSize, float afEndCapSize, bool abDoZPrePass, bool bWorldSpace) :
                                             NiParticleSystem(new BSStripPSysData(usMaxNumParticles, bHasColors, usMaxNumSegments,
                                             afStartCapSize, afEndCapSize, abDoZPrePass), bWorldSpace) {}

BSStripParticleSystem::BSStripParticleSystem() {
    ucType = 2;
}

void BSStripParticleSystem::OnVisible(NiCullingProcess &kCuller) {
    BSGeometry::OnVisible(kCuller);
}

NiObject *BSStripParticleSystem::CreateClone(NiCloningProcess &kCloning) {
    AutoMemContext tempMemContext(MC_GB_PARTICLES, true, BS_FILE, 64);
    BSStripParticleSystem *pkObject = new BSStripParticleSystem;
    NiParticleSystem::CopyMembers(pkObject, kCloning);
    return pkObject;
}

void BSStripParticleSystem::CopyMembers(BSStripParticleSystem *pkDest, NiCloningProcess &kCloning) {
    NiParticleSystem::CopyMembers(pkDest, kCloning);
}

namespace CreateNS_BSStripParticleSystem {

NiObject *Create() {
    return BSStripParticleSystem::CreateObject();
}

}  // namespace CreateNS_BSStripParticleSystem

void BSStripParticleSystem::LoadBinary(NiStream &kStream) {
    NiParticleSystem::LoadBinary(kStream);
}

void BSStripParticleSystem::LinkObject(NiStream &kStream) {
    NiParticleSystem::LinkObject(kStream);
}

bool BSStripParticleSystem::RegisterStreamables(NiStream &kStream) {
    return NiParticleSystem::RegisterStreamables(kStream);
}

void BSStripParticleSystem::SaveBinary(NiStream &kStream) {
    NiParticleSystem::SaveBinary(kStream);
}

bool BSStripParticleSystem::IsEqual(NiObject *pkObject) {
    return NiParticleSystem::IsEqual(pkObject);
}
