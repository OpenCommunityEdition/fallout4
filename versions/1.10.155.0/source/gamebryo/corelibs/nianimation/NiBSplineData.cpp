#include <intrin.h>
#include "gamebryo/corelibs/nianimation/nibsplinedata.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nimemorydefines.h"

NiBSplineData::NiBSplineData() {
    m_pafControlPoints = 0;
    m_pasCompactControlPoints = 0;
    m_uiControlPointCount = 0;
    m_uiCompactControlPointCount = 0;
}

NiBSplineData::~NiBSplineData() {
    _NiFree(m_pafControlPoints);
    _NiFree(m_pasCompactControlPoints);
}

const float *NiBSplineData::GetControlPoint(unsigned int kHandle, unsigned int uiIndex, unsigned int uiDimension) const {
    return &m_pafControlPoints[static_cast<unsigned __int64>(uiIndex * uiDimension) + kHandle];
}

const short *NiBSplineData::GetCompactControlPoint(unsigned int kHandle, unsigned int uiIndex, unsigned int uiDimension) const {
    return &m_pasCompactControlPoints[static_cast<unsigned __int64>(uiIndex * uiDimension) + kHandle];
}

namespace CreateNS_NiBSplineData {

NiObject *Create() {
    return NiBSplineData::CreateObject();
}

}  // namespace CreateNS_NiBSplineData

void NiBSplineData::LinkObject(NiStream &stream) {
    NiObject::LinkObject(stream);
}

bool NiBSplineData::RegisterStreamables(NiStream &stream) {
    return NiObject::RegisterStreamables(stream);
}

bool NiBSplineData::IsEqual(NiObject *pkObject) {
    if (!NiObject::IsEqual(pkObject))
        return false;
    if (static_cast<NiBSplineData *>(pkObject)->m_uiControlPointCount != m_uiControlPointCount
        || static_cast<NiBSplineData *>(pkObject)->m_uiCompactControlPointCount != m_uiCompactControlPointCount)
        return false;
    return true;
}
