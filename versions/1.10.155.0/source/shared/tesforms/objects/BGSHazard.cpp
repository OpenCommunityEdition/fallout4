#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/gameplay/bgsimpactdata.h"
#include "shared/tesforms/gameplay/bgsimpactdataset.h"
#include "shared/tesforms/objects/bgshazard.h"

SettingT<GameSettingCollection> fHazardDefaultTargetInterval("fHazardDefaultTargetInterval", 0.25f);
SettingT<GameSettingCollection> fHazardMinimumSpawnInterval("fHazardMinimumSpawnInterval", 0.1f);

void BGSHazard::SetFlag(BGSHazard::BGSHazardFlags aeFlag, bool abValue) {
    if (abValue)
        Data.uiFlags |= aeFlag;
    else
        Data.uiFlags &= ~aeFlag;
}

BGSImpactData *BGSHazard::GetImpactData(unsigned int aehkMatType) {
    if (Data.pImpactDataSet)
        return Data.pImpactDataSet->GetImpactData(aehkMatType);
    return 0;
}
