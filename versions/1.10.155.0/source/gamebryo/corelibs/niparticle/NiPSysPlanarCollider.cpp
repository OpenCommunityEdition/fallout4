#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/nipsyscollider.h"
#include "gamebryo/corelibs/niparticle/nipsysplanarcollider.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

void NiPSysPlanarCollider::CopyMembers(NiPSysPlanarCollider *pkDest, NiCloningProcess &kCloning) {
    NiPSysCollider::CopyMembers(pkDest, kCloning);
    pkDest->m_fWidth = m_fWidth;
    pkDest->m_fHeight = m_fHeight;
    pkDest->m_kXAxis = m_kXAxis;
    pkDest->m_kYAxis = m_kYAxis;
}

namespace CreateNS_NiPSysPlanarCollider {

NiObject *Create() {
    return NiPSysPlanarCollider::CreateObject();
}

}  // namespace CreateNS_NiPSysPlanarCollider

void NiPSysPlanarCollider::LoadBinary(NiStream &kStream) {
    NiPSysCollider::LoadBinary(kStream);
    kStream.ReadLinkID();
    NiStreamLoadBinary(kStream, m_fWidth);
    NiStreamLoadBinary(kStream, m_fHeight);
    m_kXAxis.LoadBinary(kStream);
    m_kYAxis.LoadBinary(kStream);
}

void NiPSysPlanarCollider::LinkObject(NiStream &kStream) {
    NiPSysCollider::LinkObject(kStream);
    m_pkColliderObj = static_cast<NiAVObject *>(kStream.GetObjectFromLinkID());
}

bool NiPSysPlanarCollider::RegisterStreamables(NiStream &kStream) {
    return NiPSysCollider::RegisterStreamables(kStream);
}

void NiPSysPlanarCollider::SaveBinary(NiStream &kStream) {
    NiPSysCollider::SaveBinary(kStream);
    kStream.SaveLinkID(m_pkColliderObj);
    NiStreamSaveBinary(kStream, m_fWidth);
    NiStreamSaveBinary(kStream, m_fHeight);
    m_kXAxis.SaveBinary(kStream);
    m_kYAxis.SaveBinary(kStream);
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
