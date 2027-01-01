#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/nipsysbombmodifier.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifier.h"

NiPSysBombModifier::NiPSysBombModifier() {
    m_pkBombObj = 0;
    NiPoint3 * position = &m_kBombAxis;
    position->x = NiPoint3::UNIT_X.x;
    position->y = NiPoint3::UNIT_X.y;
    position->z = NiPoint3::UNIT_X.z;
    m_fDecay = 0.0f;
    m_fDeltaV = 0.0f;
    m_eDecayType = NONE;
    m_eSymmType = SPHERICAL;
}

namespace CreateNS_NiPSysBombModifier {

NiObject * Create() {
    return NiPSysBombModifier::CreateObject();
}

}  // namespace CreateNS_NiPSysBombModifier

bool NiPSysBombModifier::RegisterStreamables(NiStream &kStream) {
    return NiPSysModifier::RegisterStreamables(kStream);
}

bool NiPSysBombModifier::IsEqual(NiObject *pkObject) {
    return NiPSysModifier::IsEqual(pkObject) && !((m_pkBombObj && !static_cast<NiPSysBombModifier *>(pkObject)->m_pkBombObj)
        || (!m_pkBombObj && static_cast<NiPSysBombModifier *>(pkObject)->m_pkBombObj)) && (!m_pkBombObj
            || !static_cast<NiPSysBombModifier *>(pkObject)->m_pkBombObj
                || m_pkBombObj->IsEqual(static_cast<NiPSysBombModifier *>(pkObject)->m_pkBombObj))
                    && m_kBombAxis.x == static_cast<NiPSysBombModifier *>(pkObject)->m_kBombAxis.x
                        && m_kBombAxis.y == static_cast<NiPSysBombModifier *>(pkObject)->m_kBombAxis.y
                            && m_kBombAxis.z == static_cast<NiPSysBombModifier *>(pkObject)->m_kBombAxis.z
                                && m_fDecay == static_cast<NiPSysBombModifier *>(pkObject)->m_fDecay
                                    && m_fDeltaV == static_cast<NiPSysBombModifier *>(pkObject)->m_fDeltaV
                                        && m_eDecayType == static_cast<NiPSysBombModifier *>(pkObject)->m_eDecayType
                                            && m_eSymmType == static_cast<NiPSysBombModifier *>(pkObject)->m_eSymmType;
}
