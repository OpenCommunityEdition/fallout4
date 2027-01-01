#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niskinpartition.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"
#include "gamebryo/corelibs/nimain/nitset.h"
#include "gamebryo/corelibs/nisystem/nimemorydefines.h"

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
    for (unsigned int uiThis = 0; uiThis < kThat.GetSize(); ++uiThis) {
        while (uiThat < GetSize() && GetAt(uiThat) < kThat.GetAt(uiThis))
            ++uiThat;
        if (uiThat == GetSize() || GetAt(uiThat) != kThat.GetAt(uiThis))
            return false;
        ++uiThat;
    }
    return true;
}

bool NiSkinPartition::BoneSetMerger::Done() const {
    return m_usEl[0] == 0xFFFF && m_usEl[1] == 0xFFFF;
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

void NiSkinPartition::Partition::MakeGlobalIndex() {
    if (m_pusTriList && m_pusVertexMap) {
        unsigned short usM_usTriangles = m_usTriangles;
        for (unsigned int i = 0; i < usM_usTriangles * 3; ++i)
            m_pusTriList[i] = m_pusVertexMap[m_pusTriList[i]];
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

bool NiSkinPartition::GetGlobalVB() const {
    if (m_uiPartitions != 0)
        return m_pkPartitions->m_bGlobalVB;
    return false;
}

void NiSkinPartition::UseGlobalVB(bool abTF) {
    unsigned int uiPartitions = m_uiPartitions;
    for (unsigned int i = 0; i < uiPartitions; ++i)
        m_pkPartitions[i].m_bGlobalVB = abTF;
}
