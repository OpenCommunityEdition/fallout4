#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/nipsyscollider.h"
#include "gamebryo/corelibs/niparticle/nipsyssphericalcollider.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

#undef BS_FILE
#define BS_FILE "NiPSysSphericalCollider.cpp"
extern __declspec(thread) MEM_CONTEXT etMemContextS;

void NiPSysSphericalCollider::CopyMembers(NiPSysSphericalCollider *pkDest, NiCloningProcess &kCloning) {
    NiPSysCollider::CopyMembers(pkDest, kCloning);
    pkDest->m_fRadius = m_fRadius;
}

namespace CreateNS_NiPSysSphericalCollider {

NiObject *Create() {
    return NiPSysSphericalCollider::CreateObject();
}

}  // namespace CreateNS_NiPSysSphericalCollider

NiObject *NiPSysSphericalCollider::CreateObject() {
    AutoMemContext memContext(MC_GB_PARTICLES, true, BS_FILE, 215);
    return new NiPSysSphericalCollider(1.0f, false, false, 0, 0, 1.0f);
}

void NiPSysSphericalCollider::LoadBinary(NiStream &kStream) {
    NiPSysCollider::LoadBinary(kStream);
    kStream.ReadLinkID();
    if (kStream.GetFileVersion() >= 167772435) {
        NiBinaryStream *s = &kStream.Istr();
        s->Read(&m_fRadius, 4);
    }
}

void NiPSysSphericalCollider::LinkObject(NiStream &kStream) {
    NiPSysCollider::LinkObject(kStream);
    m_pkColliderObj = static_cast<NiAVObject *>(kStream.GetObjectFromLinkID());
}

bool NiPSysSphericalCollider::RegisterStreamables(NiStream &kStream) {
    return NiPSysCollider::RegisterStreamables(kStream);
}

void NiPSysSphericalCollider::SaveBinary(NiStream &kStream) {
    NiPSysCollider::SaveBinary(kStream);
    kStream.SaveLinkID(m_pkColliderObj);
    NiBinaryStream *rbx = &kStream.Ostr();
    rbx->Write(&m_fRadius, 4);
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
