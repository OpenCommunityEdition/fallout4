#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "shared/formcomponents/tesmodel.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/gameplay/bgsimpactdata.h"
#include "shared/tesforms/gameplay/bgsimpactdataset.h"
#include "shared/tesforms/gameplay/bgstextureset.h"
#include "shared/tesforms/objects/bgsdebris.h"
#include "shared/tesforms/objects/bgshazard.h"

extern SettingT<GameSettingCollection> fHazardDefaultTargetInterval;

SettingT<GameSettingCollection> fHazardDefaultTargetInterval("fHazardDefaultTargetInterval", 0.25f);
SettingT<GameSettingCollection> fHazardMinimumSpawnInterval("fHazardMinimumSpawnInterval", 0.1f);

void BGSHazardData::Initialize() {
    uiLimit = 0;
    fRadius = 0.0f;
    fLifetime = 0.0f;
    fImageSpaceRadius = 0.0f;
    fTargetInterval = fHazardDefaultTargetInterval.Float();
    fTaperWeight = 0.0f;
    fTaperCurve = 0.0f;
    fFullEffectRadius = 0.0f;
    uiFlags = 0;
    pSpell = nullptr;
    pLight = nullptr;
    pSound = nullptr;
    pImpactDataSet = nullptr;
}

BGSHazard::~BGSHazard() {}

BGSHazardData *BGSHazard::GetData() {
    return &Data;
}

void BGSHazard::InitializeData() {
    Data.uiLimit = 0;
    Data.fRadius = 0.0f;
    Data.fLifetime = 0.0f;
    Data.fImageSpaceRadius = 0.0f;
    float fFloat = fHazardDefaultTargetInterval.Float();
    Data.fTaperWeight = 0.0f;
    Data.fTaperCurve = 0.0f;
    Data.fFullEffectRadius = 0.0f;
    Data.fTargetInterval = fFloat;
    Data.uiFlags = 0;
    Data.pSpell = 0;
    Data.pLight = 0;
    Data.pSound = 0;
    Data.pImpactDataSet = 0;
}

void BGSHazard::TestHavokLayer() {
    if (QModelAsFixedString().QLength() != 0)
        BGSDebris::TestHavokLayer(GetModel());
}

void BGSHazard::SetFlag(BGSHazard::BGSHazardFlags aeFlag, bool abValue) {
    if (abValue)
        Data.uiFlags |= aeFlag;
    else
        Data.uiFlags &= ~aeFlag;
}

BGSTextureSet *BGSHazard::GetDecalTextureSet(unsigned int aehkMatType) {
    if (Data.pImpactDataSet) {
        BGSImpactData *pImpactData = Data.pImpactDataSet->GetImpactData(aehkMatType);
        if (pImpactData)
            return pImpactData->GetDecalTextureSet();
        return 0;
    }
    return 0;
}

BGSImpactData *BGSHazard::GetImpactData(unsigned int aehkMatType) {
    if (Data.pImpactDataSet)
        return Data.pImpactDataSet->GetImpactData(aehkMatType);
    return 0;
}
