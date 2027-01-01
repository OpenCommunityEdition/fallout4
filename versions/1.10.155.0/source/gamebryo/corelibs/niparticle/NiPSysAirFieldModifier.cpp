#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/nipsysairfieldmodifier.h"
#include "gamebryo/corelibs/niparticle/nipsysfieldmodifier.h"

namespace CreateNS_NiPSysAirFieldModifier {

NiObject * Create() {
    return NiPSysAirFieldModifier::CreateObject();
}

}  // namespace CreateNS_NiPSysAirFieldModifier

void NiPSysAirFieldModifier::LinkObject(NiStream &kStream) {
    NiPSysFieldModifier::LinkObject(kStream);
}

bool NiPSysAirFieldModifier::RegisterStreamables(NiStream &kStream) {
    return NiPSysFieldModifier::RegisterStreamables(kStream);
}

bool NiPSysAirFieldModifier::IsEqual(NiObject *pkObject) {
    return NiPSysFieldModifier::IsEqual(pkObject) && static_cast<NiPSysAirFieldModifier *>(pkObject)->m_kDirection.x == m_kDirection.x
        && static_cast<NiPSysAirFieldModifier *>(pkObject)->m_kDirection.y == m_kDirection.y
            && static_cast<NiPSysAirFieldModifier *>(pkObject)->m_kDirection.z == m_kDirection.z;
}
