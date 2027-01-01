#include "gamebryo/corelibs/nianimation/niblendcolorinterpolator.h"
#include "gamebryo/corelibs/nianimation/niblendinterpolator.h"
#include "gamebryo/corelibs/nianimation/niinterpolator.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nistream.h"

NiBlendColorInterpolator::NiBlendColorInterpolator(bool bManagerControlled, float fWeightThreshold,
    unsigned char ucArraySize) : NiBlendInterpolator(bManagerControlled, fWeightThreshold, ucArraySize), m_kColorValue(INVALID_COLORA),
    m_bValidValue(false) {
}

NiBlendColorInterpolator::NiBlendColorInterpolator() : m_kColorValue(INVALID_COLORA), m_bValidValue(false) {
}

bool NiBlendColorInterpolator::IsColorAValueSupported() const {
    return true;
}

bool NiBlendColorInterpolator::InterpolatorIsCorrectType(NiInterpolator *pkInterpolator) const {
    return pkInterpolator->IsColorAValueSupported();
}

bool NiBlendColorInterpolator::StoreSingleValue(float fTime, NiObjectNET *pkInterpTarget, NiColorA &kValue) {
    float fValue = (m_uFlags.QFlags() & 1) != 0 ? m_fSingleTime : fTime;
    if (fValue != NiBlendInterpolator::INVALID_TIME) {
        if (m_pkSingleInterpolator->Update(fValue, pkInterpTarget, m_kColorValue)) {
            kValue = m_kColorValue;
            return true;
        }
        kValue = NiInterpolator::INVALID_COLORA;
        m_kColorValue = kValue;
        return false;
    }
    return false;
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

void NiBlendColorInterpolator::CopyMembers(NiBlendColorInterpolator *pkDest, NiCloningProcess &kCloning) {
    NiBlendInterpolator::CopyMembers(pkDest, kCloning);
    pkDest->m_kColorValue.r = m_kColorValue.r;
    pkDest->m_kColorValue.g = m_kColorValue.g;
    pkDest->m_kColorValue.b = m_kColorValue.b;
    pkDest->m_kColorValue.a = m_kColorValue.a;
    pkDest->m_bValidValue = m_bValidValue;
}

namespace CreateNS_NiBlendColorInterpolator {

NiObject *Create() {
    return NiBlendColorInterpolator::CreateObject();
}

}  // namespace CreateNS_NiBlendColorInterpolator

void NiBlendColorInterpolator::LoadBinary(NiStream &kStream) {
    NiBlendInterpolator::LoadBinary(kStream);
    m_kColorValue.LoadBinary(kStream);
    if (m_kColorValue != INVALID_COLORA)
        m_bValidValue = true;
}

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
