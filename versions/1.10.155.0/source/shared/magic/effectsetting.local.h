#pragma once
#include "bscore/bscoretypes.h"
#include "shared/magic/magicsystemdefs.h"

class CopySoundFormFunctor;
class EffectSetting;

class CopySoundFormFunctor {
public:
    CopySoundFormFunctor(EffectSetting &, EffectSetting &);
    BSContainer::ForEachResult operator()(MagicSystem::SoundID) const;
private:
    CopySoundFormFunctor & operator=(CopySoundFormFunctor &);
    EffectSetting & rTargetSetting;  // 0x0
    EffectSetting & rSourceSetting;  // 0x8
};
