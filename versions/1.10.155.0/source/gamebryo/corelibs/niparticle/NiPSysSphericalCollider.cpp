#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/nipsyscollider.h"
#include "gamebryo/corelibs/niparticle/nipsyssphericalcollider.h"

namespace CreateNS_NiPSysSphericalCollider {

NiObject * Create() {
    return NiPSysSphericalCollider::CreateObject();
}

}  // namespace CreateNS_NiPSysSphericalCollider

void NiPSysSphericalCollider::LinkObject(NiStream &kStream) {
    NiPSysCollider::LinkObject(kStream);
    m_pkColliderObj = static_cast<NiAVObject *>(kStream.GetObjectFromLinkID());
}

bool NiPSysSphericalCollider::RegisterStreamables(NiStream &kStream) {
    return NiPSysCollider::RegisterStreamables(kStream);
}

bool NiPSysSphericalCollider::IsEqual(NiObject *pkObject) {
    if (!NiPSysCollider::IsEqual(pkObject))
        return false;
    if ((m_pkColliderObj && !static_cast<NiPSysSphericalCollider *>(pkObject)->m_pkColliderObj) || (!m_pkColliderObj
        && static_cast<NiPSysSphericalCollider *>(pkObject)->m_pkColliderObj))
        return false;
    if (m_pkColliderObj && static_cast<NiPSysSphericalCollider *>(pkObject)->m_pkColliderObj
        && !m_pkColliderObj->IsEqual(static_cast<NiPSysSphericalCollider *>(pkObject)->m_pkColliderObj))
        return false;
    if (m_fRadius != static_cast<NiPSysSphericalCollider *>(pkObject)->m_fRadius)
        return false;
    return true;
}
