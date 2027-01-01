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

bool NiBlendAccumTransformInterpolator::IsTransformValueSupported() const {
    return true;
}

bool NiBlendAccumTransformInterpolator::InterpolatorIsCorrectType(NiInterpolator *pkInterpolator) const {
    return pkInterpolator->IsTransformValueSupported();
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
