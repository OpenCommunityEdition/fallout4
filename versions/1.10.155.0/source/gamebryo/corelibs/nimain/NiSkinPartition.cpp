#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niskinpartition.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitset.h"

void _NiFree(void * pvMem);

void NiSkinPartition::VertexInteractions::Unitize() {
    float fWeightSum = 0.0f;
    unsigned int b = 0;
    for (; b < m_uiUsed; ++b)
        fWeightSum += m_pBase[b].m_fWeight;
    float fScale = 1.0f / fWeightSum;
    for (unsigned int j = 0; j < m_uiUsed; ++j)
        m_pBase[j].m_fWeight *= fScale;
}

bool NiSkinPartition::BoneSet::Contains(const NiSkinPartition::BoneSet &kThat) const {
    unsigned int uiThat = 0;
    for (unsigned int uiThis = 0; uiThis < kThat.m_uiUsed; ++uiThis) {
        while (uiThat < m_uiUsed && m_pBase[uiThat] < kThat.m_pBase[uiThis])
            ++uiThat;
        if (uiThat == m_uiUsed || m_pBase[uiThat] != kThat.m_pBase[uiThis])
            return false;
        ++uiThat;
    }
    return true;
}

void NiSkinPartition::Partition::PostPrecache(bool bKeepTriList) {
    _NiFree(m_pfWeights);
    m_pfWeights = 0;
    if (!bKeepTriList) {
        _NiFree(m_pusVertexMap);
        m_pusVertexMap = 0;
    }
    _NiFree(m_pucBonePalette);
    m_pucBonePalette = 0;
    if (!bKeepTriList) {
        _NiFree(m_pusTriList);
        m_pusTriList = 0;
    }
}

unsigned int NiSkinPartition::Partition::GetStripLengthSum() const {
    unsigned int uiStripLengthSum = 0;
    for (unsigned int i = 0; i < m_usStrips; ++i)
        uiStripLengthSum += m_pusStripLengths[i];
    return uiStripLengthSum;
}

NiSkinPartition::NiSkinPartition() {
    m_pkPartitions = 0;
    m_uiPartitions = 0;
    pPositions = 0;
}

void NiSkinPartition::LinkObject(NiStream &kStream) {
    NiObject::LinkObject(kStream);
}

bool NiSkinPartition::RegisterStreamables(NiStream &kStream) {
    return NiObject::RegisterStreamables(kStream);
}
