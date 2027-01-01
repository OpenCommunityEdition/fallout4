#include "bscore/bstarray.h"
#include "bsmain/bsmasterparticlesystem.h"
#include "bsmain/bsmasterparticlesystem.local.h"
#include "bsshader/bsshadermanager.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicamera.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/niparticles.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitransform.h"

void BSMasterParticleSystem::SetMaxEmitterObj(unsigned short ausMaxEmitterObj) {
    usMaxEmitterObj = ausMaxEmitterObj;
}

namespace {

FindNiParticlesFunctor::FindNiParticlesFunctor(BSTArray<NiParticles *, BSTArrayHeapAllocator> &arParticlesA) : rParticlesA(arParticlesA) {}

SortFunctor::SortFunctor() : kCameraLoc(BSShaderManager::spMainCamera->GetWorldTransform().m_Translate) {}

}  // namespace

void BSMasterParticleSystem::CopyMembers(BSMasterParticleSystem *apDest, NiCloningProcess &arCloneData) {
    NiNode::CopyMembers(apDest, arCloneData);
    apDest->usMaxEmitterObj = usMaxEmitterObj;
}

namespace CreateNS_BSMasterParticleSystem {

NiObject *Create() {
    return BSMasterParticleSystem::CreateObject();
}

}  // namespace CreateNS_BSMasterParticleSystem

void BSMasterParticleSystem::PostLinkObject(NiStream &kStream) {
    NiObjectNET::PostLinkObject(kStream);
}

bool BSMasterParticleSystem::RegisterStreamables(NiStream &kStream) {
    if (!NiNode::RegisterStreamables(kStream))
        return false;
    for (unsigned int j = 0; j < ChildParticles.QSize(); ++j) {
        if (ChildParticles[j])
            ChildParticles[j]->RegisterStreamables(kStream);
    }
    return true;
}

bool BSMasterParticleSystem::IsEqual(NiObject *apObject) {
    return false;
}
