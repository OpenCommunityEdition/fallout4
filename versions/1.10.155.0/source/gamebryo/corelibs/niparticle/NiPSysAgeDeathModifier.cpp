#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/nipsysagedeathmodifier.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifier.h"
#include "gamebryo/corelibs/niparticle/nipsysspawnmodifier.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

#undef BS_FILE
#define BS_FILE "NiPSysAgeDeathModifier.cpp"
extern __declspec(thread) MEM_CONTEXT etMemContextS;

NiPSysAgeDeathModifier::NiPSysAgeDeathModifier(const char *pcName, bool bSpawnOnDeath,
    NiPSysSpawnModifier *pkSpawnModifier) : NiPSysModifier(BSFixedString(pcName), 0) {
    m_bSpawnOnDeath = bSpawnOnDeath;
    m_pkSpawnModifier = pkSpawnModifier;
}

NiPSysAgeDeathModifier::NiPSysAgeDeathModifier() {
    m_bSpawnOnDeath = false;
    m_pkSpawnModifier = 0;
}

NiObject *NiPSysAgeDeathModifier::CreateClone(NiCloningProcess &kCloning) {
    AutoMemContext memContext(MC_GB_PARTICLES, true, __FILE__, __LINE__);
    NiPSysAgeDeathModifier *pPSysAgeDeathModifier = new NiPSysAgeDeathModifier;
    NiPSysModifier::CopyMembers(pPSysAgeDeathModifier, kCloning);
    pPSysAgeDeathModifier->m_bSpawnOnDeath = m_bSpawnOnDeath;
    return pPSysAgeDeathModifier;
}

void NiPSysAgeDeathModifier::CopyMembers(NiPSysAgeDeathModifier *pkDest, NiCloningProcess &kCloning) {
    NiPSysModifier::CopyMembers(pkDest, kCloning);
    bool bResult = m_bSpawnOnDeath;
    pkDest->m_bSpawnOnDeath = bResult;
}

namespace CreateNS_NiPSysAgeDeathModifier {

NiObject *Create() {
    return NiPSysAgeDeathModifier::CreateObject();
}

}  // namespace CreateNS_NiPSysAgeDeathModifier

NiObject *NiPSysAgeDeathModifier::CreateObject() {
    AutoMemContext tempMemContext(MC_GB_PARTICLES, true, BS_FILE, 141);
    return new NiPSysAgeDeathModifier;
}

void NiPSysAgeDeathModifier::LoadBinary(NiStream &kStream) {
    NiPSysModifier::LoadBinary(kStream);
    char iValue;
    NiBinaryStream *s = &kStream.Istr();
    s->Read(&iValue, 1);
    m_bSpawnOnDeath = iValue != 0;
    kStream.ReadLinkID();
    m_uiOrder = 0;
}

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
        || (!static_cast<NiPSysAgeDeathModifier *>(pkObject)->m_pkSpawnModifier && m_pkSpawnModifier))
        return false;
    if (static_cast<NiPSysAgeDeathModifier *>(pkObject)->m_pkSpawnModifier && m_pkSpawnModifier
        && !static_cast<NiPSysAgeDeathModifier *>(pkObject)->m_pkSpawnModifier->IsEqual(m_pkSpawnModifier))
        return false;
    return true;
}
