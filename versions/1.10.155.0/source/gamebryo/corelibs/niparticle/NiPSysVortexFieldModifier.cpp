#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/nipsysfieldmodifier.h"
#include "gamebryo/corelibs/niparticle/nipsysvortexfieldmodifier.h"

NiPSysVortexFieldModifier::NiPSysVortexFieldModifier() {
    float fValue = NiPoint3::ZERO.x;
    m_kDirection.x = fValue;
    float fValue2 = NiPoint3::ZERO.y;
    m_kDirection.y = fValue2;
    float fValue3 = NiPoint3::ZERO.z;
    m_kDirection.z = fValue3;
}

namespace CreateNS_NiPSysVortexFieldModifier {

NiObject * Create() {
    return NiPSysVortexFieldModifier::CreateObject();
}

}  // namespace CreateNS_NiPSysVortexFieldModifier

void NiPSysVortexFieldModifier::LoadBinary(NiStream &kStream) {
    NiPSysFieldModifier::LoadBinary(kStream);
    m_kDirection.LoadBinary(kStream);
}

void NiPSysVortexFieldModifier::LinkObject(NiStream &kStream) {
    NiPSysFieldModifier::LinkObject(kStream);
}

void NiPSysVortexFieldModifier::SaveBinary(NiStream &kStream) {
    NiPSysFieldModifier::SaveBinary(kStream);
    m_kDirection.SaveBinary(kStream);
}

bool NiPSysVortexFieldModifier::IsEqual(NiObject *pkObject) {
    return NiPSysFieldModifier::IsEqual(pkObject)
        && static_cast<NiPSysVortexFieldModifier *>(pkObject)->m_kDirection.x == m_kDirection.x
            && static_cast<NiPSysVortexFieldModifier *>(pkObject)->m_kDirection.y == m_kDirection.y
                && static_cast<NiPSysVortexFieldModifier *>(pkObject)->m_kDirection.z == m_kDirection.z;
}
