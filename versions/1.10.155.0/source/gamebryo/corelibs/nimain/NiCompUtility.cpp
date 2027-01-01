#include "gamebryo/corelibs/nimain/nicomputility.h"
#include "gamebryo/corelibs/nisystem/nimemorydefines.h"

NiCompUtility::NiCompArray NiCompUtility::CompressFloatArray(const float *pfSrcArray, unsigned int uiSrcCount) {
    float fMin;
    float fMax;
    GetMinMax(pfSrcArray, uiSrcCount, fMin, fMax);
    float fOffset = (fMin + fMax) * 0.5f;
    float fHalfRange = (fMax - fMin) * 0.5f;
    NiCompUtility::NiCompArray kArray;
    kArray.m_asArray = static_cast<short *>(_NiMalloc(static_cast<unsigned __int64>(uiSrcCount) * 2));
    kArray.m_fOffset = fOffset;
    kArray.m_fHalfRange = fHalfRange;
    kArray.m_uiNumValues = uiSrcCount;
    for (unsigned int i = 0; i < uiSrcCount; ++i) {
        float fValue = (pfSrcArray[i] - fOffset) * (1.0f / fHalfRange) * 32767.0f;
        if (fValue < -32767.0f) {
            fValue = -32767.0f;
        } else if (fValue > 32767.0f)
            fValue = 32767.0f;
        kArray.m_asArray[i] = static_cast<short>(fValue);
    }
    return kArray;
}

void NiCompUtility::DecompressFloatArray(const short *psSrcArray, unsigned int uiSrcCount, float fOffset, float fHalfRange,
    float *pfDestArray, unsigned int uiDestCount) {
    float multiplicand = fHalfRange * (1.0f / 32767.0f);
    for (unsigned int i = 0; i < uiDestCount; ++i)
        pfDestArray[i] = psSrcArray[i] * multiplicand + fOffset;
}
