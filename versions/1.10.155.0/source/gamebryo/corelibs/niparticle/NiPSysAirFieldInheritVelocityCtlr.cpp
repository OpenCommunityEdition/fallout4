#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/nipsysairfieldinheritvelocityctlr.h"
#include "gamebryo/corelibs/niparticle/nipsysairfieldmodifier.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifierctlr.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifierfloatctlr.h"

extern __declspec(thread) MEM_CONTEXT etMemContextS;

NiPSysAirFieldInheritVelocityCtlr::NiPSysAirFieldInheritVelocityCtlr(const char *pcModifierName) : NiPSysModifierFloatCtlr(pcModifierName) {
}

NiPSysAirFieldInheritVelocityCtlr::NiPSysAirFieldInheritVelocityCtlr() {
}

void NiPSysAirFieldInheritVelocityCtlr::GetTargetFloatValue(float &fValue) {
    fValue = static_cast<NiPSysAirFieldModifier *>(m_pkModifier)->GetInheritVelocity();
}

NiObject *NiPSysAirFieldInheritVelocityCtlr::CreateClone(NiCloningProcess &kCloning) {
    AutoMemContext memContext(MC_GB_PARTICLES, true, __FILE__, __LINE__);
    NiPSysAirFieldInheritVelocityCtlr *pPSysAirFieldInheritVelocityCtlr = new NiPSysAirFieldInheritVelocityCtlr;
    NiPSysModifierFloatCtlr::CopyMembers(pPSysAirFieldInheritVelocityCtlr, kCloning);
    return pPSysAirFieldInheritVelocityCtlr;
}

void NiPSysAirFieldInheritVelocityCtlr::CopyMembers(NiPSysAirFieldInheritVelocityCtlr *pkDest, NiCloningProcess &kCloning) {
    NiPSysModifierFloatCtlr::CopyMembers(pkDest, kCloning);
}

namespace CreateNS_NiPSysAirFieldInheritVelocityCtlr {

NiObject *Create() {
    return NiPSysAirFieldInheritVelocityCtlr::CreateObject();
}

}  // namespace CreateNS_NiPSysAirFieldInheritVelocityCtlr

NiObject *NiPSysAirFieldInheritVelocityCtlr::CreateObject() {
    AutoMemContext tempMemContext7(MC_GB_PARTICLES, false, __FILE__, __LINE__);
    NiObject *pObject;
    pObject = new NiPSysAirFieldInheritVelocityCtlr;
    return pObject;
}

void NiPSysAirFieldInheritVelocityCtlr::LoadBinary(NiStream &kStream) {
    NiPSysModifierFloatCtlr::LoadBinary(kStream);
}

void NiPSysAirFieldInheritVelocityCtlr::LinkObject(NiStream &kStream) {
    NiPSysModifierFloatCtlr::LinkObject(kStream);
}

bool NiPSysAirFieldInheritVelocityCtlr::RegisterStreamables(NiStream &kStream) {
    return NiPSysModifierFloatCtlr::RegisterStreamables(kStream);
}

void NiPSysAirFieldInheritVelocityCtlr::SaveBinary(NiStream &kStream) {
    NiPSysModifierFloatCtlr::SaveBinary(kStream);
}

bool NiPSysAirFieldInheritVelocityCtlr::IsEqual(NiObject *pkObject) {
    return NiPSysModifierFloatCtlr::IsEqual(pkObject);
}
