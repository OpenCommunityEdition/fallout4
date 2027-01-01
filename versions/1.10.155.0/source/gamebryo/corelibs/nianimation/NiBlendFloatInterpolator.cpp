#include "gamebryo/corelibs/nianimation/niblendfloatinterpolator.h"
#include "gamebryo/corelibs/nianimation/niblendinterpolator.h"
#include "gamebryo/corelibs/nianimation/niinterpolator.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nistream.h"

NiBlendFloatInterpolator::NiBlendFloatInterpolator(bool bManagerControlled, float fWeightThreshold,
    unsigned char ucArraySize) : NiBlendInterpolator(bManagerControlled, fWeightThreshold, ucArraySize) {
    float fValue = INVALID_FLOAT;
    m_fFloatValue = fValue;
}

NiBlendFloatInterpolator::NiBlendFloatInterpolator() {
    float fValue = INVALID_FLOAT;
    m_fFloatValue = fValue;
}

bool NiBlendFloatInterpolator::IsFloatValueSupported() const {
    return true;
}

bool NiBlendFloatInterpolator::Update(float fTime, NiObjectNET *pkInterpTarget, float &fValue) {
    bool bReturnValue = false;
    if (m_ucInterpCount == 1) {
        bReturnValue = StoreSingleValue(fTime, pkInterpTarget, fValue);
    } else if (m_ucInterpCount > 0) {
        ComputeNormalizedWeights();
        bReturnValue = BlendValues(fTime, pkInterpTarget, fValue);
    }
    m_fLastTime = fTime;
    return bReturnValue;
}

namespace CreateNS_NiBlendFloatInterpolator {

NiObject * Create() {
    return NiBlendFloatInterpolator::CreateObject();
}

}  // namespace CreateNS_NiBlendFloatInterpolator

void NiBlendFloatInterpolator::LinkObject(NiStream &kStream) {
    NiBlendInterpolator::LinkObject(kStream);
}

bool NiBlendFloatInterpolator::RegisterStreamables(NiStream &kStream) {
    return NiBlendInterpolator::RegisterStreamables(kStream);
}
