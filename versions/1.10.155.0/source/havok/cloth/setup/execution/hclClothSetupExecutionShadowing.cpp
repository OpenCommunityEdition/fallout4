#include "havok/cloth/setup/execution/hclclothsetupexecutionshadowing.local.h"
#include "havok/source/cloth/cloth/operator/convert/hclruntimeconversioninfo.h"

bool ConversionInformation::needsTempBuffer() {
    return m_outputConversion.m_numElementsConverted + m_inputConversion.m_numElementsConverted > 0;
}

ShadowData::ShadowData() : m_shadowBufferIdx(-1), m_inputConversionOperatorIndex(-1), m_outputConversionOperatorIndex(-1) {}
