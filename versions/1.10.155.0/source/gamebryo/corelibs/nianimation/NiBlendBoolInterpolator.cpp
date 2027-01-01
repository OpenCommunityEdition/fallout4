#include "gamebryo/corelibs/nianimation/niblendboolinterpolator.h"
#include "gamebryo/corelibs/nianimation/niblendinterpolator.h"
#include "gamebryo/corelibs/nianimation/niinterpolator.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

NiBlendBoolInterpolator::NiBlendBoolInterpolator(bool bManagerControlled, float fWeightThreshold,
    unsigned char ucArraySize) : NiBlendInterpolator(bManagerControlled, fWeightThreshold, ucArraySize) {
    m_bBoolValue = INVALID_BOOL;
}

NiBlendBoolInterpolator::NiBlendBoolInterpolator() {
    m_bBoolValue = INVALID_BOOL;
}

bool NiBlendBoolInterpolator::IsBoolValueSupported() const {
    return true;
}

bool NiBlendBoolInterpolator::InterpolatorIsCorrectType(NiInterpolator *pkInterpolator) const {
    return pkInterpolator->IsBoolValueSupported();
}

bool NiBlendBoolInterpolator::StoreSingleValue(float fTime, NiObjectNET *pkInterpTarget, bool &bValue) {
    if (m_uFlags.QFlags() & 1)
        fTime = m_fSingleTime;
    if (fTime == INVALID_TIME)
        return false;
    if (m_pkSingleInterpolator->Update(fTime, pkInterpTarget, bValue)) {
        m_bBoolValue = bValue;
        return true;
    }
    bValue = false;
    m_bBoolValue = INVALID_BOOL;
    return false;
}

void NiBlendBoolInterpolator::CopyMembers(NiBlendBoolInterpolator *pkDest, NiCloningProcess &kCloning) {
    NiBlendInterpolator::CopyMembers(pkDest, kCloning);
    pkDest->m_bBoolValue = m_bBoolValue;
}

namespace CreateNS_NiBlendBoolInterpolator {

NiObject *Create() {
    return NiBlendBoolInterpolator::CreateObject();
}

}  // namespace CreateNS_NiBlendBoolInterpolator

void NiBlendBoolInterpolator::LoadBinary(NiStream &kStream) {
    NiBlendInterpolator::LoadBinary(kStream);
    NiBinaryStream *s = &kStream.Istr();
    s->Read(&m_bBoolValue, 1);
}

void NiBlendBoolInterpolator::LinkObject(NiStream &kStream) {
    NiBlendInterpolator::LinkObject(kStream);
}

bool NiBlendBoolInterpolator::RegisterStreamables(NiStream &kStream) {
    return NiBlendInterpolator::RegisterStreamables(kStream);
}

void NiBlendBoolInterpolator::SaveBinary(NiStream &kStream) {
    NiBlendInterpolator::SaveBinary(kStream);
    NiBinaryStream *s = &kStream.Ostr();
    s->Write(&m_bBoolValue, 1);
}
