#include "bssystem/bsbasicstreamer.h"
#include "shared/tesforms/gameplay/bgssoundcategory.h"
#include "shared/tesforms/gameplay/bgssoundcategorysnapshot.h"

BGSSoundCategorySnapshot::~BGSSoundCategorySnapshot() {}

BGSSoundCategorySnapshot::CategoryMapTESFileHelper::CategoryMapTESFileHelper(BGSSoundCategory *apCategory, float afMultiplier) :
    uiCategoryFormID(apCategory ? apCategory->GetFormID() : 0), fMultiplier(afMultiplier) {}
