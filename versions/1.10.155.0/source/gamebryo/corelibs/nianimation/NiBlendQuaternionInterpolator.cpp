#include "gamebryo/corelibs/nianimation/niblendinterpolator.h"
#include "gamebryo/corelibs/nianimation/niblendquaternioninterpolator.h"
#include "gamebryo/corelibs/nianimation/niinterpolator.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/niquaternion.h"
#include "gamebryo/corelibs/nimain/nistream.h"

bool NiBlendQuaternionInterpolator::IsQuaternionValueSupported() const {
    return true;
}

bool NiBlendQuaternionInterpolator::Update(float fTime, NiObjectNET *pkInterpTarget, NiQuaternion &kValue) {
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

namespace CreateNS_NiBlendQuaternionInterpolator {

NiObject * Create() {
    return NiBlendQuaternionInterpolator::CreateObject();
}

}  // namespace CreateNS_NiBlendQuaternionInterpolator

void NiBlendQuaternionInterpolator::LoadBinary(NiStream &kStream) {
    NiBlendInterpolator::LoadBinary(kStream);
    m_kQuaternionValue.LoadBinary(kStream);
}

void NiBlendQuaternionInterpolator::LinkObject(NiStream &kStream) {
    NiBlendInterpolator::LinkObject(kStream);
}

bool NiBlendQuaternionInterpolator::RegisterStreamables(NiStream &kStream) {
    return NiBlendInterpolator::RegisterStreamables(kStream);
}

void NiBlendQuaternionInterpolator::SaveBinary(NiStream &kStream) {
    NiBlendInterpolator::SaveBinary(kStream);
    m_kQuaternionValue.SaveBinary(kStream);
}

bool NiBlendQuaternionInterpolator::IsEqual(NiObject *pkObject) {
    if (!NiBlendInterpolator::IsEqual(pkObject))
        return false;
    if (m_kQuaternionValue.m_fW != static_cast<NiBlendQuaternionInterpolator *>(pkObject)->m_kQuaternionValue.m_fW
        || m_kQuaternionValue.m_fX != static_cast<NiBlendQuaternionInterpolator *>(pkObject)->m_kQuaternionValue.m_fX
            || m_kQuaternionValue.m_fY != static_cast<NiBlendQuaternionInterpolator *>(pkObject)->m_kQuaternionValue.m_fY
                || m_kQuaternionValue.m_fZ != static_cast<NiBlendQuaternionInterpolator *>(pkObject)->m_kQuaternionValue.m_fZ)
        return false;
    return true;
}
