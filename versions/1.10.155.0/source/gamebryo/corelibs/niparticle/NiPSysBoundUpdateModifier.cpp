#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/nipsysboundupdatemodifier.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifier.h"

namespace CreateNS_NiPSysBoundUpdateModifier {

NiObject * Create() {
    return NiPSysBoundUpdateModifier::CreateObject();
}

}  // namespace CreateNS_NiPSysBoundUpdateModifier

bool NiPSysBoundUpdateModifier::RegisterStreamables(NiStream &kStream) {
    return NiPSysModifier::RegisterStreamables(kStream);
}

bool NiPSysBoundUpdateModifier::IsEqual(NiObject *pkObject) {
    if (!NiPSysModifier::IsEqual(pkObject))
        return false;
    if (static_cast<NiPSysBoundUpdateModifier *>(pkObject)->m_sUpdateSkip != m_sUpdateSkip)
        return false;
    return true;
}
