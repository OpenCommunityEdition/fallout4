#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nianimation/niinterpolator.h"
#include "gamebryo/corelibs/nianimation/nimorphdata.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

NiMorphData::MorphTarget::MorphTarget() : m_aTargetVerts(0), m_fLegacyWeight(0.0f) {
    m_spLegacyInterpolator = 0;
}

void NiMorphData::MorphTarget::ReplaceTargetVerts(NiPoint3 *aTargetVerts) {
    NiPoint3 *old = m_aTargetVerts;
    MemoryManager::Instance().Deallocate(old);
    m_aTargetVerts = aTargetVerts;
}

const BSFixedString &NiMorphData::MorphTarget::GetName() {
    return m_kName;
}

void NiMorphData::MorphTarget::SetName(const BSFixedString &kName) {
    m_kName = kName;
}

void NiMorphData::MorphTarget::SaveBinary(NiStream &kStream, unsigned int uiNumVerts) {
    kStream.SaveFixedString(m_kName);
    if (uiNumVerts)
        NiStreamSaveBinary(kStream, m_aTargetVerts, static_cast<unsigned __int64>(uiNumVerts));
}

void NiMorphData::MorphTarget::RegisterStreamables(NiStream &kStream) {
    kStream.RegisterFixedString(m_kName);
}

bool NiMorphData::MorphTarget::IsEqual(NiMorphData::MorphTarget *pkOther, unsigned int uiNumVerts) {
    for (unsigned int uiJ = 0; uiJ < uiNumVerts; ++uiJ) {
        NiPoint3 other(pkOther->m_aTargetVerts[uiJ].x, pkOther->m_aTargetVerts[uiJ].y, pkOther->m_aTargetVerts[uiJ].z);
        NiPoint3 vertex = m_aTargetVerts[uiJ];
        if (vertex.x != other.x || vertex.y != other.y || vertex.z != other.z)
            return false;
    }
    if (!operator==(m_kName, pkOther->m_kName))
        return false;
    return true;
}

NiInterpolator *NiMorphData::MorphTarget::GetLegacyInterpolator() {
    return m_spLegacyInterpolator;
}

void NiMorphData::MorphTarget::SetLegacyInterpolator(NiInterpolator *pkInterp) {
    m_spLegacyInterpolator = pkInterp;
}

NiMorphData::NiMorphData() {
    m_uiNumTargets = 0;
    m_uiNumVertsPerTarget = 0;
    m_aMorphTargets = 0;
    m_bRelativeTargets = false;
}

namespace CreateNS_NiMorphData {

NiObject *Create() {
    return NiMorphData::CreateObject();
}

}  // namespace CreateNS_NiMorphData

NiObject *NiMorphData::CreateObject() {
    AutoMemContext tempMemContext5(MC_GB_ANIMATION, false, __FILE__, __LINE__);
    return new NiMorphData;
}

void NiMorphData::LinkObject(NiStream &stream) {
    NiObject::LinkObject(stream);
}

bool NiMorphData::IsEqual(NiObject *pObject) {
    if (!NiObject::IsEqual(pObject))
        return false;
    if (m_uiNumTargets != static_cast<NiMorphData *>(pObject)->m_uiNumTargets
        || m_uiNumVertsPerTarget != static_cast<NiMorphData *>(pObject)->m_uiNumVertsPerTarget
        || m_bRelativeTargets != static_cast<NiMorphData *>(pObject)->m_bRelativeTargets)
        return false;
    unsigned int uiI = m_uiNumTargets;
    unsigned int uiOtherNumTargets = static_cast<NiMorphData *>(pObject)->m_uiNumTargets;
    unsigned int uiNumVerts = m_uiNumVertsPerTarget;
    for (unsigned int i = 0; i < uiI; ++i) {
        if (!(i < uiI ? &m_aMorphTargets[i] : 0)->IsEqual(i < uiOtherNumTargets ? &static_cast<NiMorphData *>(pObject)->m_aMorphTargets[i] : 0, uiNumVerts))
            return false;
    }
    return true;
}
