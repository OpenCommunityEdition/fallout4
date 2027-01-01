#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/nipsyscollider.h"
#include "gamebryo/corelibs/niparticle/nipsysplanarcollider.h"

namespace CreateNS_NiPSysPlanarCollider {

NiObject * Create() {
    return NiPSysPlanarCollider::CreateObject();
}

}  // namespace CreateNS_NiPSysPlanarCollider

void NiPSysPlanarCollider::LinkObject(NiStream &kStream) {
    NiPSysCollider::LinkObject(kStream);
    m_pkColliderObj = static_cast<NiAVObject *>(kStream.GetObjectFromLinkID());
}

bool NiPSysPlanarCollider::RegisterStreamables(NiStream &kStream) {
    return NiPSysCollider::RegisterStreamables(kStream);
}

bool NiPSysPlanarCollider::IsEqual(NiObject *pkObject) {
    return NiPSysCollider::IsEqual(pkObject) && !((m_pkColliderObj && !static_cast<NiPSysPlanarCollider *>(pkObject)->m_pkColliderObj)
        || (!m_pkColliderObj && static_cast<NiPSysPlanarCollider *>(pkObject)->m_pkColliderObj)) && (!m_pkColliderObj
            || !static_cast<NiPSysPlanarCollider *>(pkObject)->m_pkColliderObj
                || m_pkColliderObj->IsEqual(static_cast<NiPSysPlanarCollider *>(pkObject)->m_pkColliderObj))
                    && m_fWidth == static_cast<NiPSysPlanarCollider *>(pkObject)->m_fWidth
                        && m_fHeight == static_cast<NiPSysPlanarCollider *>(pkObject)->m_fHeight
                            && m_kXAxis.x == static_cast<NiPSysPlanarCollider *>(pkObject)->m_kXAxis.x
                                && m_kXAxis.y == static_cast<NiPSysPlanarCollider *>(pkObject)->m_kXAxis.y
                                    && m_kXAxis.z == static_cast<NiPSysPlanarCollider *>(pkObject)->m_kXAxis.z
                                        && m_kYAxis.x == static_cast<NiPSysPlanarCollider *>(pkObject)->m_kYAxis.x
                                            && m_kYAxis.y == static_cast<NiPSysPlanarCollider *>(pkObject)->m_kYAxis.y
                                                && m_kYAxis.z == static_cast<NiPSysPlanarCollider *>(pkObject)->m_kYAxis.z;
}
