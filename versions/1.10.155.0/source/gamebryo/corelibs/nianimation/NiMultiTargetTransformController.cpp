#include <string.h>
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nianimation/niblendinterpolator.h"
#include "gamebryo/corelibs/nianimation/niblendtransforminterpolator.h"
#include "gamebryo/corelibs/nianimation/niinterpcontroller.h"
#include "gamebryo/corelibs/nianimation/niinterpolator.h"
#include "gamebryo/corelibs/nianimation/nimultitargettransformcontroller.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

unsigned short NiMultiTargetTransformController::GetInterpolatorCount() const {
    return m_usNumInterps;
}

const char *NiMultiTargetTransformController::GetInterpolatorID(unsigned short usIndex) {
    return m_ppkTargets[usIndex]->GetName().QString();
}

unsigned short NiMultiTargetTransformController::GetInterpolatorIndex(const char *pcID) const {
    if (!pcID)
        return INVALID_INDEX;
    for (unsigned short us = 0; us < m_usNumInterps; ++us) {
        NiAVObject *target = m_ppkTargets[us];
        if (target && !strcmp(target->GetName().QString(), pcID))
            return us;
    }
    return INVALID_INDEX;
}

NiInterpolator *NiMultiTargetTransformController::GetInterpolator(unsigned short usIndex) const {
    return &m_pkBlendInterps[usIndex];
}

void NiMultiTargetTransformController::SetInterpolator(NiInterpolator *pkInterpolator, unsigned short usIndex) {
}

void NiMultiTargetTransformController::SynchronizePoseInterpolator(NiInterpolator *pkMultiTransform, unsigned short usIndex) {
}

NiBlendInterpolator *NiMultiTargetTransformController::CreateBlendInterpolator(unsigned short usIndex, bool bManagerControlled,
    bool bAccumulateAnimations, float fWeightThreshold, unsigned char ucArraySize) const {
    return &m_pkBlendInterps[usIndex];
}

bool NiMultiTargetTransformController::InterpolatorIsCorrectType(NiInterpolator *pkInterpolator, unsigned short usIndex) const {
    return pkInterpolator->IsTransformValueSupported();
}

bool NiMultiTargetTransformController::TargetIsRequiredType() const {
    NiObjectNET *child = m_pkTarget;
    if (!child)
        return false;
    NiRTTI *pkTmp = const_cast<NiRTTI *>(child->GetRTTI());
    if (!pkTmp)
        return false;
    do {
        if (pkTmp == &NiAVObject::ms_RTTI)
            return true;
        pkTmp = const_cast<NiRTTI *>(pkTmp->GetBaseRTTI());
    } while (pkTmp);
    return false;
}

void NiMultiTargetTransformController::CopyMembers(NiMultiTargetTransformController *pkDest, NiCloningProcess &kCloning) {
    NiInterpController::CopyMembers(pkDest, kCloning);
    pkDest->AllocateStorage(m_usNumInterps);
    for (unsigned short us = 0; us < m_usNumInterps; ++us)
        m_pkBlendInterps[us].CreateCloneInPlace(&pkDest->m_pkBlendInterps[us], kCloning);
}

namespace CreateNS_NiMultiTargetTransformController {

NiObject *Create() {
    return NiMultiTargetTransformController::CreateObject();
}

}  // namespace CreateNS_NiMultiTargetTransformController

bool NiMultiTargetTransformController::RegisterStreamables(NiStream &kStream) {
    return NiInterpController::RegisterStreamables(kStream);
}

void NiMultiTargetTransformController::SaveBinary(NiStream &kStream) {
    NiInterpController::SaveBinary(kStream);
    NiStreamSaveBinary(kStream, m_usNumInterps);
    for (unsigned short i = 0; i < m_usNumInterps; ++i)
        kStream.SaveLinkID(m_ppkTargets[i]);
}

unsigned short NiMultiTargetTransformController::GetInterpolatorIndexFx(const BSFixedString &arName) const {
    for (unsigned short us = 0; us < m_usNumInterps; ++us) {
        NiAVObject *target = m_ppkTargets[us];
        if (target && operator==(target->GetName(), arName))
            return us;
    }
    return INVALID_INDEX;
}
