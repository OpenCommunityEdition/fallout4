#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/nipsysgravitymodifier.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifier.h"

NiPSysGravityModifier::NiPSysGravityModifier() : m_pkGravityObj(0), m_kGravityAxis(NiPoint3::UNIT_X), m_fDecay(0.0f), m_fStrength(1.0f),
                                             m_eType(FORCE_PLANAR), m_fTurbulence(0.0f), m_fScale(1.0f), m_bWorldAligned(false) {}

void NiPSysGravityModifier::CopyMembers(NiPSysGravityModifier *pkDest, NiCloningProcess &kCloning) {
    NiPSysModifier::CopyMembers(pkDest, kCloning);
    pkDest->m_kGravityAxis = m_kGravityAxis;
    pkDest->m_fDecay = m_fDecay;
    pkDest->m_fStrength = m_fStrength;
    pkDest->m_eType = m_eType;
    pkDest->m_fTurbulence = m_fTurbulence;
    pkDest->m_fScale = m_fScale;
    bool bResult = m_bWorldAligned;
    pkDest->m_bWorldAligned = bResult;
}

namespace CreateNS_NiPSysGravityModifier {

NiObject *Create() {
    return NiPSysGravityModifier::CreateObject();
}

}  // namespace CreateNS_NiPSysGravityModifier

NiObject *NiPSysGravityModifier::CreateObject() {
    AutoMemContext tempMemContext7(MC_GB_PARTICLES, false, __FILE__, __LINE__);
    return new NiPSysGravityModifier;
}

void NiPSysGravityModifier::LinkObject(NiStream &kStream) {
    NiPSysModifier::LinkObject(kStream);
    m_pkGravityObj = static_cast<NiAVObject *>(kStream.GetObjectFromLinkID());
}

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
