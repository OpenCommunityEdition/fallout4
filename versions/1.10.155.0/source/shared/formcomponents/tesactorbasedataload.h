#pragma once
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/tesactorbasedata.h"
#include "shared/tesforms/character/tesfaction.h"

struct ACTOR_BASE_DATA;

namespace {

struct OLD_ACTOR_BASE_DATA {
    void Copy(ACTOR_BASE_DATA &) const;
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
