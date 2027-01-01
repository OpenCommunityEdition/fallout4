#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/nipsysairfieldinheritvelocityctlr.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifierfloatctlr.h"

NiPSysAirFieldInheritVelocityCtlr::NiPSysAirFieldInheritVelocityCtlr(const char *pcModifierName) : NiPSysModifierFloatCtlr(pcModifierName) {
}

NiPSysAirFieldInheritVelocityCtlr::NiPSysAirFieldInheritVelocityCtlr() {
}

void NiPSysAirFieldInheritVelocityCtlr::CopyMembers(NiPSysAirFieldInheritVelocityCtlr *pkDest, NiCloningProcess &kCloning) {
    NiPSysModifierFloatCtlr::CopyMembers(pkDest, kCloning);
}

namespace CreateNS_NiPSysAirFieldInheritVelocityCtlr {

NiObject * Create() {
    return NiPSysAirFieldInheritVelocityCtlr::CreateObject();
}

}  // namespace CreateNS_NiPSysAirFieldInheritVelocityCtlr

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
