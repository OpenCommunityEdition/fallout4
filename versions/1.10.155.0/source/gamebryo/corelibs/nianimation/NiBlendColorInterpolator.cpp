#include "gamebryo/corelibs/nianimation/niblendcolorinterpolator.h"
#include "gamebryo/corelibs/nianimation/niblendinterpolator.h"
#include "gamebryo/corelibs/nianimation/niinterpolator.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nistream.h"

bool NiBlendColorInterpolator::IsColorAValueSupported() const {
    return true;
}

bool NiBlendColorInterpolator::Update(float fTime, NiObjectNET *pkInterpTarget, NiColorA &kValue) {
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

namespace CreateNS_NiBlendColorInterpolator {

NiObject * Create() {
    return NiBlendColorInterpolator::CreateObject();
}

}  // namespace CreateNS_NiBlendColorInterpolator

void NiBlendColorInterpolator::LinkObject(NiStream &kStream) {
    NiBlendInterpolator::LinkObject(kStream);
}

bool NiBlendColorInterpolator::RegisterStreamables(NiStream &kStream) {
    return NiBlendInterpolator::RegisterStreamables(kStream);
}

void NiBlendColorInterpolator::SaveBinary(NiStream &kStream) {
    NiBlendInterpolator::SaveBinary(kStream);
    m_kColorValue.SaveBinary(kStream);
}

bool NiBlendColorInterpolator::IsEqual(NiObject *pkObject) {
    if (!NiBlendInterpolator::IsEqual(pkObject))
        return false;
    if (m_kColorValue.r != static_cast<NiBlendColorInterpolator *>(pkObject)->m_kColorValue.r
        || m_kColorValue.g != static_cast<NiBlendColorInterpolator *>(pkObject)->m_kColorValue.g
            || m_kColorValue.b != static_cast<NiBlendColorInterpolator *>(pkObject)->m_kColorValue.b
                || m_kColorValue.a != static_cast<NiBlendColorInterpolator *>(pkObject)->m_kColorValue.a)
        return false;
    return true;
}
