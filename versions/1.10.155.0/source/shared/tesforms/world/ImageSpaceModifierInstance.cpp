#include "bscore/bsassert.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsspinlock.h"
#include "bscore/win32/bsstring_win32.h"
#include "bsshader/imagespacedata.h"
#include "bsshader/imagespacemanager.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/world/imagespacemodifierinstance.h"
#include "shared/tesforms/world/imagespacemodifierinstance.local.h"
#include "shared/tesforms/world/tesimagespacemodifier.h"

bool operator==(const BSFixedString &, const char *);
#undef BS_FILE
#define BS_FILE "..\\Shared\\TESForms\\World\\ImageSpaceModifierInstance.cpp"
int BSsprintf(char *, unsigned __int64, const char *, ...);

namespace {

BSSpinLock CrossFadeLock;

}  // namespace

bool ImageSpaceModifierInstanceForm::IsExpired() {
    if (pImageSpaceMod)
        return pImageSpaceMod->IsExpired(fAge);
    return false;
}

void ImageSpaceModifierInstanceForm::Apply() {
    BSASSERT(118, pImageSpaceMod != 0, "Image Space Modifier Instance has no modifier to apply");
    if (fStrength <= 0.0f) {
        if (0.0f < fLastStrength && pImageSpaceMod)
            pImageSpaceMod->Apply(fAge, fStrength, spTarget);
    } else if (pImageSpaceMod)
        pImageSpaceMod->Apply(fAge, fStrength, spTarget);
}

namespace {

ImageSpaceModifierFinder::ImageSpaceModifierFinder(const BSFixedString &arIModName) : pReturnModifier(0), rISModifierToFind(arIModName) {}

BSContainer::ForEachResult ImageSpaceModifierFinder::operator()(TESForm *apModifierToCompare) {
    if (apModifierToCompare && rISModifierToFind == apModifierToCompare->GetFormEditorID()) {
        pReturnModifier = static_cast<TESImageSpaceModifier *>(apModifierToCompare);
        return BSContainer::Stop;
    }
    return BSContainer::Continue;
}

}  // namespace

void ImageSpaceModifierInstanceForm::PrintInfo(char *apBuffer) {
    const char *rdi;
    if (pLastImageSpaceMod) {
        if (pImageSpaceMod)
            rdi = pImageSpaceMod->GetFormEditorID();
        else
            rdi = "(nullptr)";
        TESImageSpaceModifier *pImageSpaceModifier = pLastImageSpaceMod;
        BSsprintf(apBuffer, 2048, "B %s %s", rdi, pImageSpaceModifier->GetFormEditorID());
        return;
    }
    if (pImageSpaceMod)
        rdi = pImageSpaceMod->GetFormEditorID();
    else
        rdi = "(nullptr)";
    double d = fStrength;
    BSsprintf(apBuffer, 2048, "%s Str: %1.3f ", rdi, d);
}

void ImageSpaceModifierInstanceDOF::Apply() {
    if (0.0f < fStrength) {
        if (spTarget) {
            NiPoint2 kPoint2;
            ImageSpaceManager::GetDepthOfFieldParamsFromWorldBound(spTarget->GetWorldBound(), kPoint2);
            kData.fDataA[14] = kPoint2.x;
            kData.fDataA[15] = kPoint2.y;
        }
        kData.fDataA[13] = fStrength;
        ImageSpaceManager::pInstance->ApplyModData(kData);
    } else {
        ImageSpaceManager::pInstance->ApplyModDataLimited(kData);
    }
}

void ImageSpaceModifierInstanceDOF::PrintInfo(char *apBuffer) {
    BSsprintf(apBuffer, 2048, "  DOF  Distance: %f  Range: %f  Str: %f  Vignette Radius: %f  Vignette Strength %f, ", kData.fDataA[14],
        kData.fDataA[15], fStrength, kData.fDataA[16], kData.fDataA[17]);
}

void ImageSpaceModifierInstanceRB::Apply() {
    if (0.0f < fStrength) {
        if (spTarget) {
            NiPoint2 kPoint2;
            ImageSpaceManager::GetRadialBlurCenterFromWorldBound(spTarget->GetWorldBound(), kPoint2);
            kData.fDataA[11] = kPoint2.x;
            kData.fDataA[12] = kPoint2.y;
        }
        ImageSpaceManager::pInstance->ApplyModData(kData);
    }
}

void ImageSpaceModifierInstanceRB::PrintInfo(char *apBuffer) {
    BSsprintf(apBuffer, 2048, "  RB  Rampup: %f  Start: %f  Rampdown: %f  DownStart: %f  Str: %f", kData.fDataA[7], kData.fDataA[8],
        kData.fDataA[9], kData.fDataA[10], fStrength);
}

void ImageSpaceModifierInstanceTemp::PrintInfo(char *apBuffer) {
    BSsprintf(apBuffer, 2048, "  Temp");
}
