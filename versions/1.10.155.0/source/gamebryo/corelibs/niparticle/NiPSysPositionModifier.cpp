#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifier.h"
#include "gamebryo/corelibs/niparticle/nipsyspositionmodifier.h"

NiPSysPositionModifier::NiPSysPositionModifier() {
}

void NiPSysPositionModifier::CopyMembers(NiPSysPositionModifier *pkDest, NiCloningProcess &kCloning) {
    NiPSysModifier::CopyMembers(pkDest, kCloning);
}

namespace CreateNS_NiPSysPositionModifier {

NiObject * Create() {
    return NiPSysPositionModifier::CreateObject();
}

}  // namespace CreateNS_NiPSysPositionModifier

void NiPSysPositionModifier::LoadBinary(NiStream &kStream) {
    NiPSysModifier::LoadBinary(kStream);
}

void NiPSysPositionModifier::LinkObject(NiStream &kStream) {
    NiPSysModifier::LinkObject(kStream);
}

bool NiPSysPositionModifier::RegisterStreamables(NiStream &kStream) {
    return NiPSysModifier::RegisterStreamables(kStream);
}

void NiPSysPositionModifier::SaveBinary(NiStream &kStream) {
    NiPSysModifier::SaveBinary(kStream);
}

bool NiPSysPositionModifier::IsEqual(NiObject *pkObject) {
    return NiPSysModifier::IsEqual(pkObject);
}
