#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/nipsysairfieldmodifier.h"
#include "gamebryo/corelibs/niparticle/nipsysfieldmodifier.h"

#undef BS_FILE
#define BS_FILE "NiPSysAirFieldModifier.cpp"
extern __declspec(thread) MEM_CONTEXT etMemContextS;

NiObject *NiPSysAirFieldModifier::CreateClone(NiCloningProcess &kCloning) {
    AutoMemContext memContext(MC_GB_PARTICLES, true, BS_FILE, 310);
    NiPSysAirFieldModifier *pPSysAirFieldModifier = new NiPSysAirFieldModifier;
    NiPSysFieldModifier::CopyMembers(pPSysAirFieldModifier, kCloning);
    pPSysAirFieldModifier->SetDirection(m_kDirection);
    return pPSysAirFieldModifier;
}

void NiPSysAirFieldModifier::CopyMembers(NiPSysAirFieldModifier *pkDest, NiCloningProcess &kCloning) {
    NiPSysFieldModifier::CopyMembers(pkDest, kCloning);
    pkDest->SetDirection(m_kDirection);
}

namespace CreateNS_NiPSysAirFieldModifier {

NiObject *Create() {
    return NiPSysAirFieldModifier::CreateObject();
}

}  // namespace CreateNS_NiPSysAirFieldModifier

NiObject *NiPSysAirFieldModifier::CreateObject() {
    AutoMemContext memContext(MC_GB_PARTICLES, true, BS_FILE, 348);
    return new NiPSysAirFieldModifier;
}

void NiPSysAirFieldModifier::LinkObject(NiStream &kStream) {
    NiPSysFieldModifier::LinkObject(kStream);
}

bool NiPSysAirFieldModifier::RegisterStreamables(NiStream &kStream) {
    return NiPSysFieldModifier::RegisterStreamables(kStream);
}

bool NiPSysAirFieldModifier::IsEqual(NiObject *pkObject) {
    return NiPSysFieldModifier::IsEqual(pkObject) && static_cast<NiPSysAirFieldModifier *>(pkObject)->m_kDirection.x == m_kDirection.x
        && static_cast<NiPSysAirFieldModifier *>(pkObject)->m_kDirection.y == m_kDirection.y
        && static_cast<NiPSysAirFieldModifier *>(pkObject)->m_kDirection.z == m_kDirection.z;
}
