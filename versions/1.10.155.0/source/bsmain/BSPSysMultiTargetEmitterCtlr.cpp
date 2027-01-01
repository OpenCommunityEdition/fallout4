#include "bsmain/bsmasterparticlesystem.h"
#include "bsmain/bspsysmultitargetemitterctlr.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/nipsysemitterctlr.h"

BSPSysMultiTargetEmitterCtlr::BSPSysMultiTargetEmitterCtlr(const char *pcModifierName, BSMasterParticleSystem *apMasterParticleSystem,
                                                           unsigned short ausMaxFullEmitters) : NiPSysEmitterCtlr(pcModifierName),
                                                           pMasterParticleSystem(apMasterParticleSystem),
                                                           usMaxFullEmitters(ausMaxFullEmitters) {}

BSPSysMultiTargetEmitterCtlr::BSPSysMultiTargetEmitterCtlr() : pMasterParticleSystem(0), usMaxFullEmitters(0) {}

void BSPSysMultiTargetEmitterCtlr::CopyMembers(BSPSysMultiTargetEmitterCtlr *pDest, NiCloningProcess &arCloneData) {
    NiPSysEmitterCtlr::CopyMembers(pDest, arCloneData);
    pDest->usMaxFullEmitters = usMaxFullEmitters;
}

namespace CreateNS_BSPSysMultiTargetEmitterCtlr {

NiObject *Create() {
    return BSPSysMultiTargetEmitterCtlr::CreateObject();
}

}  // namespace CreateNS_BSPSysMultiTargetEmitterCtlr

void BSPSysMultiTargetEmitterCtlr::LinkObject(NiStream &kStream) {
    NiPSysEmitterCtlr::LinkObject(kStream);
}

bool BSPSysMultiTargetEmitterCtlr::IsEqual(NiObject *pkObject) {
    return NiPSysEmitterCtlr::IsEqual(pkObject) &&
        pMasterParticleSystem == static_cast<BSPSysMultiTargetEmitterCtlr *>(pkObject)->pMasterParticleSystem &&
        usMaxFullEmitters == static_cast<BSPSysMultiTargetEmitterCtlr *>(pkObject)->usMaxFullEmitters;
}
