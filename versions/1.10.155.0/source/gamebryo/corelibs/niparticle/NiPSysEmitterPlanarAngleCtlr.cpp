#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/nipsysemitterplanaranglectlr.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifierfloatctlr.h"

NiPSysEmitterPlanarAngleCtlr::NiPSysEmitterPlanarAngleCtlr(const char *pcModifierName) : NiPSysModifierFloatCtlr(pcModifierName) {
}

NiPSysEmitterPlanarAngleCtlr::NiPSysEmitterPlanarAngleCtlr() {
}

void NiPSysEmitterPlanarAngleCtlr::CopyMembers(NiPSysEmitterPlanarAngleCtlr *pkDest, NiCloningProcess &kCloning) {
    NiPSysModifierFloatCtlr::CopyMembers(pkDest, kCloning);
}

namespace CreateNS_NiPSysEmitterPlanarAngleCtlr {

NiObject * Create() {
    return NiPSysEmitterPlanarAngleCtlr::CreateObject();
}

}  // namespace CreateNS_NiPSysEmitterPlanarAngleCtlr

void NiPSysEmitterPlanarAngleCtlr::LoadBinary(NiStream &kStream) {
    NiPSysModifierFloatCtlr::LoadBinary(kStream);
}

void NiPSysEmitterPlanarAngleCtlr::LinkObject(NiStream &kStream) {
    NiPSysModifierFloatCtlr::LinkObject(kStream);
}

bool NiPSysEmitterPlanarAngleCtlr::RegisterStreamables(NiStream &kStream) {
    return NiPSysModifierFloatCtlr::RegisterStreamables(kStream);
}

void NiPSysEmitterPlanarAngleCtlr::SaveBinary(NiStream &kStream) {
    NiPSysModifierFloatCtlr::SaveBinary(kStream);
}

bool NiPSysEmitterPlanarAngleCtlr::IsEqual(NiObject *pkObject) {
    return NiPSysModifierFloatCtlr::IsEqual(pkObject);
}
