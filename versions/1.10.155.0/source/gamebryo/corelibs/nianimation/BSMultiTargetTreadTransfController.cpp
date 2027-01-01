#include "gamebryo/corelibs/nianimation/bsblendtreadtransfinterpolator.h"
#include "gamebryo/corelibs/nianimation/bsmultitargettreadtransfcontroller.h"
#include "gamebryo/corelibs/nianimation/niinterpcontroller.h"
#include "gamebryo/corelibs/nianimation/niinterpolator.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"

void _NiFree(void * pvMem);

BSMultiTargetTreadTransfController::BSMultiTargetTreadTransfController() {
    BlendInterpsA = 0;
    usNumInterps = 0;
    pLinksA = 0;
    usNumLinks = 0;
}

BSMultiTargetTreadTransfController::BSMultiTargetTreadTransfController(unsigned short ausCount, unsigned short ausLinkCount) {
    BlendInterpsA = 0;
    usNumInterps = 0;
    pLinksA = 0;
    usNumLinks = 0;
    AllocateStorage(ausCount, ausLinkCount);
}

namespace CreateNS_BSMultiTargetTreadTransfController {

NiObject * Create() {
    return BSMultiTargetTreadTransfController::CreateObject();
}

}  // namespace CreateNS_BSMultiTargetTreadTransfController

void BSMultiTargetTreadTransfController::LoadBinary(NiStream &arStream) {
    NiInterpController::LoadBinary(arStream);
}

void BSMultiTargetTreadTransfController::LinkObject(NiStream &arStream) {
    NiInterpController::LinkObject(arStream);
}

bool BSMultiTargetTreadTransfController::RegisterStreamables(NiStream &arStream) {
    return NiInterpController::RegisterStreamables(arStream);
}

void BSMultiTargetTreadTransfController::SaveBinary(NiStream &arStream) {
    NiInterpController::SaveBinary(arStream);
}

bool BSMultiTargetTreadTransfController::IsEqual(NiObject *apObject) {
    return NiInterpController::IsEqual(apObject);
}

bool BSMultiTargetTreadTransfController::TargetIsRequiredType() const {
    NiObjectNET * child = m_pkTarget;
    if (!child)
        return false;
    NiRTTI * pkTmp = const_cast<NiRTTI *>(child->GetRTTI());
    if (!pkTmp)
        return false;
    do {
        if (pkTmp == &NiAVObject::ms_RTTI)
            return true;
        pkTmp = const_cast<NiRTTI *>(pkTmp->GetBaseRTTI());
    } while (pkTmp);
    return false;
}

unsigned short BSMultiTargetTreadTransfController::GetInterpolatorCount() const {
    return usNumInterps;
}

void BSMultiTargetTreadTransfController::SetInterpolator(NiInterpolator *__formal, unsigned short __formal_) {
}

void BSMultiTargetTreadTransfController::SynchronizePoseInterpolator(NiInterpolator *__formal, unsigned short __formal_) {
}

NiInterpolator * BSMultiTargetTreadTransfController::CreatePoseInterpolator(unsigned short __formal) {
    return 0;
}

void BSMultiTargetTreadTransfController::ReAllocateStorage(unsigned short ausCount, unsigned short ausLinkCount) {
    unsigned short usoldNumInterps = usNumInterps;
    if (usoldNumInterps < ausCount) {
        BSMultiTargetTreadTransfController::LinkAVObj ** poldLinksA = pLinksA;
        delete[] BlendInterpsA;
        BlendInterpsA = 0;
        pLinksA = 0;
        AllocateStorage(ausCount, ausLinkCount);
        for (unsigned short us = 0; us < usoldNumInterps; ++us)
            pLinksA[us] = poldLinksA[us];
        _NiFree(poldLinksA);
    }
}

unsigned short BSMultiTargetTreadTransfController::GetInterpolatorTargetIndex(NiAVObject *apTarget) {
    for (unsigned short us = 0; us < usNumLinks; ++us) {
        BSMultiTargetTreadTransfController::LinkAVObj ** arr = pLinksA;
        BSMultiTargetTreadTransfController::LinkAVObj * e = arr[us];
        if (e->pTarget == apTarget)
            return us;
    }
    return INVALID_INDEX;
}
