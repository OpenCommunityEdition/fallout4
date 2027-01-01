#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/nipsysbombmodifier.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifier.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

#undef BS_FILE
#define BS_FILE "NiPSysBombModifier.cpp"

NiPSysBombModifier::NiPSysBombModifier() {
    m_pkBombObj = 0;
    NiPoint3 *position = &m_kBombAxis;
    position->x = NiPoint3::UNIT_X.x;
    position->y = NiPoint3::UNIT_X.y;
    position->z = NiPoint3::UNIT_X.z;
    m_fDecay = 0.0f;
    m_fDeltaV = 0.0f;
    m_eDecayType = NONE;
    m_eSymmType = SPHERICAL;
}

NiObject *NiPSysBombModifier::CreateClone(NiCloningProcess &kCloning) {
    AutoMemContext tempMemContext(MC_GB_PARTICLES, true, BS_FILE, 148);
    NiPSysBombModifier *pkObject = new NiPSysBombModifier;
    CopyMembers(pkObject, kCloning);
    return pkObject;
}

void NiPSysBombModifier::CopyMembers(NiPSysBombModifier *pkDest, NiCloningProcess &kCloning) {
    NiPSysModifier::CopyMembers(pkDest, kCloning);
    pkDest->m_kBombAxis = m_kBombAxis;
    pkDest->m_fDecay = m_fDecay;
    pkDest->m_fDeltaV = m_fDeltaV;
    pkDest->m_eDecayType = m_eDecayType;
    NiPSysBombModifier::SymmType eValue = m_eSymmType;
    pkDest->m_eSymmType = eValue;
}

namespace CreateNS_NiPSysBombModifier {

NiObject *Create() {
    return NiPSysBombModifier::CreateObject();
}

}  // namespace CreateNS_NiPSysBombModifier

NiObject *NiPSysBombModifier::CreateObject() {
    AutoMemContext tempMemContext(MC_GB_PARTICLES, true, BS_FILE, 186);
    return new NiPSysBombModifier;
}

void NiPSysBombModifier::LoadBinary(NiStream &kStream) {
    NiPSysModifier::LoadBinary(kStream);
    kStream.ReadLinkID();
    m_kBombAxis.LoadBinary(kStream);
    NiStreamLoadBinary(kStream, m_fDecay);
    NiStreamLoadBinary(kStream, m_fDeltaV);
    NiStreamLoadBinary(kStream, m_eDecayType);
    NiStreamLoadBinary(kStream, m_eSymmType);
}

void NiPSysBombModifier::LinkObject(NiStream &kStream) {
    NiPSysModifier::LinkObject(kStream);
    m_pkBombObj = static_cast<NiAVObject *>(kStream.GetObjectFromLinkID());
}

bool NiPSysBombModifier::RegisterStreamables(NiStream &kStream) {
    return NiPSysModifier::RegisterStreamables(kStream);
}

void NiPSysBombModifier::SaveBinary(NiStream &kStream) {
    NiPSysModifier::SaveBinary(kStream);
    kStream.SaveLinkID(m_pkBombObj);
    m_kBombAxis.SaveBinary(kStream);
    NiStreamSaveBinary(kStream, m_fDecay);
    NiStreamSaveBinary(kStream, m_fDeltaV);
    NiStreamSaveBinary(kStream, m_eDecayType);
    NiStreamSaveBinary(kStream, m_eSymmType);
}

bool NiPSysBombModifier::IsEqual(NiObject *pkObject) {
    return NiPSysModifier::IsEqual(pkObject) && !((m_pkBombObj && !static_cast<NiPSysBombModifier *>(pkObject)->m_pkBombObj)
        || (!m_pkBombObj && static_cast<NiPSysBombModifier *>(pkObject)->m_pkBombObj)) && (!m_pkBombObj
        || !static_cast<NiPSysBombModifier *>(pkObject)->m_pkBombObj
        || m_pkBombObj->IsEqual(static_cast<NiPSysBombModifier *>(pkObject)->m_pkBombObj))
        && m_kBombAxis.x == static_cast<NiPSysBombModifier *>(pkObject)->m_kBombAxis.x
        && m_kBombAxis.y == static_cast<NiPSysBombModifier *>(pkObject)->m_kBombAxis.y
        && m_kBombAxis.z == static_cast<NiPSysBombModifier *>(pkObject)->m_kBombAxis.z
        && m_fDecay == static_cast<NiPSysBombModifier *>(pkObject)->m_fDecay
        && m_fDeltaV == static_cast<NiPSysBombModifier *>(pkObject)->m_fDeltaV
        && m_eDecayType == static_cast<NiPSysBombModifier *>(pkObject)->m_eDecayType
        && m_eSymmType == static_cast<NiPSysBombModifier *>(pkObject)->m_eSymmType;
}
