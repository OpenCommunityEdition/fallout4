#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nianimation/niblendinterpolator.h"
#include "gamebryo/corelibs/nianimation/niblendquaternioninterpolator.h"
#include "gamebryo/corelibs/nianimation/niinterpolator.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/niquaternion.h"
#include "gamebryo/corelibs/nimain/nistream.h"

#undef BS_FILE
#define BS_FILE "NiBlendQuaternionInterpolator.cpp"

NiBlendQuaternionInterpolator::NiBlendQuaternionInterpolator(bool bManagerControlled, float fWeightThreshold,
    unsigned char ucArraySize) : NiBlendInterpolator(bManagerControlled, fWeightThreshold, ucArraySize),
    m_kQuaternionValue(INVALID_QUATERNION) {
}

NiBlendQuaternionInterpolator::NiBlendQuaternionInterpolator() : m_kQuaternionValue(INVALID_QUATERNION) {
}

bool NiBlendQuaternionInterpolator::IsQuaternionValueSupported() const {
    return true;
}

bool NiBlendQuaternionInterpolator::InterpolatorIsCorrectType(NiInterpolator *pkInterpolator) const {
    return pkInterpolator->IsQuaternionValueSupported();
}

bool NiBlendQuaternionInterpolator::StoreSingleValue(float fTime, NiObjectNET *pkInterpTarget, NiQuaternion &kValue) {
    if (GetManagerControlled())
        fTime = m_fSingleTime;
    if (fTime == INVALID_TIME) {
        kValue = INVALID_QUATERNION;
        m_kQuaternionValue = kValue;
        return false;
    }
    if (!m_pkSingleInterpolator->Update(fTime, pkInterpTarget, m_kQuaternionValue)) {
        kValue = INVALID_QUATERNION;
        m_kQuaternionValue = kValue;
        return false;
    }
    kValue = m_kQuaternionValue;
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

void NiBlendQuaternionInterpolator::CopyMembers(NiBlendQuaternionInterpolator *pkDest, NiCloningProcess &kCloning) {
    NiBlendInterpolator::CopyMembers(pkDest, kCloning);
    pkDest->m_kQuaternionValue = m_kQuaternionValue;
}

namespace CreateNS_NiBlendQuaternionInterpolator {

NiObject *Create() {
    return NiBlendQuaternionInterpolator::CreateObject();
}

}  // namespace CreateNS_NiBlendQuaternionInterpolator

NiObject *NiBlendQuaternionInterpolator::CreateObject() {
    AutoMemContext tempMemContext(MC_GB_ANIMATION, true, BS_FILE, 184);
    return new NiBlendQuaternionInterpolator;
}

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
    if (m_kQuaternionValue != static_cast<NiBlendQuaternionInterpolator *>(pkObject)->m_kQuaternionValue)
        return false;
    return true;
}
