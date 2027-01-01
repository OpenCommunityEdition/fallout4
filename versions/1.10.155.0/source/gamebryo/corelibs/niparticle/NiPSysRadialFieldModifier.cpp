#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/nipsysfieldmodifier.h"
#include "gamebryo/corelibs/niparticle/nipsysradialfieldmodifier.h"

NiPSysRadialFieldModifier::NiPSysRadialFieldModifier() {
    m_fRadialType = 0.0f;
}

namespace CreateNS_NiPSysRadialFieldModifier {

NiObject * Create() {
    return NiPSysRadialFieldModifier::CreateObject();
}

}  // namespace CreateNS_NiPSysRadialFieldModifier

void NiPSysRadialFieldModifier::LinkObject(NiStream &kStream) {
    NiPSysFieldModifier::LinkObject(kStream);
}

bool NiPSysRadialFieldModifier::RegisterStreamables(NiStream &kStream) {
    return NiPSysFieldModifier::RegisterStreamables(kStream);
}

bool NiPSysRadialFieldModifier::IsEqual(NiObject *pkObject) {
    if (!NiPSysFieldModifier::IsEqual(pkObject))
        return false;
    return true;
}
