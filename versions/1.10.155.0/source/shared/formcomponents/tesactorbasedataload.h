#pragma once
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/tesactorbasedata.h"
#include "shared/tesforms/character/tesfaction.h"

struct ACTOR_BASE_DATA;
struct FACTION_RANK;
class TESFile;

namespace {

void LoadFactionRank(TESFile *apFile, FACTION_RANK &arRank) { apFile->GetChunkDataStructStream(arRank); }

struct OLD_ACTOR_BASE_DATA {
    void Copy(ACTOR_BASE_DATA &arData) const {
        arData.iActorBaseFlags = iActorBaseFlags;
        arData.sBleedoutOverride = sBleedoutOverride;
        arData.sLevel = sLevel;
        arData.sTemplateUseFlags = sTemplateUseFlags;
        arData.sXPValueOffset = sXPValueOffset;
        arData.usBaseDisposition = usBaseDisposition;
        arData.usCalcLevelMax = usCalcLevelMax;
        arData.usCalcLevelMin = usCalcLevelMin;
    }
    int iActorBaseFlags;
    short sActionPointsOffset;
    short sXPValueOffset;
    unsigned short sLevel;
    unsigned short usCalcLevelMin;
    unsigned short usCalcLevelMax;
    unsigned short usSpeedMult;
    unsigned short usBaseDisposition;
    unsigned short sTemplateUseFlags;
    short sHealthOffset;
    short sBleedoutOverride;
};

}
