#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/nipsysairfieldairfrictionctlr.h"
#include "gamebryo/corelibs/niparticle/nipsysairfieldmodifier.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifierctlr.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifierfloatctlr.h"

extern __declspec(thread) MEM_CONTEXT etMemContextS;

NiPSysAirFieldAirFrictionCtlr::NiPSysAirFieldAirFrictionCtlr(const char *pcModifierName) : NiPSysModifierFloatCtlr(pcModifierName) {
}

NiPSysAirFieldAirFrictionCtlr::NiPSysAirFieldAirFrictionCtlr() {
}

void NiPSysAirFieldAirFrictionCtlr::GetTargetFloatValue(float &fValue) {
    fValue = static_cast<NiPSysAirFieldModifier *>(m_pkModifier)->GetAirFriction();
}

NiObject *NiPSysAirFieldAirFrictionCtlr::CreateClone(NiCloningProcess &kCloning) {
    AutoMemContext memContext(MC_GB_PARTICLES, true, __FILE__, __LINE__);
    NiPSysAirFieldAirFrictionCtlr *pPSysAirFieldAirFrictionCtlr = new NiPSysAirFieldAirFrictionCtlr;
    NiPSysModifierFloatCtlr::CopyMembers(pPSysAirFieldAirFrictionCtlr, kCloning);
    return pPSysAirFieldAirFrictionCtlr;
}

void NiPSysAirFieldAirFrictionCtlr::CopyMembers(NiPSysAirFieldAirFrictionCtlr *pkDest, NiCloningProcess &kCloning) {
    NiPSysModifierFloatCtlr::CopyMembers(pkDest, kCloning);
}

namespace CreateNS_NiPSysAirFieldAirFrictionCtlr {

NiObject *Create() {
    return NiPSysAirFieldAirFrictionCtlr::CreateObject();
}

}  // namespace CreateNS_NiPSysAirFieldAirFrictionCtlr

void NiPSysAirFieldAirFrictionCtlr::LoadBinary(NiStream &kStream) {
    NiPSysModifierFloatCtlr::LoadBinary(kStream);
}

void NiPSysAirFieldAirFrictionCtlr::LinkObject(NiStream &kStream) {
    NiPSysModifierFloatCtlr::LinkObject(kStream);
}

bool NiPSysAirFieldAirFrictionCtlr::RegisterStreamables(NiStream &kStream) {
    return NiPSysModifierFloatCtlr::RegisterStreamables(kStream);
}

void NiPSysAirFieldAirFrictionCtlr::SaveBinary(NiStream &kStream) {
    NiPSysModifierFloatCtlr::SaveBinary(kStream);
}

bool NiPSysAirFieldAirFrictionCtlr::IsEqual(NiObject *pkObject) {
    return NiPSysModifierFloatCtlr::IsEqual(pkObject);
}
