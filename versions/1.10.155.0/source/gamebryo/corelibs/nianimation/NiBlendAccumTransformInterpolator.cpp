#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nianimation/niblendaccumtransforminterpolator.h"
#include "gamebryo/corelibs/nianimation/niblendinterpolator.h"
#include "gamebryo/corelibs/nianimation/niinterpolator.h"
#include "gamebryo/corelibs/nianimation/niquattransform.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nimatrix3.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"

#undef BS_FILE
#define BS_FILE "NiBlendAccumTransformInterpolator.cpp"
extern __declspec(thread) MEM_CONTEXT etMemContextS;

NiBlendAccumTransformInterpolator::~NiBlendAccumTransformInterpolator() {
    NiBlendAccumTransformInterpolator::AccumArrayItem *pAccumArrayItem = m_pkAccumArray;
    MemoryManager::Instance().Deallocate(pAccumArrayItem);
}

unsigned char NiBlendAccumTransformInterpolator::AddInterpInfo(NiInterpolator *pkInterpolator, float fWeight, char cPriority,
    float fEaseSpinner) {
    unsigned char ucSingleIdx = m_ucSingleIdx;
    unsigned char ucIndex = NiBlendInterpolator::AddInterpInfo(pkInterpolator, fWeight, cPriority, fEaseSpinner);
    if (ucIndex != INVALID_INDEX) {
        m_pkAccumArray[ucIndex].ClearValues();
        if (m_ucInterpCount == 1) {
            m_bReset = true;
        } else if (m_ucInterpCount == 2) {
            if (!m_kAccumulatedTransformValue.IsTransformInvalid() && !m_pkAccumArray[ucSingleIdx].m_kLastValue.IsTransformInvalid())
                m_kAccumulatedTransformValue = m_kAccumulatedTransformValue.HierApply(m_pkAccumArray[ucSingleIdx].m_kLastValue);
            m_pkAccumArray[ucSingleIdx].ClearValues();
        }
    }
    return ucIndex;
}

bool NiBlendAccumTransformInterpolator::GetValue(NiQuatTransform &kValue) const {
    if (m_kAccumulatedTransformValue.IsTransformInvalid())
        return false;
    if (m_ucInterpCount == 1)
        kValue = m_kAccumulatedTransformValue.HierApply(m_pkAccumArray[m_ucSingleIdx].m_kLastValue);
    else
        kValue = m_kAccumulatedTransformValue;
    return true;
}

bool NiBlendAccumTransformInterpolator::IsTransformValueSupported() const {
    return true;
}

bool NiBlendAccumTransformInterpolator::InterpolatorIsCorrectType(NiInterpolator *pkInterpolator) const {
    return pkInterpolator->IsTransformValueSupported();
}

bool NiBlendAccumTransformInterpolator::ReallocateArrays() {
    unsigned char ucOldArraySize = m_ucArraySize;
    bool bReturn = NiBlendInterpolator::ReallocateArrays();
    if (bReturn) {
        AccumArrayItem *pkNewAccumArray = new NiBlendAccumTransformInterpolator::AccumArrayItem[m_ucArraySize];
        for (unsigned char uc = 0; uc < ucOldArraySize; ++uc)
            pkNewAccumArray[uc] = m_pkAccumArray[uc];
        delete[] m_pkAccumArray;
        m_pkAccumArray = pkNewAccumArray;
    }
    return bReturn;
}

NiObject *NiBlendAccumTransformInterpolator::CreateClone(NiCloningProcess &kCloning) {
    AutoMemContext memContext(MC_GB_ANIMATION, true, BS_FILE, 625);
    NiBlendAccumTransformInterpolator *pBlendAccumTransformInterpolator = new NiBlendAccumTransformInterpolator;
    CopyMembers(pBlendAccumTransformInterpolator, kCloning);
    return pBlendAccumTransformInterpolator;
}

namespace CreateNS_NiBlendAccumTransformInterpolator {

NiObject *Create() {
    return NiBlendAccumTransformInterpolator::CreateObject();
}

}  // namespace CreateNS_NiBlendAccumTransformInterpolator

NiObject *NiBlendAccumTransformInterpolator::CreateObject() {
    AutoMemContext tempMemContext6(MC_GB_ANIMATION, false, __FILE__, __LINE__);
    return new NiBlendAccumTransformInterpolator;
}

void NiBlendAccumTransformInterpolator::LoadBinary(NiStream &kStream) {
    NiBlendInterpolator::LoadBinary(kStream);
    unsigned int count = m_ucArraySize;
    AccumArrayItem *array = new NiBlendAccumTransformInterpolator::AccumArrayItem[count];
    m_pkAccumArray = array;
    for (unsigned char uc = 0; uc < m_ucArraySize; ++uc)
        m_pkAccumArray[uc].LoadBinary(kStream);
    m_kAccumulatedTransformValue.LoadBinary(kStream);
}

void NiBlendAccumTransformInterpolator::LinkObject(NiStream &kStream) {
    NiBlendInterpolator::LinkObject(kStream);
}

bool NiBlendAccumTransformInterpolator::RegisterStreamables(NiStream &kStream) {
    return NiBlendInterpolator::RegisterStreamables(kStream);
}

void NiBlendAccumTransformInterpolator::SaveBinary(NiStream &kStream) {
    NiBlendInterpolator::SaveBinary(kStream);
    for (unsigned char uc = 0; uc < m_ucArraySize; ++uc) {
        NiBlendAccumTransformInterpolator::AccumArrayItem *item = &m_pkAccumArray[uc];
        item->SaveBinary(kStream);
    }
    m_kAccumulatedTransformValue.SaveBinary(kStream);
}

bool NiBlendAccumTransformInterpolator::IsEqual(NiObject *pkObject) {
    bool baseMatches = NiBlendInterpolator::IsEqual(pkObject);
    if (!baseMatches)
        return baseMatches;
    return !(m_kAccumulatedTransformValue != static_cast<NiBlendAccumTransformInterpolator *>(pkObject)->m_kAccumulatedTransformValue);
}
