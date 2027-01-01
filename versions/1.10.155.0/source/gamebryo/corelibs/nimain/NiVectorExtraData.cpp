#include "gamebryo/corelibs/nimain/niextradata.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nivectorextradata.h"

NiVectorExtraData::NiVectorExtraData(const float *pfVector4) {
    m_afVector[0] = *pfVector4;
    m_afVector[1] = pfVector4[1];
    m_afVector[2] = pfVector4[2];
    m_afVector[3] = pfVector4[3];
}

NiVectorExtraData::NiVectorExtraData(NiPoint3 kVector) {
    float fValue = kVector.x;
    float fValue2 = kVector.y;
    float fValue3 = kVector.z;
    m_afVector[3] = 0.0f;
    m_afVector[0] = fValue;
    m_afVector[1] = fValue2;
    m_afVector[2] = fValue3;
}

void NiVectorExtraData::SetValue(const float *pfVector4) {
    m_afVector[0] = *pfVector4;
    m_afVector[1] = pfVector4[1];
    m_afVector[2] = pfVector4[2];
    m_afVector[3] = pfVector4[3];
}

void NiVectorExtraData::SetValue(NiPoint3 pfVector4) {
    m_afVector[0] = pfVector4.x;
    m_afVector[1] = pfVector4.y;
    m_afVector[2] = pfVector4.z;
}

namespace CreateNS_NiVectorExtraData {

NiObject *Create() {
    return NiVectorExtraData::CreateObject();
}

}  // namespace CreateNS_NiVectorExtraData

void NiVectorExtraData::LinkObject(NiStream &kStream) {
    NiExtraData::LinkObject(kStream);
}

bool NiVectorExtraData::RegisterStreamables(NiStream &kStream) {
    return NiExtraData::RegisterStreamables(kStream);
}

bool NiVectorExtraData::IsEqual(NiObject *pObject) {
    if (pObject && m_afVector[0] == static_cast<NiVectorExtraData *>(pObject)->m_afVector[0]
        && m_afVector[1] == static_cast<NiVectorExtraData *>(pObject)->m_afVector[1]
            && m_afVector[2] == static_cast<NiVectorExtraData *>(pObject)->m_afVector[2]
                && m_afVector[3] == static_cast<NiVectorExtraData *>(pObject)->m_afVector[3])
        return true;
    return false;
}
