#include "bsmain/bsmasterparticlesystem.h"
#include "bsmain/bspsysmultitargetemitterctlr.h"
#include "gamebryo/corelibs/nianimation/niinterpolator.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/nipsysemitterctlr.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

BSPSysMultiTargetEmitterCtlr::BSPSysMultiTargetEmitterCtlr(const char *pcModifierName, BSMasterParticleSystem *apMasterParticleSystem,
                                                           unsigned short ausMaxFullEmitters) : NiPSysEmitterCtlr(pcModifierName),
                                                           pMasterParticleSystem(apMasterParticleSystem),
                                                           usMaxFullEmitters(ausMaxFullEmitters) {}

BSPSysMultiTargetEmitterCtlr::BSPSysMultiTargetEmitterCtlr() : pMasterParticleSystem(0), usMaxFullEmitters(0) {}

BSPSysMultiTargetEmitterCtlr::~BSPSysMultiTargetEmitterCtlr() {
    pMasterParticleSystem = 0;
}

void BSPSysMultiTargetEmitterCtlr::CopyMembers(BSPSysMultiTargetEmitterCtlr *pDest, NiCloningProcess &arCloneData) {
    NiPSysEmitterCtlr::CopyMembers(pDest, arCloneData);
    pDest->usMaxFullEmitters = usMaxFullEmitters;
}

namespace CreateNS_BSPSysMultiTargetEmitterCtlr {

NiObject *Create() {
    return BSPSysMultiTargetEmitterCtlr::CreateObject();
}

}  // namespace CreateNS_BSPSysMultiTargetEmitterCtlr

void BSPSysMultiTargetEmitterCtlr::LoadBinary(NiStream &kStream) {
    NiPSysEmitterCtlr::LoadBinary(kStream);
    NiStreamLoadBinary(kStream, usMaxFullEmitters);
    if (usMaxFullEmitters < 1)
        usMaxFullEmitters = 1;
    pMasterParticleSystem = static_cast<BSMasterParticleSystem *>(kStream.ResolveLinkID());
}

void BSPSysMultiTargetEmitterCtlr::LinkObject(NiStream &kStream) {
    NiPSysEmitterCtlr::LinkObject(kStream);
}

void BSPSysMultiTargetEmitterCtlr::SaveBinary(NiStream &kStream) {
    NiPSysEmitterCtlr::SaveBinary(kStream);
    NiStreamSaveBinary(kStream, usMaxFullEmitters);
    kStream.SaveLinkID(pMasterParticleSystem);
}

bool BSPSysMultiTargetEmitterCtlr::IsEqual(NiObject *pkObject) {
    return NiPSysEmitterCtlr::IsEqual(pkObject) &&
        pMasterParticleSystem == static_cast<BSPSysMultiTargetEmitterCtlr *>(pkObject)->pMasterParticleSystem &&
        usMaxFullEmitters == static_cast<BSPSysMultiTargetEmitterCtlr *>(pkObject)->usMaxFullEmitters;
}
