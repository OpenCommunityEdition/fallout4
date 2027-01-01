#pragma once

class NiCompUtility {
public:
    class NiCompArray {
    public:
        short *m_asArray;
        float m_fOffset;
        float m_fHalfRange;
        unsigned int m_uiNumValues;
    };
    static NiCompArray CompressFloatArray(const float *pfSrcArray, unsigned int uiSrcCount);
    static void DecompressFloatArray(const short *psSrcArray, unsigned int uiSrcCount, float fOffset, float fHalfRange, float *pfDestArray, unsigned int uiDestCount);
protected:
    static void GetMinMax(const float *pfArray, unsigned int uiCount, float &fMin, float &fMax);
};
