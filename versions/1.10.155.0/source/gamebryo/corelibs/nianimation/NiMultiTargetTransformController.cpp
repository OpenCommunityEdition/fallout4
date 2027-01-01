#include <string.h>
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bscore/newoverloads.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nianimation/niblendinterpolator.h"
#include "gamebryo/corelibs/nianimation/niblendtransforminterpolator.h"
#include "gamebryo/corelibs/nianimation/niinterpcontroller.h"
#include "gamebryo/corelibs/nianimation/niinterpolator.h"
#include "gamebryo/corelibs/nianimation/nimultitargettransformcontroller.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

#undef BS_FILE
#define BS_FILE "NiMultiTargetTransformController.cpp"
extern __declspec(thread) MEM_CONTEXT etMemContextS;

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

NiObject *NiMultiTargetTransformController::CreateClone(NiCloningProcess &kCloning) {
    AutoMemContext memContext(MC_GB_ANIMATION, true, __FILE__, __LINE__);
    NiMultiTargetTransformController *pMultiTargetTransformController = new NiMultiTargetTransformController;
    CopyMembers(pMultiTargetTransformController, kCloning);
    return pMultiTargetTransformController;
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

NiObject *NiMultiTargetTransformController::CreateObject() {
    AutoMemContext tempMemContext(MC_GB_ANIMATION, true, BS_FILE, 318);
    return new NiMultiTargetTransformController;
}

void NiMultiTargetTransformController::LinkObject(NiStream &kStream) {
    NiInterpController::LinkObject(kStream);
    for (unsigned short us = 0; us < m_usNumInterps; ++us) {
        NiAVObject *entry = m_ppkTargets[us];
        if (entry)
            entry->SetFlags(entry->QFlags() | 0x80);
    }
}

bool NiMultiTargetTransformController::RegisterStreamables(NiStream &kStream) {
    return NiInterpController::RegisterStreamables(kStream);
}

void NiMultiTargetTransformController::SaveBinary(NiStream &kStream) {
    NiInterpController::SaveBinary(kStream);
    NiStreamSaveBinary(kStream, m_usNumInterps);
    for (unsigned short i = 0; i < m_usNumInterps; ++i)
        kStream.SaveLinkID(m_ppkTargets[i]);
}

bool NiMultiTargetTransformController::IsEqual(NiObject *pkObject) {
    if (!NiInterpController::IsEqual(pkObject))
        return false;
    if (static_cast<NiMultiTargetTransformController *>(pkObject)->m_usNumInterps != m_usNumInterps)
        return false;
    for (unsigned short us = 0; us < m_usNumInterps; ++us) {
        if ((m_ppkTargets[us] && !static_cast<NiMultiTargetTransformController *>(pkObject)->m_ppkTargets[us]) || (!m_ppkTargets[us]
            && static_cast<NiMultiTargetTransformController *>(pkObject)->m_ppkTargets[us]))
            return false;
        if (m_ppkTargets[us] && !static_cast<NiMultiTargetTransformController *>(pkObject)->m_ppkTargets[us]->IsEqual(m_ppkTargets[us]))
            return false;
    }
    return true;
}

void NiMultiTargetTransformController::ClearInterpolators() {
    if (!m_usNumInterps || !m_pkBlendInterps)
        return;
    delete[] m_pkBlendInterps;
    m_pkBlendInterps = new NiBlendTransformInterpolator[m_usNumInterps];
    for (unsigned short us = 0; us < m_usNumInterps; ++us)
        m_pkBlendInterps[us].IncRefCount();
    ourMemset(m_ppkTargets, 0, static_cast<unsigned __int64>(m_usNumInterps) * 8);
}

unsigned short NiMultiTargetTransformController::GetInterpolatorIndexFx(const BSFixedString &arName) const {
    for (unsigned short us = 0; us < m_usNumInterps; ++us) {
        NiAVObject *target = m_ppkTargets[us];
        if (target && operator==(target->GetName(), arName))
            return us;
    }
    return INVALID_INDEX;
}
