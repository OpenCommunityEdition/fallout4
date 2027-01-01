#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/nipsysinitialrotanglectlr.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifierfloatctlr.h"

NiPSysInitialRotAngleCtlr::NiPSysInitialRotAngleCtlr(const char *pcModifierName) : NiPSysModifierFloatCtlr(pcModifierName) {
}

NiPSysInitialRotAngleCtlr::NiPSysInitialRotAngleCtlr() {
}

namespace CreateNS_NiPSysInitialRotAngleCtlr {

NiObject * Create() {
    return NiPSysInitialRotAngleCtlr::CreateObject();
}

}  // namespace CreateNS_NiPSysInitialRotAngleCtlr

void NiPSysInitialRotAngleCtlr::LoadBinary(NiStream &kStream) {
    NiPSysModifierFloatCtlr::LoadBinary(kStream);
}

void NiPSysInitialRotAngleCtlr::LinkObject(NiStream &kStream) {
    NiPSysModifierFloatCtlr::LinkObject(kStream);
}

bool NiPSysInitialRotAngleCtlr::RegisterStreamables(NiStream &kStream) {
    return NiPSysModifierFloatCtlr::RegisterStreamables(kStream);
}

void NiPSysInitialRotAngleCtlr::SaveBinary(NiStream &kStream) {
    NiPSysModifierFloatCtlr::SaveBinary(kStream);
}

bool NiPSysInitialRotAngleCtlr::IsEqual(NiObject *pkObject) {
    return NiPSysModifierFloatCtlr::IsEqual(pkObject);
}
