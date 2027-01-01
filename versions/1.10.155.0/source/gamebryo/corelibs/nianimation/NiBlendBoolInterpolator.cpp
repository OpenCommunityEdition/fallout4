#include "gamebryo/corelibs/nianimation/niblendboolinterpolator.h"
#include "gamebryo/corelibs/nianimation/niblendinterpolator.h"
#include "gamebryo/corelibs/nimain/niobject.h"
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
