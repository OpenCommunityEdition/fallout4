#include "gamebryo/corelibs/nianimation/niblendinterpolator.h"
#include "gamebryo/corelibs/nianimation/niblendpoint3interpolator.h"
#include "gamebryo/corelibs/nianimation/niinterpolator.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nistream.h"

bool NiBlendPoint3Interpolator::IsPoint3ValueSupported() const {
    return true;
}

bool NiBlendPoint3Interpolator::Update(float fTime, NiObjectNET *pkInterpTarget, NiPoint3 &kValue) {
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

namespace CreateNS_NiBlendPoint3Interpolator {

NiObject *Create() {
    return NiBlendPoint3Interpolator::CreateObject();
}

}  // namespace CreateNS_NiBlendPoint3Interpolator

void NiBlendPoint3Interpolator::LoadBinary(NiStream &kStream) {
    NiBlendInterpolator::LoadBinary(kStream);
    m_kPoint3Value.LoadBinary(kStream);
    if (m_kPoint3Value != INVALID_POINT3)
        m_bValidValue = true;
}

void NiBlendPoint3Interpolator::LinkObject(NiStream &kStream) {
    NiBlendInterpolator::LinkObject(kStream);
}

bool NiBlendPoint3Interpolator::RegisterStreamables(NiStream &kStream) {
    return NiBlendInterpolator::RegisterStreamables(kStream);
}

void NiBlendPoint3Interpolator::SaveBinary(NiStream &kStream) {
    NiBlendInterpolator::SaveBinary(kStream);
    m_kPoint3Value.SaveBinary(kStream);
}

bool NiBlendPoint3Interpolator::IsEqual(NiObject *pkObject) {
    if (!NiBlendInterpolator::IsEqual(pkObject))
        return false;
    if (m_kPoint3Value.x != static_cast<NiBlendPoint3Interpolator *>(pkObject)->m_kPoint3Value.x
        || m_kPoint3Value.y != static_cast<NiBlendPoint3Interpolator *>(pkObject)->m_kPoint3Value.y
        || m_kPoint3Value.z != static_cast<NiBlendPoint3Interpolator *>(pkObject)->m_kPoint3Value.z)
        return false;
    return true;
}
