#include <float.h>
#include "bscore/bscoremath.h"
#include "gamebryo/corelibs/nianimation/niblendinterpolator.h"
#include "gamebryo/corelibs/nianimation/niinterpolator.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

NiBlendInterpolator::NiBlendInterpolator(bool bManagerControlled, float fWeightThreshold,
    unsigned char ucArraySize) : m_ucArraySize(ucArraySize), m_ucInterpCount(0), m_ucSingleIdx(255), m_cHighPriority(-128),
    m_cNextHighPriority(-128), m_pkInterpArray(0), m_pkSingleInterpolator(0), m_fWeightThreshold(fWeightThreshold),
    m_fSingleTime(-FLT_MAX), m_fHighSumOfWeights(-FLT_MAX), m_fNextHighSumOfWeights(-FLT_MAX), m_fHighEaseSpinner(-FLT_MAX) {
    SetManagerControlled(bManagerControlled);
    if (m_ucArraySize > 0)
        m_pkInterpArray = new NiBlendInterpolator::InterpArrayItem[m_ucArraySize];
}

NiBlendInterpolator::NiBlendInterpolator() : m_uFlags(0), m_ucArraySize(0), m_ucInterpCount(0), m_ucSingleIdx(255), m_pkInterpArray(0),
    m_pkSingleInterpolator(0), m_fWeightThreshold(0.0f) {
    m_cHighPriority = -128;
    m_cNextHighPriority = -128;
    m_fSingleTime = -FLT_MAX;
    m_fHighSumOfWeights = -FLT_MAX;
    m_fNextHighSumOfWeights = -FLT_MAX;
    m_fHighEaseSpinner = -FLT_MAX;
}

unsigned char NiBlendInterpolator::GetHighestWeightedIndex() const {
    if (m_ucInterpCount == 1)
        return m_ucSingleIdx;
    float fHighestWeight = 0.0f;
    unsigned char ucHighIndex = 255;
    for (unsigned char uc = 0; uc < m_ucArraySize; ++uc) {
        if (m_pkInterpArray[uc].m_spInterpolator && m_pkInterpArray[uc].m_fNormalizedWeight > fHighestWeight) {
            ucHighIndex = uc;
            fHighestWeight = m_pkInterpArray[uc].m_fNormalizedWeight;
        }
    }
    if (ucHighIndex == 255)
        return 255;
    return ucHighIndex;
}

void NiBlendInterpolator::InterpArrayItem::LoadBinary(NiStream &kStream) {
    NiObject *pResolveLinkID = kStream.ResolveLinkID();
    m_spInterpolator = static_cast<NiInterpolator *>(pResolveLinkID);
    NiStreamLoadBinary(kStream, m_fWeight);
    NiStreamLoadBinary(kStream, m_fNormalizedWeight);
    NiStreamLoadBinary(kStream, m_cPriority);
    NiStreamLoadBinary(kStream, m_fEaseSpinner);
}

void NiBlendInterpolator::InterpArrayItem::SaveBinary(NiStream &kStream) {
    kStream.SaveLinkID(m_spInterpolator);
    NiStreamSaveBinary(kStream, m_fWeight);
    NiStreamSaveBinary(kStream, m_fNormalizedWeight);
    NiStreamSaveBinary(kStream, m_cPriority);
    NiStreamSaveBinary(kStream, m_fEaseSpinner);
}

void NiBlendInterpolator::InterpArrayItem::RegisterStreamables(NiStream &kStream) {
    if (m_spInterpolator)
        m_spInterpolator->RegisterStreamables(kStream);
}

bool NiBlendInterpolator::InterpArrayItem::IsEqual(NiBlendInterpolator::InterpArrayItem &kDest) {
    if ((m_spInterpolator && !kDest.m_spInterpolator) || (!m_spInterpolator && kDest.m_spInterpolator))
        return false;
    if (m_spInterpolator && !m_spInterpolator->IsEqual(kDest.m_spInterpolator))
        return false;
    if (m_fWeight != kDest.m_fWeight || m_fNormalizedWeight != kDest.m_fNormalizedWeight || m_cPriority != kDest.m_cPriority
        || m_fEaseSpinner != kDest.m_fEaseSpinner)
        return false;
    return true;
}

void NiBlendInterpolator::LinkObject(NiStream &kStream) {
    NiInterpolator::LinkObject(kStream);
}

bool NiBlendInterpolator::IsEqual(NiObject *pkObject) {
    if (!NiInterpolator::IsEqual(pkObject))
        return false;
    if (m_ucArraySize != static_cast<NiBlendInterpolator *>(pkObject)->m_ucArraySize)
        return false;
    for (unsigned char us = 0; us < m_ucArraySize; ++us) {
        if (!m_pkInterpArray[us].IsEqual(static_cast<NiBlendInterpolator *>(pkObject)->m_pkInterpArray[us]))
            return false;
    }
    if (m_uFlags == static_cast<NiBlendInterpolator *>(pkObject)->m_uFlags
        && m_fWeightThreshold == static_cast<NiBlendInterpolator *>(pkObject)->m_fWeightThreshold
        && m_ucInterpCount == static_cast<NiBlendInterpolator *>(pkObject)->m_ucInterpCount
        && m_ucSingleIdx == static_cast<NiBlendInterpolator *>(pkObject)->m_ucSingleIdx && (!m_pkSingleInterpolator
        || m_pkSingleInterpolator->IsEqual(static_cast<NiBlendInterpolator *>(pkObject)->m_pkSingleInterpolator))
        && m_pkSingleInterpolator == static_cast<NiBlendInterpolator *>(pkObject)->m_pkSingleInterpolator
        && m_fSingleTime == static_cast<NiBlendInterpolator *>(pkObject)->m_fSingleTime
        && m_cHighPriority == static_cast<NiBlendInterpolator *>(pkObject)->m_cHighPriority
        && m_cNextHighPriority == static_cast<NiBlendInterpolator *>(pkObject)->m_cNextHighPriority)
        return true;
    return false;
}

void NiBlendInterpolator::GetActiveTimeRangeImpl(float &arBegin, float &arEnd) const {
    arBegin = FLT_MAX;
    arEnd = -FLT_MAX;
    int n = m_ucArraySize;
    for (unsigned char curInterpolator = 0; curInterpolator < n; ++curInterpolator) {
        NiInterpolator *pinterpolator = m_ucInterpCount == 1
            && curInterpolator == m_ucSingleIdx ? m_pkSingleInterpolator : m_pkInterpArray[curInterpolator].m_spInterpolator;
        if (pinterpolator) {
            float curEnd = 0.0f;
            float curBegin = 0.0f;
            pinterpolator->GetActiveTimeRange(curEnd, curBegin, false);
            arBegin = BSMIN(arBegin, curEnd);
            arEnd = BSMAX(arEnd, curBegin);
        }
    }
}
