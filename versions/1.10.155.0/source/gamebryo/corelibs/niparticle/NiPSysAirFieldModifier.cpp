#include <float.h>
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/nipsysairfieldmodifier.h"
#include "gamebryo/corelibs/niparticle/nipsysfieldmodifier.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

#undef BS_FILE
#define BS_FILE "NiPSysAirFieldModifier.cpp"
extern __declspec(thread) MEM_CONTEXT etMemContextS;

NiPSysAirFieldModifier::NiPSysAirFieldModifier(const char *pcName, NiAVObject *pkFieldObj, float fMagnitude, float fAttenuation,
    bool bUseMaxDistance, float fMaxDistance, NiPoint3 kDirection, float fAirFriction, float fInheritVelocity, bool bInheritRotation,
    bool bComponentOnly, bool bEnableSpread, float fSpread) : NiPSysFieldModifier(pcName, pkFieldObj, fMagnitude, fAttenuation,
    bUseMaxDistance, fMaxDistance), m_bInheritRotation(bInheritRotation), m_bComponentOnly(bComponentOnly), m_bEnableSpread(bEnableSpread) {
    SetDirection(kDirection);
    float upperBound = 1.0f;
    float fValue = fAirFriction;
    if (fValue < 0.0f) {
        fValue = 0.0f;
    } else if (fValue > upperBound)
        fValue = upperBound;
    m_fAirFriction = fValue;
    float fOtherValue = fInheritVelocity;
    if (fOtherValue < 0.0f) {
        fOtherValue = 0.0f;
    } else if (fOtherValue > upperBound)
        fOtherValue = upperBound;
    m_fInheritVelocity = fOtherValue;
    float fNewValue = fSpread;
    if (fNewValue < 0.0f) {
        fNewValue = 0.0f;
    } else if (fNewValue > upperBound)
        fNewValue = upperBound;
    m_fSpread = fNewValue;
    m_kLastFieldPosition = m_ckUninitializePosition;
    m_fLastUpdateTime = FLT_MAX;
}

NiPSysAirFieldModifier::NiPSysAirFieldModifier() : m_bInheritRotation(false), m_bComponentOnly(false), m_bEnableSpread(false) {
    SetDirection(-NiPoint3::UNIT_X);
    m_fAirFriction = 0.0f;
    m_fInheritVelocity = 0.0f;
    m_fSpread = 0.0f;
    m_kLastFieldPosition = m_ckUninitializePosition;
    m_fLastUpdateTime = FLT_MAX;
}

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

void NiPSysAirFieldModifier::LoadBinary(NiStream &kStream) {
    NiPSysFieldModifier::LoadBinary(kStream);
    m_kDirection.LoadBinary(kStream);
    SetDirection(m_kDirection);
    NiStreamLoadBinary(kStream, m_fAirFriction);
    NiStreamLoadBinary(kStream, m_fInheritVelocity);
    char iValue;
    NiStreamLoadBinary(kStream, iValue);
    m_bInheritRotation = iValue != 0;
    NiStreamLoadBinary(kStream, iValue);
    m_bComponentOnly = iValue != 0;
    NiStreamLoadBinary(kStream, iValue);
    m_bEnableSpread = iValue != 0;
    NiStreamLoadBinary(kStream, m_fSpread);
}

void NiPSysAirFieldModifier::LinkObject(NiStream &kStream) {
    NiPSysFieldModifier::LinkObject(kStream);
}

bool NiPSysAirFieldModifier::RegisterStreamables(NiStream &kStream) {
    return NiPSysFieldModifier::RegisterStreamables(kStream);
}

void NiPSysAirFieldModifier::SaveBinary(NiStream &kStream) {
    NiPSysFieldModifier::SaveBinary(kStream);
    m_kDirection.SaveBinary(kStream);
    NiStreamSaveBinary(kStream, m_fAirFriction);
    NiStreamSaveBinary(kStream, m_fInheritVelocity);
    bool bInheritRotation = m_bInheritRotation;
    NiStreamSaveBinary(kStream, bInheritRotation);
    bInheritRotation = m_bComponentOnly;
    NiStreamSaveBinary(kStream, bInheritRotation);
    bInheritRotation = m_bEnableSpread;
    NiStreamSaveBinary(kStream, bInheritRotation);
    NiStreamSaveBinary(kStream, m_fSpread);
}

bool NiPSysAirFieldModifier::IsEqual(NiObject *pkObject) {
    return NiPSysFieldModifier::IsEqual(pkObject) && static_cast<NiPSysAirFieldModifier *>(pkObject)->m_kDirection.x == m_kDirection.x
        && static_cast<NiPSysAirFieldModifier *>(pkObject)->m_kDirection.y == m_kDirection.y
        && static_cast<NiPSysAirFieldModifier *>(pkObject)->m_kDirection.z == m_kDirection.z;
}
