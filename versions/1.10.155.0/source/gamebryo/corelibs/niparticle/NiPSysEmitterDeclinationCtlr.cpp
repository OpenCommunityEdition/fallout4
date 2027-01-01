#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/nipsysemitterdeclinationctlr.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifierfloatctlr.h"

NiPSysEmitterDeclinationCtlr::NiPSysEmitterDeclinationCtlr(const char *pcModifierName) : NiPSysModifierFloatCtlr(pcModifierName) {
}

NiPSysEmitterDeclinationCtlr::NiPSysEmitterDeclinationCtlr() {
}

void NiPSysEmitterDeclinationCtlr::CopyMembers(NiPSysEmitterDeclinationCtlr *pkDest, NiCloningProcess &kCloning) {
    NiPSysModifierFloatCtlr::CopyMembers(pkDest, kCloning);
}

namespace CreateNS_NiPSysEmitterDeclinationCtlr {

NiObject * Create() {
    return NiPSysEmitterDeclinationCtlr::CreateObject();
}

}  // namespace CreateNS_NiPSysEmitterDeclinationCtlr

void NiPSysEmitterDeclinationCtlr::LoadBinary(NiStream &kStream) {
    NiPSysModifierFloatCtlr::LoadBinary(kStream);
}

void NiPSysEmitterDeclinationCtlr::LinkObject(NiStream &kStream) {
    NiPSysModifierFloatCtlr::LinkObject(kStream);
}

bool NiPSysEmitterDeclinationCtlr::RegisterStreamables(NiStream &kStream) {
    return NiPSysModifierFloatCtlr::RegisterStreamables(kStream);
}

void NiPSysEmitterDeclinationCtlr::SaveBinary(NiStream &kStream) {
    NiPSysModifierFloatCtlr::SaveBinary(kStream);
}

bool NiPSysEmitterDeclinationCtlr::IsEqual(NiObject *pkObject) {
    return NiPSysModifierFloatCtlr::IsEqual(pkObject);
}
