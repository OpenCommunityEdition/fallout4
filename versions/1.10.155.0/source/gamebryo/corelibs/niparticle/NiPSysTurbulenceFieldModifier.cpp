#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/nipsysfieldmodifier.h"
#include "gamebryo/corelibs/niparticle/nipsysturbulencefieldmodifier.h"

namespace CreateNS_NiPSysTurbulenceFieldModifier {

NiObject * Create() {
    return NiPSysTurbulenceFieldModifier::CreateObject();
}

}  // namespace CreateNS_NiPSysTurbulenceFieldModifier

void NiPSysTurbulenceFieldModifier::LinkObject(NiStream &kStream) {
    NiPSysFieldModifier::LinkObject(kStream);
}

bool NiPSysTurbulenceFieldModifier::RegisterStreamables(NiStream &kStream) {
    return NiPSysFieldModifier::RegisterStreamables(kStream);
}

bool NiPSysTurbulenceFieldModifier::IsEqual(NiObject *pkObject) {
    if (!NiPSysFieldModifier::IsEqual(pkObject))
        return false;
    if (static_cast<NiPSysTurbulenceFieldModifier *>(pkObject)->m_fFrequency != m_fFrequency)
        return false;
    return true;
}
