#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/nipsysfieldmodifier.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifier.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

NiPSysFieldModifier::NiPSysFieldModifier() {
    m_pkFieldObj = 0;
    m_fMagnitude = 0.0f;
    m_fAttenuation = 0.0f;
    m_bUseMaxDistance = false;
    m_fMaxDistance = 0.0f;
    m_fMaxDistanceSqr = 0.0f;
}

void NiPSysFieldModifier::CopyMembers(NiPSysFieldModifier *pkDest, NiCloningProcess &kCloning) {
    NiPSysModifier::CopyMembers(pkDest, kCloning);
    pkDest->m_pkFieldObj = m_pkFieldObj;
    pkDest->m_fMagnitude = m_fMagnitude;
    pkDest->m_fAttenuation = m_fAttenuation;
    pkDest->m_bUseMaxDistance = m_bUseMaxDistance;
    pkDest->m_fMaxDistance = m_fMaxDistance;
    float fValue = m_fMaxDistanceSqr;
    pkDest->m_fMaxDistanceSqr = fValue;
}

void NiPSysFieldModifier::LoadBinary(NiStream &kStream) {
    NiPSysModifier::LoadBinary(kStream);
    kStream.ReadLinkID();
    NiStreamLoadBinary(kStream, m_fMagnitude);
    NiStreamLoadBinary(kStream, m_fAttenuation);
    char iValue;
    NiStreamLoadBinary(kStream, iValue);
    m_bUseMaxDistance = iValue != 0;
    NiStreamLoadBinary(kStream, m_fMaxDistance);
    m_fMaxDistanceSqr = m_fMaxDistance * m_fMaxDistance;
}

void NiPSysFieldModifier::LinkObject(NiStream &kStream) {
    NiPSysModifier::LinkObject(kStream);
    m_pkFieldObj = static_cast<NiAVObject *>(kStream.GetObjectFromLinkID());
}

bool NiPSysFieldModifier::RegisterStreamables(NiStream &kStream) {
    return NiPSysModifier::RegisterStreamables(kStream);
}

void NiPSysFieldModifier::SaveBinary(NiStream &kStream) {
    NiPSysModifier::SaveBinary(kStream);
    kStream.SaveLinkID(m_pkFieldObj);
    NiStreamSaveBinary(kStream, m_fMagnitude);
    NiStreamSaveBinary(kStream, m_fAttenuation);
    bool bUseMaxDistance = m_bUseMaxDistance;
    NiStreamSaveBinary(kStream, bUseMaxDistance);
    NiStreamSaveBinary(kStream, m_fMaxDistance);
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
