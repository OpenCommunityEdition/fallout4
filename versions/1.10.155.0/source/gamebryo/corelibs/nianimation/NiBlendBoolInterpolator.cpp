#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nianimation/niblendboolinterpolator.h"
#include "gamebryo/corelibs/nianimation/niblendinterpolator.h"
#include "gamebryo/corelibs/nianimation/niinterpolator.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

#undef BS_FILE
#define BS_FILE "NiBlendBoolInterpolator.cpp"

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

NiObject *NiBlendBoolInterpolator::CreateClone(NiCloningProcess &kCloning) {
    AutoMemContext tempMemContext(MC_GB_ANIMATION, true, BS_FILE, 155);
    NiBlendBoolInterpolator *pkObject = new NiBlendBoolInterpolator;
    NiBlendInterpolator::CopyMembers(pkObject, kCloning);
    pkObject->m_bBoolValue = m_bBoolValue;
    return pkObject;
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

NiObject *NiBlendBoolInterpolator::CreateObject() {
    AutoMemContext tempMemContext(MC_GB_ANIMATION, true, BS_FILE, 169);
    return new NiBlendBoolInterpolator;
}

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

bool NiBlendBoolInterpolator::IsEqual(NiObject *pkObject) {
    if (!NiBlendInterpolator::IsEqual(pkObject))
        return false;
    if (m_bBoolValue != static_cast<NiBlendBoolInterpolator *>(pkObject)->m_bBoolValue)
        return false;
    return true;
}
