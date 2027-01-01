#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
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

void TESDialoguePackageData::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    apLoadGameBuffer->LoadData(reinterpret_cast<int *>(&fFov), 4);
    apLoadGameBuffer->LoadData(&bNOHeadtracking, 1);
    apLoadGameBuffer->LoadData(&bDoNotControlTarget, 1);
    apLoadGameBuffer->LoadData(&bSpeakerMoveTalk, 1);
    apLoadGameBuffer->LoadData(reinterpret_cast<int *>(&fDistanceStartTalking), 4);
    apLoadGameBuffer->LoadData(&bSayTo, 1);
    apLoadGameBuffer->LoadData(reinterpret_cast<int *>(&eTriggerType), 4);
    unsigned int iformID = 0;
    apLoadGameBuffer->LoadFormID(iformID);
    ptopic = dynamic_cast<TESTopic *>(TESForm::GetFormByNumericID(iformID));
    bool bhasLocation = false;
    apLoadGameBuffer->LoadData(&bhasLocation, 1);
    if (bhasLocation) {
        pTargetLocation = new PackageLocation;
        pTargetLocation->LoadGame(apLoadGameBuffer);
    }
}
