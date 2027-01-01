#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/nipsyscollider.h"
#include "gamebryo/corelibs/niparticle/nipsyscollidermanager.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifier.h"

NiPSysColliderManager::NiPSysColliderManager() {
    m_spColliders = 0;
}

namespace CreateNS_NiPSysColliderManager {

NiObject * Create() {
    return NiPSysColliderManager::CreateObject();
}

}  // namespace CreateNS_NiPSysColliderManager

void NiPSysColliderManager::LoadBinary(NiStream &kStream) {
    NiPSysModifier::LoadBinary(kStream);
    kStream.ReadLinkID();
}

bool NiPSysColliderManager::RegisterStreamables(NiStream &kStream) {
    if (!NiPSysModifier::RegisterStreamables(kStream))
        return false;
    NiPSysCollider * inner = m_spColliders;
    if (inner)
        inner->RegisterStreamables(kStream);
    return true;
}

void NiPSysColliderManager::SaveBinary(NiStream &kStream) {
    NiPSysModifier::SaveBinary(kStream);
    kStream.SaveLinkID(m_spColliders);
}

bool NiPSysColliderManager::IsEqual(NiObject *pkObject) {
    if (!NiPSysModifier::IsEqual(pkObject))
        return false;
    if ((m_spColliders && !static_cast<NiPSysColliderManager *>(pkObject)->m_spColliders) || (!m_spColliders
        && static_cast<NiPSysColliderManager *>(pkObject)->m_spColliders))
        return false;
    if (m_spColliders && static_cast<NiPSysColliderManager *>(pkObject)->m_spColliders
        && !m_spColliders->IsEqual(static_cast<NiPSysColliderManager *>(pkObject)->m_spColliders))
        return false;
    return true;
}
