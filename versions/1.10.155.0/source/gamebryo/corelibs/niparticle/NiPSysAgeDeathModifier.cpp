#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/nipsysagedeathmodifier.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifier.h"
#include "gamebryo/corelibs/niparticle/nipsysspawnmodifier.h"

NiPSysAgeDeathModifier::NiPSysAgeDeathModifier() {
    m_bSpawnOnDeath = false;
    m_pkSpawnModifier = 0;
}

namespace CreateNS_NiPSysAgeDeathModifier {

NiObject * Create() {
    return NiPSysAgeDeathModifier::CreateObject();
}

}  // namespace CreateNS_NiPSysAgeDeathModifier

void NiPSysAgeDeathModifier::LinkObject(NiStream &kStream) {
    NiPSysModifier::LinkObject(kStream);
    m_pkSpawnModifier = static_cast<NiPSysSpawnModifier *>(kStream.GetObjectFromLinkID());
}

bool NiPSysAgeDeathModifier::RegisterStreamables(NiStream &kStream) {
    return NiPSysModifier::RegisterStreamables(kStream);
}

bool NiPSysAgeDeathModifier::IsEqual(NiObject *pkObject) {
    if (!NiPSysModifier::IsEqual(pkObject))
        return false;
    if (static_cast<NiPSysAgeDeathModifier *>(pkObject)->m_bSpawnOnDeath != m_bSpawnOnDeath)
        return false;
    if ((static_cast<NiPSysAgeDeathModifier *>(pkObject)->m_pkSpawnModifier && !m_pkSpawnModifier)
        || (!static_cast<NiPSysAgeDeathModifier *>(pkObject)->m_pkSpawnModifier &&m_pkSpawnModifier))
        return false;
    if (static_cast<NiPSysAgeDeathModifier *>(pkObject)->m_pkSpawnModifier && m_pkSpawnModifier
        && !static_cast<NiPSysAgeDeathModifier *>(pkObject)->m_pkSpawnModifier->IsEqual(m_pkSpawnModifier))
        return false;
    return true;
}
