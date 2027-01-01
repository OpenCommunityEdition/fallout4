#include "bscore/bsspinlock.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bsmain/xinisetting.h"
#include "game/misc/bgsimpactmanager.h"
#include "game/misc/bgsimpactmanager.local.h"

extern __declspec(thread) MEM_CONTEXT etMemContextS;

SettingT<INISettingCollection> iCollisionSoundTimeDelta("iCollisionSoundTimeDelta:Audio", 100);
SettingT<INISettingCollection> fCollisionSoundHeavyThreshold("fCollisionSoundHeavyThreshold:Audio", 200.0f);

namespace {

SettingT<INISettingCollection> bFootstepSoundsEnabled("bFootstepSoundsEnabled:Audio", true);

FindImpactEffectFunctor::FindImpactEffectFunctor(const char *apEffectName) : EffectName(apEffectName), pFoundImpact(0) {}

}  // namespace

void BGSImpactManager::ImpactDebugDataManager::Enable(unsigned int auiLogSize) {
    DebugDataLock.Lock();
    if (!bDebugEnabled) {
        AutoMemContext memContext(MC_DEBUG_DATA, true, __FILE__, __LINE__);
        DebugData.SetSize(auiLogSize);
        bDebugEnabled = true;
    }
    DebugDataLock.Unlock();
}

void BGSImpactManager::ImpactDebugDataManager::ChangeDebugLogLevel(bool abIncrease) {
    DebugDataLock.Lock();
    if (abIncrease) {
        if (eCurrentLogLevel < BGSImpactManager::ISDD_LOG_VERBOSE)
            eCurrentLogLevel = static_cast<BGSImpactManager::ISDD_LOG_LEVEL>(eCurrentLogLevel + 1);
    } else if (eCurrentLogLevel > BGSImpactManager::ISDD_LOG_QUIET)
        eCurrentLogLevel = static_cast<BGSImpactManager::ISDD_LOG_LEVEL>(eCurrentLogLevel - 1);
    DebugDataLock.Unlock();
}

BGSImpactManager::ISDD_LOG_LEVEL BGSImpactManager::ImpactDebugDataManager::GetDebugLogLevel() {
    DebugDataLock.Lock();
    BGSImpactManager::ISDD_LOG_LEVEL eCurrentLogLevel2 = eCurrentLogLevel;
    DebugDataLock.Unlock();
    return eCurrentLogLevel2;
}
