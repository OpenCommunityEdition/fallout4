#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/nipsysfieldmodifier.h"
#include "gamebryo/corelibs/niparticle/nipsysgravityfieldmodifier.h"

#undef BS_FILE
#define BS_FILE "NiPSysGravityFieldModifier.cpp"
extern __declspec(thread) MEM_CONTEXT etMemContextS;

NiPSysGravityFieldModifier::NiPSysGravityFieldModifier(const char *pcName, NiAVObject *pkFieldObj, float fMagnitude, float fAttenuation,
                                                       bool bUseMaxDistance, float fMaxDistance, NiPoint3 kDirection) :
                                                       NiPSysFieldModifier(pcName, pkFieldObj, fMagnitude, fAttenuation, bUseMaxDistance,
                                                       fMaxDistance) {
    SetDirection(kDirection);
}

NiPSysGravityFieldModifier::NiPSysGravityFieldModifier() {
    NiPoint3 kDown = -NiPoint3::UNIT_Y;
    m_kDirection = kDown;
    m_kUnitDirection = kDown;
    m_kUnitDirection.Unitize();
    if (m_kUnitDirection == NiPoint3::ZERO)
        m_kUnitDirection = -NiPoint3::UNIT_Y;
}

NiObject *NiPSysGravityFieldModifier::CreateClone(NiCloningProcess &kCloning) {
    AutoMemContext memContext(MC_GB_PARTICLES, true, BS_FILE, 162);
    NiPSysGravityFieldModifier *pPSysGravityFieldModifier = new NiPSysGravityFieldModifier;
    NiPSysFieldModifier::CopyMembers(pPSysGravityFieldModifier, kCloning);
    pPSysGravityFieldModifier->SetDirection(m_kDirection);
    return pPSysGravityFieldModifier;
}

void NiPSysGravityFieldModifier::CopyMembers(NiPSysGravityFieldModifier *pkDest, NiCloningProcess &kCloning) {
    NiPSysFieldModifier::CopyMembers(pkDest, kCloning);
    pkDest->SetDirection(m_kDirection);
}

namespace CreateNS_NiPSysGravityFieldModifier {

NiObject *Create() {
    return NiPSysGravityFieldModifier::CreateObject();
}

}  // namespace CreateNS_NiPSysGravityFieldModifier

NiObject *NiPSysGravityFieldModifier::CreateObject() {
    AutoMemContext tempMemContext7(MC_GB_PARTICLES, false, __FILE__, __LINE__);
    return new NiPSysGravityFieldModifier;
}

void NiPSysGravityFieldModifier::LoadBinary(NiStream &kStream) {
    NiPSysFieldModifier::LoadBinary(kStream);
    m_kDirection.LoadBinary(kStream);
    SetDirection(m_kDirection);
}

void NiPSysGravityFieldModifier::LinkObject(NiStream &kStream) {
    NiPSysFieldModifier::LinkObject(kStream);
}

bool NiPSysGravityFieldModifier::RegisterStreamables(NiStream &kStream) {
    return NiPSysFieldModifier::RegisterStreamables(kStream);
}

void NiPSysGravityFieldModifier::SaveBinary(NiStream &kStream) {
    NiPSysFieldModifier::SaveBinary(kStream);
    m_kDirection.SaveBinary(kStream);
}

bool NiPSysGravityFieldModifier::IsEqual(NiObject *pkObject) {
    return NiPSysFieldModifier::IsEqual(pkObject)
        && static_cast<NiPSysGravityFieldModifier *>(pkObject)->m_kDirection.x == m_kDirection.x
        && static_cast<NiPSysGravityFieldModifier *>(pkObject)->m_kDirection.y == m_kDirection.y
        && static_cast<NiPSysGravityFieldModifier *>(pkObject)->m_kDirection.z == m_kDirection.z;
}
