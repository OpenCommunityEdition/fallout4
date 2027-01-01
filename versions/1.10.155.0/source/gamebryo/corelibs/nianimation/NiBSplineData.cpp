#include <intrin.h>
#include <string.h>
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nianimation/nibsplinedata.h"
#include "gamebryo/corelibs/nimain/nicomputility.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"
#include "gamebryo/corelibs/nisystem/nimemorydefines.h"

#undef BS_FILE
#define BS_FILE "NiBSplineData.cpp"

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

unsigned int NiBSplineData::InsertControlPoints(const float *pafControlPoints, unsigned int uiCount, unsigned int uiDimension) {
    unsigned int uiNewSize = uiCount * uiDimension + m_uiControlPointCount;
    void *buf = _NiMalloc(static_cast<unsigned __int64>(uiNewSize) * 4);
    unsigned int uiRemainingSizeInBytes = m_uiControlPointCount;
    float *pafNewCPArray = m_pafControlPoints;
    unsigned int uiOldSizeInBytes = uiNewSize * 4;
    unsigned int oldBytes = uiRemainingSizeInBytes * 4;
    float *pafNewCPInsert = static_cast<float *>(buf);
    BSmemcpy(buf, uiOldSizeInBytes, pafNewCPArray, oldBytes);
    unsigned int cnt = m_uiControlPointCount;
    float *rsi = &pafNewCPInsert[cnt];
    unsigned int remain = uiOldSizeInBytes - oldBytes;
    BSmemcpy(rsi, remain, pafControlPoints, remain);
    float *old = m_pafControlPoints;
    m_uiControlPointCount = uiNewSize;
    _NiFree(old);
    unsigned int uiValue = rsi - pafNewCPInsert;
    m_pafControlPoints = pafNewCPInsert;
    return uiValue;
}

unsigned int NiBSplineData::InsertAndCompactControlPoints(const float *pafControlPoints, unsigned int uiCount, unsigned int uiDimension,
    float &fOffset, float &fHalfRange) {
    unsigned int uiNewSize = m_uiCompactControlPointCount + uiCount * uiDimension;
    short *pasNewCPArray = static_cast<short *>(_NiMalloc(static_cast<unsigned __int64>(uiNewSize) * 2));
    NiCompUtility::NiCompArray kArray = NiCompUtility::CompressFloatArray(pafControlPoints, uiCount * uiDimension);
    fHalfRange = kArray.m_fHalfRange;
    fOffset = kArray.m_fOffset;
    unsigned int uiRemainingSizeInBytes = static_cast<unsigned __int64>(uiNewSize) * 2;
    unsigned int uiOldSizeInBytes = static_cast<unsigned __int64>(m_uiCompactControlPointCount) * 2;
    BSmemcpy(pasNewCPArray, uiRemainingSizeInBytes, m_pasCompactControlPoints, uiOldSizeInBytes);
    short *pasNewCPInsert = &pasNewCPArray[m_uiCompactControlPointCount];
    BSmemcpy(pasNewCPInsert, uiRemainingSizeInBytes - uiOldSizeInBytes, kArray.m_asArray, uiRemainingSizeInBytes - uiOldSizeInBytes);
    short *oldBuffer = m_pasCompactControlPoints;
    m_uiCompactControlPointCount = uiNewSize;
    _NiFree(oldBuffer);
    m_pasCompactControlPoints = pasNewCPArray;
    _NiFree(kArray.m_asArray);
    return pasNewCPInsert - pasNewCPArray;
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

NiObject *NiBSplineData::CreateObject() {
    AutoMemContext tempMemContext(MC_GB_ANIMATION, true, BS_FILE, 206);
    return new NiBSplineData;
}

void NiBSplineData::LinkObject(NiStream &stream) {
    NiObject::LinkObject(stream);
}

bool NiBSplineData::RegisterStreamables(NiStream &stream) {
    return NiObject::RegisterStreamables(stream);
}

void NiBSplineData::SaveBinary(NiStream &kStream) {
    NiObject::SaveBinary(kStream);
    NiStreamSaveBinary(kStream, m_uiControlPointCount);
    if (m_uiControlPointCount)
        NiStreamSaveBinary(kStream, m_pafControlPoints, m_uiControlPointCount);
    NiStreamSaveBinary(kStream, m_uiCompactControlPointCount);
    if (m_uiCompactControlPointCount)
        NiStreamSaveBinary(kStream, m_pasCompactControlPoints, m_uiCompactControlPointCount);
}

bool NiBSplineData::IsEqual(NiObject *pkObject) {
    if (!NiObject::IsEqual(pkObject))
        return false;
    if (static_cast<NiBSplineData *>(pkObject)->m_uiControlPointCount != m_uiControlPointCount
        || static_cast<NiBSplineData *>(pkObject)->m_uiCompactControlPointCount != m_uiCompactControlPointCount)
        return false;
    return true;
}
