#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/nipsyscollider.h"
#include "gamebryo/corelibs/niparticle/nipsysspawnmodifier.h"

bool NiPSysCollider::RegisterStreamables(NiStream &kStream) {
    if (!NiObject::RegisterStreamables(kStream))
        return false;
    NiPSysCollider * sub = m_spNext;
    if (sub)
        sub->RegisterStreamables(kStream);
    return true;
}

bool NiPSysCollider::IsEqual(NiObject *pkObject) {
    return NiObject::IsEqual(pkObject) && m_fBounce == static_cast<NiPSysCollider *>(pkObject)->m_fBounce
        && m_bSpawnOnCollide == static_cast<NiPSysCollider *>(pkObject)->m_bSpawnOnCollide
            && m_bDieOnCollide == static_cast<NiPSysCollider *>(pkObject)->m_bDieOnCollide && !((m_pkSpawnModifier
                && !static_cast<NiPSysCollider *>(pkObject)->m_pkSpawnModifier) || (!m_pkSpawnModifier
                    && static_cast<NiPSysCollider *>(pkObject)->m_pkSpawnModifier)) && (!m_pkSpawnModifier
                        || !static_cast<NiPSysCollider *>(pkObject)->m_pkSpawnModifier
                            || m_pkSpawnModifier->IsEqual(static_cast<NiPSysCollider *>(pkObject)->m_pkSpawnModifier))
                                && !((m_pkManager && !static_cast<NiPSysCollider *>(pkObject)->m_pkManager) || (!m_pkManager
                                    && static_cast<NiPSysCollider *>(pkObject)->m_pkManager)) && !((m_spNext
                                        && !static_cast<NiPSysCollider *>(pkObject)->m_spNext) || (!m_spNext
                                            && static_cast<NiPSysCollider *>(pkObject)->m_spNext)) && (!m_spNext
                                                || !static_cast<NiPSysCollider *>(pkObject)->m_spNext
                                                    || m_spNext->IsEqual(static_cast<NiPSysCollider *>(pkObject)->m_spNext));
}
