#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nianimation/niblendinterpolator.h"
#include "gamebryo/corelibs/nianimation/niblendpoint3interpolator.h"
#include "gamebryo/corelibs/nianimation/niinterpolator.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nistream.h"

#undef BS_FILE
#define BS_FILE "NiBlendPoint3Interpolator.cpp"

NiBlendPoint3Interpolator::NiBlendPoint3Interpolator(bool bManagerControlled, float fWeightThreshold, unsigned char ucArraySize) :
                                                     NiBlendInterpolator(bManagerControlled, fWeightThreshold, ucArraySize),
                                                     m_kPoint3Value(NiInterpolator::INVALID_POINT3), m_bValidValue(false) {}

NiBlendPoint3Interpolator::NiBlendPoint3Interpolator() : m_kPoint3Value(NiInterpolator::INVALID_POINT3), m_bValidValue(false) {}

bool NiBlendPoint3Interpolator::IsPoint3ValueSupported() const {
    return true;
}

bool NiBlendPoint3Interpolator::InterpolatorIsCorrectType(NiInterpolator *pkInterpolator) const {
    return pkInterpolator->IsPoint3ValueSupported();
}

bool NiBlendPoint3Interpolator::StoreSingleValue(float fTime, NiObjectNET *pkInterpTarget, NiPoint3 &kValue) {
    float fValue = (m_uFlags.QFlags() & 1) != 0 ? m_fSingleTime : fTime;
    if (fValue != NiBlendInterpolator::INVALID_TIME) {
        if (m_pkSingleInterpolator->Update(fValue, pkInterpTarget, m_kPoint3Value)) {
            kValue = m_kPoint3Value;
            return true;
        }
        m_kPoint3Value = NiInterpolator::INVALID_POINT3;
        kValue = m_kPoint3Value;
        return false;
    }
    return false;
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

NiObject *NiBlendPoint3Interpolator::CreateClone(NiCloningProcess &kCloning) {
    AutoMemContext tempMemContext(MC_GB_ANIMATION, true, BS_FILE, 142);
    NiBlendPoint3Interpolator *pkObject = new NiBlendPoint3Interpolator;
    NiBlendInterpolator::CopyMembers(pkObject, kCloning);
    pkObject->m_kPoint3Value = m_kPoint3Value;
    pkObject->m_bValidValue = m_bValidValue;
    return pkObject;
}

void NiBlendPoint3Interpolator::CopyMembers(NiBlendPoint3Interpolator *pkDest, NiCloningProcess &kCloning) {
    NiBlendInterpolator::CopyMembers(pkDest, kCloning);
    pkDest->m_kPoint3Value = m_kPoint3Value;
    pkDest->m_bValidValue = m_bValidValue;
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
