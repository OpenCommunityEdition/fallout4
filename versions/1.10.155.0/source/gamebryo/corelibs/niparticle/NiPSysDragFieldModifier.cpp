#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/nipsysdragfieldmodifier.h"
#include "gamebryo/corelibs/niparticle/nipsysfieldmodifier.h"

NiPSysDragFieldModifier::NiPSysDragFieldModifier() {
    m_bUseDirection = false;
    m_kDirection.x = NiPoint3::ZERO.x;
    m_kDirection.y = NiPoint3::ZERO.y;
    m_kDirection.z = NiPoint3::ZERO.z;
}

namespace CreateNS_NiPSysDragFieldModifier {

NiObject * Create() {
    return NiPSysDragFieldModifier::CreateObject();
}

}  // namespace CreateNS_NiPSysDragFieldModifier

void NiPSysDragFieldModifier::LinkObject(NiStream &kStream) {
    NiPSysFieldModifier::LinkObject(kStream);
}

bool NiPSysDragFieldModifier::RegisterStreamables(NiStream &kStream) {
    return NiPSysFieldModifier::RegisterStreamables(kStream);
}

bool NiPSysDragFieldModifier::IsEqual(NiObject *pkObject) {
    return NiPSysFieldModifier::IsEqual(pkObject)
        && static_cast<NiPSysDragFieldModifier *>(pkObject)->m_bUseDirection == m_bUseDirection
            && static_cast<NiPSysDragFieldModifier *>(pkObject)->m_kDirection.x == m_kDirection.x
                && static_cast<NiPSysDragFieldModifier *>(pkObject)->m_kDirection.y == m_kDirection.y
                    && static_cast<NiPSysDragFieldModifier *>(pkObject)->m_kDirection.z == m_kDirection.z;
}
