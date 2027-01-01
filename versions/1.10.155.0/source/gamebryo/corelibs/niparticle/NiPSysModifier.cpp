#include <intrin.h>
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/niparticlesystem.h"
#include "gamebryo/corelibs/niparticle/nipsysdata.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifier.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

NiPSysModifier::NiPSysModifier(const BSFixedString &kName, unsigned int uiOrder) {
    m_uiOrder = uiOrder;
    m_pkTarget = 0;
    m_bActive = true;
    SetName(kName);
}

NiPSysModifier::NiPSysModifier() {
    m_uiOrder = 3000;
    m_pkTarget = 0;
    m_bActive = true;
}

NiPSysModifier::~NiPSysModifier() {
}

void NiPSysModifier::Initialize(NiPSysData *, unsigned short, NiPoint3 *) {
}

void NiPSysModifier::HandleReset() {
}

void NiPSysModifier::SetSystemPointer(NiParticleSystem *pkTarget) {
    m_pkTarget = pkTarget;
}

void NiPSysModifier::CopyMembers(NiPSysModifier *pkDest, NiCloningProcess &kCloning) {
    NiObject::CopyMembers(pkDest, kCloning);
    pkDest->SetName(m_kName);
    pkDest->m_uiOrder = m_uiOrder;
    pkDest->m_bActive = m_bActive;
}

void NiPSysModifier::LoadBinary(NiStream &kStream) {
    NiObject::LoadBinary(kStream);
    if (kStream.GetFileVersion() < 0x14010001)
        kStream.LoadCStringAsFixedString(m_kName);
    else
        kStream.LoadFixedString(m_kName);
    NiStreamLoadBinary(kStream, m_uiOrder);
    kStream.ReadLinkID();
    char iValue;
    NiStreamLoadBinary(kStream, iValue);
    m_bActive = iValue != 0;
}

void NiPSysModifier::LinkObject(NiStream &kStream) {
    NiObject::LinkObject(kStream);
    kStream.GetObjectFromLinkID();
}

bool NiPSysModifier::RegisterStreamables(NiStream &kStream) {
    if (!NiObject::RegisterStreamables(kStream))
        return false;
    kStream.RegisterFixedString(m_kName);
    return true;
}

void NiPSysModifier::SaveBinary(NiStream &kStream) {
    NiObject::SaveBinary(kStream);
    kStream.SaveFixedString(m_kName);
    NiStreamSaveBinary(kStream, m_uiOrder);
    kStream.SaveLinkID(m_pkTarget);
    bool bActive = m_bActive;
    NiStreamSaveBinary(kStream, bActive);
}

bool NiPSysModifier::IsEqual(NiObject *pkObject) {
    return NiObject::IsEqual(pkObject) && operator==(m_kName, static_cast<NiPSysModifier *>(pkObject)->m_kName)
        && m_uiOrder == static_cast<NiPSysModifier *>(pkObject)->m_uiOrder
        && m_bActive == static_cast<NiPSysModifier *>(pkObject)->m_bActive;
}
