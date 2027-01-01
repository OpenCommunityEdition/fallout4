#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/nipsysfieldmodifier.h"
#include "gamebryo/corelibs/niparticle/nipsysgravityfieldmodifier.h"

NiPSysGravityFieldModifier::NiPSysGravityFieldModifier() {
    NiPoint3 kDown(-NiPoint3::UNIT_Y.x, -NiPoint3::UNIT_Y.y, -NiPoint3::UNIT_Y.z);
    m_kDirection = kDown;
    m_kUnitDirection = kDown;
    m_kUnitDirection.Unitize();
    if (m_kUnitDirection == NiPoint3::ZERO)
        m_kUnitDirection = NiPoint3(-NiPoint3::UNIT_Y.x, -NiPoint3::UNIT_Y.y, -NiPoint3::UNIT_Y.z);
}

namespace CreateNS_NiPSysGravityFieldModifier {

NiObject * Create() {
    return NiPSysGravityFieldModifier::CreateObject();
}

}  // namespace CreateNS_NiPSysGravityFieldModifier

void NiPSysGravityFieldModifier::LoadBinary(NiStream &kStream) {
    NiPSysFieldModifier::LoadBinary(kStream);
    m_kDirection.LoadBinary(kStream);
    SetDirection(m_kDirection);
}

void NiPSysGravityFieldModifier::LinkObject(NiStream &kStream) {
    NiPSysFieldModifier::LinkObject(kStream);
}

void NiPSysGravityFieldModifier::SaveBinary(NiStream &kStream) {
    NiPSysFieldModifier::SaveBinary(kStream);
    m_kDirection.SaveBinary(kStream);
}

bool NiPSysGravityFieldModifier::IsEqual(NiObject *pkObject) {
    return NiPSysFieldModifier::IsEqual(pkObject)
        && static_cast<NiPSysGravityFieldModifier *>(pkObject)->m_kDirection.x == m_kDirection.x
            && static_cast<NiPSysGravityFieldModifier *>(pkObject)->m_kDirection.y == m_kDirection.y
                && static_cast<NiPSysGravityFieldModifier *>(pkObject)->m_kDirection.z == m_kDirection.z;
}
