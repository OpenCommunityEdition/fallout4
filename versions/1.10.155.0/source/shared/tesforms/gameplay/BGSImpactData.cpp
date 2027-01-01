#include "bsmain/setting.h"
#include "shared/formulas/aiformulas.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/gameplay/bgsimpactdata.h"

extern SettingT<GameSettingCollection> fDefaultFootstepParticleMaxDist;

SettingT<GameSettingCollection> fDefaultFootstepParticleMaxDist("fDefaultFootstepParticleMaxDist", 800.0f);

BGSImpactData::~BGSImpactData() {}

int BGSImpactData::GetSoundLevelValue() const {
    return AiFormulas::GetSoundLevelValue(Data.eSoundLevel, 1.0f);
}

float BGSImpactData::GetMaxFootstepParticleDist() const {
    if (MaxFootstepParticleDist <= 0.0f)
        return fDefaultFootstepParticleMaxDist.Float();
    return MaxFootstepParticleDist;
}
