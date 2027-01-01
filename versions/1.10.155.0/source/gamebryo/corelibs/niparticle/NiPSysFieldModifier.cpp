#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/nipsysfieldmodifier.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifier.h"

bool NiPSysFieldModifier::RegisterStreamables(NiStream &kStream) {
    return NiPSysModifier::RegisterStreamables(kStream);
}

bool NiPSysFieldModifier::IsEqual(NiObject *pkObject) {
    return NiPSysModifier::IsEqual(pkObject) && !((m_pkFieldObj && !static_cast<NiPSysFieldModifier *>(pkObject)->m_pkFieldObj)
        || (!m_pkFieldObj && static_cast<NiPSysFieldModifier *>(pkObject)->m_pkFieldObj)) && (!m_pkFieldObj
            || !static_cast<NiPSysFieldModifier *>(pkObject)->m_pkFieldObj
                || m_pkFieldObj->IsEqual(static_cast<NiPSysFieldModifier *>(pkObject)->m_pkFieldObj))
                    && static_cast<NiPSysFieldModifier *>(pkObject)->m_fMagnitude == m_fMagnitude
                        && static_cast<NiPSysFieldModifier *>(pkObject)->m_fAttenuation == m_fAttenuation
                            && static_cast<NiPSysFieldModifier *>(pkObject)->m_bUseMaxDistance == m_bUseMaxDistance
                                && static_cast<NiPSysFieldModifier *>(pkObject)->m_fMaxDistance == m_fMaxDistance;
}
