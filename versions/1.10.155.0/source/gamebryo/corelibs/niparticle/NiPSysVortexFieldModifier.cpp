#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/nipsysfieldmodifier.h"
#include "gamebryo/corelibs/niparticle/nipsysvortexfieldmodifier.h"

#undef BS_FILE
#define BS_FILE "NiPSysVortexFieldModifier.cpp"

NiPSysVortexFieldModifier::NiPSysVortexFieldModifier(const char *pcName, NiAVObject *pkFieldObj, float fMagnitude, float fAttenuation,
                                                     bool bUseMaxDistance, float fMaxDistance, NiPoint3 kDirection) :
                                                     NiPSysFieldModifier(pcName, pkFieldObj, fMagnitude, fAttenuation, bUseMaxDistance,
                                                     fMaxDistance), m_kDirection(kDirection) {}

NiPSysVortexFieldModifier::NiPSysVortexFieldModifier() : m_kDirection(NiPoint3::ZERO) {
}

void NiPSysVortexFieldModifier::CopyMembers(NiPSysVortexFieldModifier *pkDest, NiCloningProcess &kCloning) {
    NiPSysFieldModifier::CopyMembers(pkDest, kCloning);
    pkDest->m_kDirection = m_kDirection;
}

namespace CreateNS_NiPSysVortexFieldModifier {

NiObject *Create() {
    return NiPSysVortexFieldModifier::CreateObject();
}

}  // namespace CreateNS_NiPSysVortexFieldModifier

NiObject *NiPSysVortexFieldModifier::CreateObject() {
    AutoMemContext tempMemContext(MC_GB_PARTICLES, true, BS_FILE, 238);
    return new NiPSysVortexFieldModifier;
}

void NiPSysVortexFieldModifier::LoadBinary(NiStream &kStream) {
    NiPSysFieldModifier::LoadBinary(kStream);
    m_kDirection.LoadBinary(kStream);
}

void NiPSysVortexFieldModifier::LinkObject(NiStream &kStream) {
    NiPSysFieldModifier::LinkObject(kStream);
}

bool NiPSysVortexFieldModifier::RegisterStreamables(NiStream &kStream) {
    return NiPSysFieldModifier::RegisterStreamables(kStream);
}

void NiPSysVortexFieldModifier::SaveBinary(NiStream &kStream) {
    NiPSysFieldModifier::SaveBinary(kStream);
    m_kDirection.SaveBinary(kStream);
}

bool NiPSysVortexFieldModifier::IsEqual(NiObject *pkObject) {
    return NiPSysFieldModifier::IsEqual(pkObject)
        && static_cast<NiPSysVortexFieldModifier *>(pkObject)->m_kDirection.x == m_kDirection.x
        && static_cast<NiPSysVortexFieldModifier *>(pkObject)->m_kDirection.y == m_kDirection.y
        && static_cast<NiPSysVortexFieldModifier *>(pkObject)->m_kDirection.z == m_kDirection.z;
}
