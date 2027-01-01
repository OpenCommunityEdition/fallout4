#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifier.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifieractivectlr.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifierboolctlr.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifierctlr.h"

void NiPSysModifierActiveCtlr::GetTargetBoolValue(bool &bValue) {
    bValue = m_pkModifier->GetActive();
}

void NiPSysModifierActiveCtlr::CopyMembers(NiPSysModifierActiveCtlr *pkDest, NiCloningProcess &kCloning) {
    NiPSysModifierBoolCtlr::CopyMembers(pkDest, kCloning);
}

namespace CreateNS_NiPSysModifierActiveCtlr {

NiObject * Create() {
    return NiPSysModifierActiveCtlr::CreateObject();
}

}  // namespace CreateNS_NiPSysModifierActiveCtlr

void NiPSysModifierActiveCtlr::LoadBinary(NiStream &kStream) {
    NiPSysModifierBoolCtlr::LoadBinary(kStream);
}

void NiPSysModifierActiveCtlr::LinkObject(NiStream &kStream) {
    NiPSysModifierBoolCtlr::LinkObject(kStream);
}
