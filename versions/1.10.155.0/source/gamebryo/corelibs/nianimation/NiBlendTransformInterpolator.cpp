#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nianimation/niblendinterpolator.h"
#include "gamebryo/corelibs/nianimation/niblendtransforminterpolator.h"
#include "gamebryo/corelibs/nianimation/niinterpolator.h"
#include "gamebryo/corelibs/nianimation/niquattransform.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nistream.h"

extern __declspec(thread) MEM_CONTEXT etMemContextS;

NiBlendTransformInterpolator::NiBlendTransformInterpolator(bool bManagerControlled, float fWeightThreshold,
    unsigned char ucArraySize) : NiBlendInterpolator(bManagerControlled, fWeightThreshold, ucArraySize) {
}

NiBlendTransformInterpolator::NiBlendTransformInterpolator() {
}

bool NiBlendTransformInterpolator::IsTransformValueSupported() const {
    return true;
}

bool NiBlendTransformInterpolator::InterpolatorIsCorrectType(NiInterpolator *pkInterpolator) const {
    return pkInterpolator->IsTransformValueSupported();
}

bool NiBlendTransformInterpolator::Update(float fTime, NiObjectNET *pkInterpTarget, NiQuatTransform &kValue) {
    bool bReturnValue = false;
    if (m_ucInterpCount == 1) {
        bReturnValue = StoreSingleValue(fTime, pkInterpTarget, kValue);
    } else if (m_ucInterpCount > 0) {
        ComputeNormalizedWeights();
        bReturnValue = BlendValues(fTime, pkInterpTarget, kValue);
    }
    m_fLastTime = fTime;
    return bReturnValue;
}

NiObject *NiBlendTransformInterpolator::CreateClone(NiCloningProcess &kCloning) {
    AutoMemContext memContext(MC_GB_ANIMATION, true, __FILE__, __LINE__);
    NiBlendTransformInterpolator *pBlendTransformInterpolator = new NiBlendTransformInterpolator;
    NiBlendInterpolator::CopyMembers(pBlendTransformInterpolator, kCloning);
    return pBlendTransformInterpolator;
}

void NiBlendTransformInterpolator::CreateCloneInPlace(NiBlendTransformInterpolator *pkClone, NiCloningProcess &kCloning) {
    NiBlendInterpolator::CopyMembers(pkClone, kCloning);
}

void NiBlendTransformInterpolator::CopyMembers(NiBlendTransformInterpolator *pkDest, NiCloningProcess &kCloning) {
    NiBlendInterpolator::CopyMembers(pkDest, kCloning);
}

namespace CreateNS_NiBlendTransformInterpolator {

NiObject *Create() {
    return NiBlendTransformInterpolator::CreateObject();
}

}  // namespace CreateNS_NiBlendTransformInterpolator

void NiBlendTransformInterpolator::LoadBinary(NiStream &kStream) {
    NiBlendInterpolator::LoadBinary(kStream);
}

void NiBlendTransformInterpolator::LinkObject(NiStream &kStream) {
    NiBlendInterpolator::LinkObject(kStream);
}

bool NiBlendTransformInterpolator::RegisterStreamables(NiStream &kStream) {
    return NiBlendInterpolator::RegisterStreamables(kStream);
}

void NiBlendTransformInterpolator::SaveBinary(NiStream &kStream) {
    NiBlendInterpolator::SaveBinary(kStream);
}

bool NiBlendTransformInterpolator::IsEqual(NiObject *pkObject) {
    bool bResult = NiBlendInterpolator::IsEqual(pkObject);
    return bResult != false;
}
