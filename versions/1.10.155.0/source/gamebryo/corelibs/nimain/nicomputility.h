#pragma once

class NiCompUtility {
public:
    class NiCompArray {
    public:
        short * m_asArray;  // 0x0
        float m_fOffset;  // 0x8
        float m_fHalfRange;  // 0xc
        unsigned int m_uiNumValues;  // 0x10
    };
    static NiCompUtility::NiCompArray CompressFloatArray(const float * pfSrcArray, unsigned int uiSrcCount);
    static void DecompressFloatArray(const short * psSrcArray, unsigned int uiSrcCount, float fOffset, float fHalfRange, float * pfDestArray, unsigned int uiDestCount);
protected:
    static void GetMinMax(const float * pfArray, unsigned int uiCount, float & fMin, float & fMax);
};
