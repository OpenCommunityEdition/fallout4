#include "bscore/bsassert.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nianimation/bsblendtreadtransfinterpolator.h"
#include "gamebryo/corelibs/nianimation/bsmultitargettreadtransfcontroller.h"
#include "gamebryo/corelibs/nianimation/bstreadtransfinterpolator.h"
#include "gamebryo/corelibs/nianimation/niblendinterpolator.h"
#include "gamebryo/corelibs/nianimation/niinterpcontroller.h"
#include "gamebryo/corelibs/nianimation/niinterpolator.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"
#include "gamebryo/corelibs/nisystem/nimemorydefines.h"

#undef BS_FILE
#define BS_FILE "BSMultiTargetTreadTransfController.cpp"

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

NiObject *BSMultiTargetTreadTransfController::CreateObject() {
    AutoMemContext tempMemContext(MC_GB_ANIMATION, true, BS_FILE, 66);
    return new BSMultiTargetTreadTransfController;
}

namespace CreateNS_BSMultiTargetTreadTransfController {

NiObject *Create() {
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

NiObject *BSMultiTargetTreadTransfController::CreateClone(NiCloningProcess &kCloning) {
    AutoMemContext tempMemContext(MC_GB_ANIMATION, true, BS_FILE, 124);
    BSMultiTargetTreadTransfController *pkObject = new BSMultiTargetTreadTransfController;
    CopyMembers(pkObject, kCloning);
    return pkObject;
}

void BSMultiTargetTreadTransfController::CopyMembers(BSMultiTargetTreadTransfController *pkDest, NiCloningProcess &kCloning) {
    NiInterpController::CopyMembers(pkDest, kCloning);
}

bool BSMultiTargetTreadTransfController::TargetIsRequiredType() const {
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

unsigned short BSMultiTargetTreadTransfController::GetInterpolatorCount() const {
    return usNumInterps;
}

const char *BSMultiTargetTreadTransfController::GetInterpolatorID(unsigned short ausIndex) {
    BSASSERT(239, ausIndex < usNumLinks, "Index is out of bounds");
    return pLinksA[ausIndex]->pTarget->GetName().QString();
}

unsigned short BSMultiTargetTreadTransfController::GetInterpolatorIndexFx(const BSFixedString &arName) const {
    for (unsigned short us = 0; us < usNumInterps; ++us) {
        NiAVObject *t = pLinksA[us]->pTarget;
        if (t && operator==(t->GetName(), arName))
            return us;
    }
    return INVALID_INDEX;
}

NiInterpolator *BSMultiTargetTreadTransfController::GetInterpolator(unsigned short ausIndex) const {
    return &BlendInterpsA[ausIndex];
}

void BSMultiTargetTreadTransfController::SetInterpolator(NiInterpolator *, unsigned short) {
}

bool BSMultiTargetTreadTransfController::InterpolatorIsCorrectType(NiInterpolator *apInterpolator, unsigned short ausValue) const {
    return apInterpolator->IsTransformValueSupported();
}

NiBlendInterpolator *BSMultiTargetTreadTransfController::CreateBlendInterpolator(unsigned short ausValue, bool abValue, bool abValue2,
                                                                                 float afValue, unsigned char aucValue) const {
    return &BlendInterpsA[ausValue];
}

void BSMultiTargetTreadTransfController::SynchronizePoseInterpolator(NiInterpolator *, unsigned short) {
}

NiInterpolator *BSMultiTargetTreadTransfController::CreatePoseInterpolator(unsigned short) {
    return 0;
}

void BSMultiTargetTreadTransfController::ReAllocateStorage(unsigned short ausCount, unsigned short ausLinkCount) {
    unsigned short usoldNumInterps = usNumInterps;
    if (usoldNumInterps < ausCount) {
        BSMultiTargetTreadTransfController::LinkAVObj **poldLinksA = pLinksA;
        delete[] BlendInterpsA;
        BlendInterpsA = 0;
        pLinksA = 0;
        AllocateStorage(ausCount, ausLinkCount);
        for (unsigned short us = 0; us < usoldNumInterps; ++us)
            pLinksA[us] = poldLinksA[us];
        _NiFree(poldLinksA);
    }
}

BSBlendTreadTransfInterpolator *BSMultiTargetTreadTransfController::GetBlendInterpolator(unsigned short ausIndex) {
    BSASSERT(404, ausIndex < usNumInterps, "Index out of bounds.");
    return &BlendInterpsA[ausIndex];
}

NiAVObject *BSMultiTargetTreadTransfController::GetInterpolatorTarget(unsigned short ausIndex) {
    BSASSERT(415, ausIndex < usNumLinks, "Index out of bounds");
    return pLinksA[ausIndex]->pTarget;
}

void BSMultiTargetTreadTransfController::SetInterpolatorTarget(unsigned short ausIndex, NiAVObject *apTarget,
    unsigned short ausBlendIdx, BSTreadTransfInterpolator::LinkInfo *apLink) {
    pLinksA[ausIndex]->pTarget = apTarget;
    pLinksA[ausIndex]->pLink = apLink;
    pLinksA[ausIndex]->usBlendIdx = ausBlendIdx;
    if (apTarget)
        apTarget->SetFlags(apTarget->QFlags() | 0x80);
}

void BSMultiTargetTreadTransfController::SetInterpolatorTarget(unsigned short ausIndex, NiAVObject *apTarget) {
    pLinksA[ausIndex]->pTarget = apTarget;
    if (!apTarget)
        return;
    apTarget->SetFlags(apTarget->QFlags() | 0x80);
}

unsigned short BSMultiTargetTreadTransfController::GetInterpolatorTargetIndex(NiAVObject *apTarget) {
    for (unsigned short us = 0; us < usNumLinks; ++us) {
        BSMultiTargetTreadTransfController::LinkAVObj **arr = pLinksA;
        BSMultiTargetTreadTransfController::LinkAVObj *e = arr[us];
        if (e->pTarget == apTarget)
            return us;
    }
    return INVALID_INDEX;
}

unsigned short BSMultiTargetTreadTransfController::AddInterpolatorTarget(NiAVObject *apTarget, unsigned short ausBlendIdx,
    BSTreadTransfInterpolator::LinkInfo *apLink) {
    for (unsigned short usIndex = 0; usIndex < usNumLinks; ++usIndex) {
        if (!pLinksA[usIndex]->pTarget) {
            pLinksA[usIndex]->pLink = apLink;
            pLinksA[usIndex]->usBlendIdx = ausBlendIdx;
            pLinksA[usIndex]->pTarget = apTarget;
            apTarget->SetFlags(apTarget->QFlags() | 0x80);
            return usIndex;
        }
    }
    return INVALID_INDEX;
}
