#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"
#include "gamebryo/corelibs/niparticle/niparticlesystem.h"
#include "gamebryo/corelibs/niparticle/nipsysupdatectlr.h"

extern __declspec(thread) MEM_CONTEXT etMemContextS;

NiPSysUpdateCtlr::NiPSysUpdateCtlr() {
    m_fLoKeyTime = 0.0f;
    m_fHiKeyTime = 0.0f;
}

bool NiPSysUpdateCtlr::TargetIsRequiredType() const {
    NiObjectNET *child = m_pkTarget;
    if (!child)
        return false;
    NiRTTI *pkTmp = const_cast<NiRTTI *>(child->GetRTTI());
    if (!pkTmp)
        return false;
    do {
        if (pkTmp == &NiParticleSystem::ms_RTTI)
            return true;
        pkTmp = const_cast<NiRTTI *>(pkTmp->GetBaseRTTI());
    } while (pkTmp);
    return false;
}

NiObject *NiPSysUpdateCtlr::CreateClone(NiCloningProcess &kCloning) {
    AutoMemContext tempMemContext6(MC_GB_PARTICLES, false, __FILE__, __LINE__);
    NiPSysUpdateCtlr *pkObject = new NiPSysUpdateCtlr;
    NiTimeController::CopyMembers(pkObject, kCloning);
    return pkObject;
}

void NiPSysUpdateCtlr::CopyMembers(NiPSysUpdateCtlr *pkDest, NiCloningProcess &kCloning) {
    NiTimeController::CopyMembers(pkDest, kCloning);
}

namespace CreateNS_NiPSysUpdateCtlr {

NiObject *Create() {
    return NiPSysUpdateCtlr::CreateObject();
}

}  // namespace CreateNS_NiPSysUpdateCtlr

NiObject *NiPSysUpdateCtlr::CreateObject() {
    AutoMemContext memContext(MC_GB_PARTICLES, true, __FILE__, __LINE__);
    return new NiPSysUpdateCtlr;
}

void NiPSysUpdateCtlr::LoadBinary(NiStream &kStream) {
    NiTimeController::LoadBinary(kStream);
}

void NiPSysUpdateCtlr::LinkObject(NiStream &kStream) {
    NiTimeController::LinkObject(kStream);
}

bool NiPSysUpdateCtlr::RegisterStreamables(NiStream &kStream) {
    return NiTimeController::RegisterStreamables(kStream);
}

void NiPSysUpdateCtlr::SaveBinary(NiStream &kStream) {
    NiTimeController::SaveBinary(kStream);
}

bool NiPSysUpdateCtlr::IsEqual(NiObject *pkObject) {
    return NiTimeController::IsEqual(pkObject);
}
