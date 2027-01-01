#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nianimation/niinterpolator.h"
#include "gamebryo/corelibs/nianimation/nimorphdata.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nistream.h"

const BSFixedString &NiMorphData::MorphTarget::GetName() {
    return m_kName;
}

void NiMorphData::MorphTarget::SetName(const BSFixedString &kName) {
    m_kName = kName;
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

namespace CreateNS_NiMorphData {

NiObject * Create() {
    return NiMorphData::CreateObject();
}

}  // namespace CreateNS_NiMorphData

void NiMorphData::LinkObject(NiStream &stream) {
    NiObject::LinkObject(stream);
}
