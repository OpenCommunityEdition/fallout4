#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nianimation/niblendfloatinterpolator.h"
#include "gamebryo/corelibs/nianimation/niblendinterpolator.h"
#include "gamebryo/corelibs/nianimation/niinterpolator.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

#undef BS_FILE
#define BS_FILE "NiBlendFloatInterpolator.cpp"

NiBlendFloatInterpolator::NiBlendFloatInterpolator(bool bManagerControlled, float fWeightThreshold,
    unsigned char ucArraySize) : NiBlendInterpolator(bManagerControlled, fWeightThreshold, ucArraySize) {
    m_fFloatValue = INVALID_FLOAT;
}

NiBlendFloatInterpolator::NiBlendFloatInterpolator() {
    m_fFloatValue = INVALID_FLOAT;
}

bool NiBlendFloatInterpolator::IsFloatValueSupported() const {
    return true;
}

bool NiBlendFloatInterpolator::InterpolatorIsCorrectType(NiInterpolator *pkInterpolator) const {
    return pkInterpolator->IsFloatValueSupported();
}

bool NiBlendFloatInterpolator::StoreSingleValue(float fTime, NiObjectNET *pkInterpTarget, float &fValue) {
    float fValue2 = (m_uFlags.QFlags() & 1) != 0 ? m_fSingleTime : fTime;
    if (fValue2 == NiBlendInterpolator::INVALID_TIME)
        return false;
    if (m_pkSingleInterpolator->Update(fValue2, pkInterpTarget, m_fFloatValue)) {
        fValue = m_fFloatValue;
        return true;
    }
    m_fFloatValue = NiInterpolator::INVALID_FLOAT;
    fValue = NiInterpolator::INVALID_FLOAT;
    return false;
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

NiObject *NiBlendFloatInterpolator::CreateClone(NiCloningProcess &kCloning) {
    AutoMemContext tempMemContext(MC_GB_ANIMATION, true, BS_FILE, 141);
    NiBlendFloatInterpolator *pkObject = new NiBlendFloatInterpolator;
    NiBlendInterpolator::CopyMembers(pkObject, kCloning);
    pkObject->m_fFloatValue = m_fFloatValue;
    return pkObject;
}

void NiBlendFloatInterpolator::CopyMembers(NiBlendFloatInterpolator *pkDest, NiCloningProcess &kCloning) {
    NiBlendInterpolator::CopyMembers(pkDest, kCloning);
    pkDest->m_fFloatValue = m_fFloatValue;
}

namespace CreateNS_NiBlendFloatInterpolator {

NiObject *Create() {
    return NiBlendFloatInterpolator::CreateObject();
}

}  // namespace CreateNS_NiBlendFloatInterpolator

NiObject *NiBlendFloatInterpolator::CreateObject() {
    AutoMemContext tempMemContext(MC_GB_ANIMATION, true, BS_FILE, 155);
    NiBlendFloatInterpolator *pkObject = new NiBlendFloatInterpolator;
    return pkObject;
}

void NiBlendFloatInterpolator::LoadBinary(NiStream &kStream) {
    NiBlendInterpolator::LoadBinary(kStream);
    NiStreamLoadBinary(kStream, m_fFloatValue);
}

void NiBlendFloatInterpolator::LinkObject(NiStream &kStream) {
    NiBlendInterpolator::LinkObject(kStream);
}

bool NiBlendFloatInterpolator::RegisterStreamables(NiStream &kStream) {
    return NiBlendInterpolator::RegisterStreamables(kStream);
}

void NiBlendFloatInterpolator::SaveBinary(NiStream &kStream) {
    NiBlendInterpolator::SaveBinary(kStream);
    NiStreamSaveBinary(kStream, m_fFloatValue);
}

bool NiBlendFloatInterpolator::IsEqual(NiObject *pkObject) {
    if (!NiBlendInterpolator::IsEqual(pkObject))
        return false;
    if (m_fFloatValue != static_cast<NiBlendFloatInterpolator *>(pkObject)->m_fFloatValue)
        return false;
    return true;
}
