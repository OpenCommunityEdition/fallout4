#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/nipsysdragfieldmodifier.h"
#include "gamebryo/corelibs/niparticle/nipsysfieldmodifier.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

NiPSysDragFieldModifier::NiPSysDragFieldModifier(const char *pcName, NiAVObject *pkFieldObj, float fMagnitude, float fAttenuation,
                                                 bool bUseMaxDistance, float fMaxDistance, bool bUseDirection, NiPoint3 kDirection) :
                                                 NiPSysFieldModifier(pcName, pkFieldObj, fMagnitude, fAttenuation, bUseMaxDistance,
                                                 fMaxDistance), m_bUseDirection(bUseDirection), m_kDirection(kDirection) {}

NiPSysDragFieldModifier::NiPSysDragFieldModifier() {
    m_bUseDirection = false;
    m_kDirection.x = NiPoint3::ZERO.x;
    m_kDirection.y = NiPoint3::ZERO.y;
    m_kDirection.z = NiPoint3::ZERO.z;
}

void NiPSysDragFieldModifier::CopyMembers(NiPSysDragFieldModifier *pkDest, NiCloningProcess &kCloning) {
    NiPSysFieldModifier::CopyMembers(pkDest, kCloning);
    pkDest->m_bUseDirection = m_bUseDirection;
    pkDest->m_kDirection.x = m_kDirection.x;
    pkDest->m_kDirection.y = m_kDirection.y;
    float fValue = m_kDirection.z;
    pkDest->m_kDirection.z = fValue;
}

namespace CreateNS_NiPSysDragFieldModifier {

NiObject *Create() {
    return NiPSysDragFieldModifier::CreateObject();
}

}  // namespace CreateNS_NiPSysDragFieldModifier

void NiPSysDragFieldModifier::LoadBinary(NiStream &kStream) {
    NiPSysFieldModifier::LoadBinary(kStream);
    char iValue;
    NiBinaryStream *s = &kStream.Istr();
    s->Read(&iValue, 1);
    m_bUseDirection = iValue != 0;
    m_kDirection.LoadBinary(kStream);
}

void NiPSysDragFieldModifier::LinkObject(NiStream &kStream) {
    NiPSysFieldModifier::LinkObject(kStream);
}

bool NiPSysDragFieldModifier::RegisterStreamables(NiStream &kStream) {
    return NiPSysFieldModifier::RegisterStreamables(kStream);
}

void NiPSysDragFieldModifier::SaveBinary(NiStream &kStream) {
    NiPSysFieldModifier::SaveBinary(kStream);
    bool bUseDirection = m_bUseDirection;
    NiStreamSaveBinary(kStream, bUseDirection);
    m_kDirection.SaveBinary(kStream);
}

bool NiPSysDragFieldModifier::IsEqual(NiObject *pkObject) {
    return NiPSysFieldModifier::IsEqual(pkObject)
        && static_cast<NiPSysDragFieldModifier *>(pkObject)->m_bUseDirection == m_bUseDirection
        && static_cast<NiPSysDragFieldModifier *>(pkObject)->m_kDirection.x == m_kDirection.x
        && static_cast<NiPSysDragFieldModifier *>(pkObject)->m_kDirection.y == m_kDirection.y
        && static_cast<NiPSysDragFieldModifier *>(pkObject)->m_kDirection.z == m_kDirection.z;
}
