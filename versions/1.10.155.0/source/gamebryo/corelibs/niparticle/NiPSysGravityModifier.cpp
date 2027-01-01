#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/nipsysgravitymodifier.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifier.h"

namespace CreateNS_NiPSysGravityModifier {

NiObject * Create() {
    return NiPSysGravityModifier::CreateObject();
}

}  // namespace CreateNS_NiPSysGravityModifier

bool NiPSysGravityModifier::RegisterStreamables(NiStream &kStream) {
    return NiPSysModifier::RegisterStreamables(kStream);
}

bool NiPSysGravityModifier::IsEqual(NiObject *pkObject) {
    if (!(NiPSysModifier::IsEqual(pkObject) && !((m_pkGravityObj && !static_cast<NiPSysGravityModifier *>(pkObject)->m_pkGravityObj)
        || (!m_pkGravityObj && static_cast<NiPSysGravityModifier *>(pkObject)->m_pkGravityObj)) && (!m_pkGravityObj
            || !static_cast<NiPSysGravityModifier *>(pkObject)->m_pkGravityObj
                || m_pkGravityObj->IsEqual(static_cast<NiPSysGravityModifier *>(pkObject)->m_pkGravityObj))
                    && static_cast<NiPSysGravityModifier *>(pkObject)->m_kGravityAxis.x == m_kGravityAxis.x
                        && static_cast<NiPSysGravityModifier *>(pkObject)->m_kGravityAxis.y == m_kGravityAxis.y
                            && static_cast<NiPSysGravityModifier *>(pkObject)->m_kGravityAxis.z == m_kGravityAxis.z
                                && static_cast<NiPSysGravityModifier *>(pkObject)->m_fDecay == m_fDecay
                                    && static_cast<NiPSysGravityModifier *>(pkObject)->m_fStrength == m_fStrength
                                        && static_cast<NiPSysGravityModifier *>(pkObject)->m_eType == m_eType
                                            && static_cast<NiPSysGravityModifier *>(pkObject)->m_fTurbulence == m_fTurbulence
                                                && static_cast<NiPSysGravityModifier *>(pkObject)->m_fScale == m_fScale))
        return false;
    if (static_cast<NiPSysGravityModifier *>(pkObject)->m_bWorldAligned != m_bWorldAligned)
        return false;
    return true;
}
