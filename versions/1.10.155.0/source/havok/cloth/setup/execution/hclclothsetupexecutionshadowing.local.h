#pragma once
#include "havok/source/cloth/cloth/operator/convert/hclruntimeconversioninfo.h"

struct ConversionInformation {
    void clear();
    bool needsTempBuffer();
    bool needsElement(unsigned char);
    hclRuntimeConversionInfo m_inputConversion;
    hclRuntimeConversionInfo m_outputConversion;
    bool m_needsTriangles;
};

struct ShadowData {
    ShadowData();
    int m_shadowBufferIdx;
    int m_inputConversionOperatorIndex;
    int m_outputConversionOperatorIndex;
};
