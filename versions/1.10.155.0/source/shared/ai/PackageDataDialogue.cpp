#include "bscore/memorymanager.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "shared/ai/packagedata.h"
#include "shared/ai/packagedatadialogue.h"
#include "shared/ai/packagelocation.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/character/testopic.h"

TESDialoguePackageData::TESDialoguePackageData() : fFov(100.0f), ptopic(0), pTargetLocation(0), bNOHeadtracking(false),
    bDoNotControlTarget(false), bSayTo(false), eTriggerType(PDTT_NONE) {
    fDistanceStartTalking = 0.0f;
}

TESDialoguePackageData::~TESDialoguePackageData() {
    PackageLocation *pPackageLocation = pTargetLocation;
    if (pPackageLocation)
        delete pPackageLocation;
}

void TESDialoguePackageData::Copy(TESPackageData *apPackageData, TESForm *apForm) {
    TESDialoguePackageData *pDialoguePackageData = dynamic_cast<TESDialoguePackageData *>(apPackageData);
    if (pDialoguePackageData) {
        fFov = pDialoguePackageData->fFov;
        fDistanceStartTalking = pDialoguePackageData->fDistanceStartTalking;
        bNOHeadtracking = pDialoguePackageData->bNOHeadtracking;
        if (pTargetLocation) {
            delete pTargetLocation;
            pTargetLocation = 0;
        }
        if (pDialoguePackageData->pTargetLocation) {
            PackageLocation *pPackageLocation = new PackageLocation;
            pTargetLocation = pPackageLocation;
            pPackageLocation->Copy(pDialoguePackageData->pTargetLocation, false);
        }
        ptopic = pDialoguePackageData->ptopic;
        bDoNotControlTarget = pDialoguePackageData->bDoNotControlTarget;
        bSayTo = pDialoguePackageData->bSayTo;
        eTriggerType = pDialoguePackageData->eTriggerType;
    }
}

void TESDialoguePackageData::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    apLoadGameBuffer->LoadDataEndian(&fFov, 4, 4);
    apLoadGameBuffer->LoadDataEndian(&bNOHeadtracking, 1, 1);
    apLoadGameBuffer->LoadDataEndian(&bDoNotControlTarget, 1, 1);
    apLoadGameBuffer->LoadDataEndian(&bSpeakerMoveTalk, 1, 1);
    apLoadGameBuffer->LoadDataEndian(&fDistanceStartTalking, 4, 4);
    apLoadGameBuffer->LoadDataEndian(&bSayTo, 1, 1);
    apLoadGameBuffer->LoadDataEndian(&eTriggerType, 4, 4);
    unsigned int uiValue = 0;
    apLoadGameBuffer->LoadFormID(uiValue);
    ptopic = dynamic_cast<TESTopic *>(TESForm::GetFormByNumericID(uiValue));
    bool bResult = false;
    apLoadGameBuffer->LoadDataEndian(&bResult, 1, 1);
    if (bResult) {
        PackageLocation *pPackageLocation = new PackageLocation;
        pTargetLocation = pPackageLocation;
        pPackageLocation->LoadGame(apLoadGameBuffer);
    }
}
