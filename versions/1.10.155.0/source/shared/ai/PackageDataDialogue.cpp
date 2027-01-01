#include "shared/ai/packagedatadialogue.h"
#include "shared/ai/packagelocation.h"

TESDialoguePackageData::TESDialoguePackageData() : fFov(100.0f), ptopic(0), pTargetLocation(0), bNOHeadtracking(false),
    bDoNotControlTarget(false), bSayTo(false), eTriggerType(PDTT_NONE) {
    fDistanceStartTalking = 0.0f;
}

TESDialoguePackageData::~TESDialoguePackageData() {
    PackageLocation *pPackageLocation = pTargetLocation;
    if (pPackageLocation)
        delete pPackageLocation;
}
