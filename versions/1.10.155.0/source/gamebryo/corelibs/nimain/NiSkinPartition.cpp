#include "gamebryo/corelibs/nimain/bsgeometrysegmentdata.h"
#include "gamebryo/corelibs/nimain/irendererresourcemanager.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niskinpartition.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"
#include "gamebryo/corelibs/nimain/nitset.h"
#include "gamebryo/corelibs/nisystem/nimemorydefines.h"

void _NiFree(void *);

unsigned int NiSkinPartition::VertexInteractions::GetBone(unsigned int i) const {
    return m_pBase[i].m_uiBone;
}

float NiSkinPartition::VertexInteractions::FindWeight(unsigned int uiBone) const {
    for (unsigned int i = 0; i < m_uiUsed; ++i) {
        if (m_pBase[i].m_uiBone == uiBone)
            return m_pBase[i].m_fWeight;
    }
    return 0.0f;
}

void NiSkinPartition::VertexInteractions::Unitize() {
    float fWeightSum = 0.0f;
    unsigned int b = 0;
    for (; b < m_uiUsed; ++b)
        fWeightSum += m_pBase[b].m_fWeight;
    float fScale = 1.0f / fWeightSum;
    for (unsigned int j = 0; j < m_uiUsed; ++j)
        m_pBase[j].m_fWeight *= fScale;
}

void NiSkinPartition::VertexInteractions::Truncate(unsigned int uiBones) {
    m_uiUsed = uiBones;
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

unsigned int NiSkinPartition::BoneSet::MergedSize(const NiSkinPartition::BoneSet &kThat) const {
    unsigned int uiMergeSize = 65535;
    unsigned int thatIndex = 0;
    unsigned int uiValue = 0;
    unsigned int mergedSize = 0;
    unsigned short uiOtherValue = GetAt(uiValue);
    unsigned int thatBone = kThat.GetAt(thatIndex);
    while (uiOtherValue != uiMergeSize || static_cast<unsigned short>(thatBone) != uiMergeSize) {
        unsigned short thatBoneIndex = thatBone;
        if (thatBoneIndex < uiOtherValue) {
            unsigned int nextIndex = thatIndex + 1;
            thatBone = nextIndex < kThat.m_uiUsed ? kThat.GetAt(nextIndex) : uiMergeSize;
            thatIndex = nextIndex;
        } else {
            if (thatBoneIndex == uiOtherValue) {
                unsigned int otherNextIndex = thatIndex + 1;
                thatBone = otherNextIndex < kThat.m_uiUsed ? kThat.GetAt(otherNextIndex) : uiMergeSize;
                thatIndex = otherNextIndex;
            }
            unsigned int newNextIndex = uiValue + 1;
            uiOtherValue = newNextIndex < m_uiUsed ? GetAt(newNextIndex) : uiMergeSize;
            uiValue = newNextIndex;
        }
        ++mergedSize;
    }
    return mergedSize;
}

void NiSkinPartition::BoneSet::Merge(const NiSkinPartition::BoneSet &kThat) {
    unsigned short usNext = 65535;
    unsigned short leftBone = *m_pBase;
    unsigned int uiNewAlloced = *kThat.m_pBase;
    unsigned int uiMergeSize = 0;
    unsigned int left = 0;
    unsigned int mergedCount = 0;
    unsigned int mergedCapacity = m_uiUsed + kThat.m_uiUsed;
    unsigned short *pusNewBase = static_cast<unsigned short *>(_NiMalloc(static_cast<unsigned __int64>(mergedCapacity) * 2));
    while (leftBone != usNext || static_cast<unsigned short>(uiNewAlloced) != usNext) {
        unsigned short bone;
        if (static_cast<unsigned short>(uiNewAlloced) < leftBone) {
            bone = uiNewAlloced;
            unsigned int index = ++uiMergeSize;
            uiNewAlloced = index < kThat.m_uiUsed ? kThat.GetAt(index) : 65535;
        } else {
            bone = leftBone;
            if (static_cast<unsigned short>(uiNewAlloced) == leftBone) {
                unsigned int uiValue = ++uiMergeSize;
                uiNewAlloced = uiValue < kThat.m_uiUsed ? kThat.GetAt(uiValue) : 65535;
            }
            unsigned int otherIndex = ++left;
            leftBone = otherIndex < m_uiUsed ? GetAt(otherIndex) : 65535;
        }
        pusNewBase[mergedCount++] = bone;
    }
    _NiFree(m_pBase);
    m_uiAlloced = mergedCapacity;
    m_pBase = pusNewBase;
    m_uiUsed = mergedCount;
}

NiSkinPartition::BoneSetMerger::BoneSetMerger(const NiSkinPartition::BoneSet &kSet0, const NiSkinPartition::BoneSet &kSet1) :
                                              m_kSet0(kSet0), m_kSet1(kSet1) {
    m_uiIndex[0] = 0;
    m_uiIndex[1] = 0;
    m_usEl[0] = *kSet0.GetBase();
    m_usEl[1] = *kSet1.GetBase();
}

bool NiSkinPartition::BoneSetMerger::Done() const {
    return m_usEl[0] == 0xFFFF && m_usEl[1] == 0xFFFF;
}

unsigned short NiSkinPartition::BoneSetMerger::GetNext() {
    unsigned short usValue = m_usEl[1];
    unsigned short usValue2 = m_usEl[0];
    if (usValue < usValue2) {
        ++m_uiIndex[1];
        m_usEl[1] = m_uiIndex[1] < m_kSet1.GetSize() ? m_kSet1.GetBase()[m_uiIndex[1]] : 0xFFFF;
        return usValue;
    }
    if (usValue == usValue2) {
        ++m_uiIndex[1];
        m_usEl[1] = static_cast<unsigned short>(m_uiIndex[1] < m_kSet1.GetSize() ? m_kSet1.GetBase()[m_uiIndex[1]] : 0xFFFF);
    }
    ++m_uiIndex[0];
    m_usEl[0] = static_cast<unsigned short>(m_uiIndex[0] < m_kSet0.GetSize() ? m_kSet0.GetBase()[m_uiIndex[0]] : 0xFFFF);
    return usValue2;
}

NiSkinPartition::Partition::Partition() : pRendererData(0), uiVertexDesc(0) {
    spSegmentData = 0;
    m_pusBones = 0;
    m_pfWeights = 0;
    m_pusVertexMap = 0;
    m_pucBonePalette = 0;
    m_pusTriList = 0;
    m_pusStripLengths = 0;
    m_usVertices = 0;
    m_usTriangles = 0;
    m_usBones = 0;
    m_usStrips = 0;
    m_usBonesPerVertex = 0;
    m_ucLODLevel = 0;
    m_bGlobalVB = false;
}

NiSkinPartition::Partition::~Partition() {
    spSegmentData = 0;
    _NiFree(m_pusBones);
    _NiFree(m_pfWeights);
    _NiFree(m_pusVertexMap);
    _NiFree(m_pucBonePalette);
    _NiFree(m_pusTriList);
    _NiFree(m_pusStripLengths);
    if (pRendererData) {
        IRendererResourceManager::pInstance->DecRefTriShape(pRendererData);
        pRendererData = 0;
    }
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

namespace CreateNS_NiSkinPartition {

NiObject *Create() {
    return NiSkinPartition::CreateObject();
}

}  // namespace CreateNS_NiSkinPartition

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
