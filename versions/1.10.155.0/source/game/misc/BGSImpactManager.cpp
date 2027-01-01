#include "bsaudio/bsaudiomanager.h"
#include "bsaudio/bssoundhandle.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bsmain/xinisetting.h"
#include "bspathfinding/imovementstate.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/actor.h"
#include "game/ai/actorstate.h"
#include "game/misc/bgsimpactmanager.h"
#include "game/misc/bgsimpactmanager.local.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/gameplay/bgsimpactdata.h"
#include "shared/tesforms/gameplay/bgsimpactdataset.h"
#include "shared/tesforms/gameplay/bgsmaterialtype.h"
#include "shared/tesforms/gameplay/bgssounddescriptorform.h"

namespace { extern const char *pNotSetStringC; }
#undef BS_FILE
#define BS_FILE "Misc\\BGSImpactManager.cpp"
namespace { bool ImpactSoundDistanceTest(const BGSSoundDescriptorForm &arSound, const NiPoint3 &arLoc); }
extern __declspec(thread) MEM_CONTEXT etMemContextS;

SettingT<INISettingCollection> iCollisionSoundTimeDelta("iCollisionSoundTimeDelta:Audio", 100);
SettingT<INISettingCollection> fCollisionSoundHeavyThreshold("fCollisionSoundHeavyThreshold:Audio", 200.0f);

namespace {

SettingT<INISettingCollection> bFootstepSoundsEnabled("bFootstepSoundsEnabled:Audio", true);
BGSImpactManager::SoundHandlePool NPCFootPool(8);
BGSImpactManager::SoundHandlePool CollisionPool(6);
BSFixedString DefaultWaterName("Water");

unsigned int DetermineMovementMode(const Actor &arActor) {
    unsigned int uireturnValue = 0;
    if (arActor.GetSwimming())
        return uireturnValue + 4;
    if (arActor.GetSneaking())
        return 3;
    if (arActor.GetSprinting())
        return 2;
    float frunPercent;
    float fwalkPercent;
    if (arActor.GetCurrentWalkRunPercent(fwalkPercent, frunPercent))
        uireturnValue = frunPercent >= 0.5f;
    return uireturnValue;
}

bool PlayOneShot(BSSoundHandle &arSoundHandle, BGSSoundDescriptorForm *apSoundForm, const NiPoint3 &arLocation,
    NiAVObject *apObjectToFollow, bool abLowPriorty) {
    if (apSoundForm && ImpactSoundDistanceTest(*apSoundForm, arLocation)) {
        BSAudioManager::QInstance().GetSoundHandle(arSoundHandle, *apSoundForm,
            BSAudioManager::QInstance().GetListenerDistance(arLocation), 16, 0);
        if (apObjectToFollow)
            arSoundHandle.SetObjectToFollow(apObjectToFollow);
        else
            arSoundHandle.SetPosition(arLocation);
        if (abLowPriorty)
            arSoundHandle.SetPriority(255);
        return arSoundHandle.Play();
    }
    return false;
}

FindImpactEffectFunctor::FindImpactEffectFunctor(const char *apEffectName) : EffectName(apEffectName), pFoundImpact(0) {}

}  // namespace

void BGSImpactManager::ImpactDebugDataManager::TrackImpact(const TESForm *apInitiatingForm, const BGSMaterialType *apImpactedMat,
    const BGSImpactDataSet *apImpactDataSet, const BGSImpactData *apImpactData, BGSImpactManager::ISDD_LOG_LEVEL aeItemLogLevel) {
    DebugDataLock.Lock();
    if (bDebugEnabled && eCurrentLogLevel >= aeItemLogLevel) {
        const char *pImpactDataName = apInitiatingForm ? const_cast<TESForm *>(apInitiatingForm)->GetFormEditorID() : pNotSetStringC;
        const char *pmaterial1Name = apImpactedMat ? apImpactedMat->QMaterialName().QString() : pNotSetStringC;
        const char *pImpactDataSetName = apImpactDataSet ? const_cast<BGSImpactDataSet *>(apImpactDataSet)->GetFormEditorID() : pNotSetStringC;
        const char *pmaterial2Name = apImpactData ? const_cast<BGSImpactData *>(apImpactData)->GetFormEditorID() : pNotSetStringC;
        const char *def = pNotSetStringC;
        if (!pImpactDataName)
            pImpactDataName = def;
        if (!pmaterial1Name)
            pmaterial1Name = def;
        if (!pImpactDataSetName)
            pImpactDataSetName = def;
        if (!pmaterial2Name)
            pmaterial2Name = def;
        (&DebugData.GetFirst())[uiTrackerIndex].pMaterial1 = pImpactDataName;
        (&DebugData.GetFirst())[uiTrackerIndex].pMaterial2 = pmaterial1Name;
        (&DebugData.GetFirst())[uiTrackerIndex].pImpactDataSet = pImpactDataSetName;
        (&DebugData.GetFirst())[uiTrackerIndex].pImpactData = pmaterial2Name;
        ++uiTrackerIndex;
        if (uiTrackerIndex >= DebugData.QSize())
            uiTrackerIndex = 0;
        bDataChanged = true;
    }
    DebugDataLock.Unlock();
}

void BGSImpactManager::ImpactDebugDataManager::Enable(unsigned int auiLogSize) {
    DebugDataLock.Lock();
    if (!bDebugEnabled) {
        AutoMemContext memContext(MC_DEBUG_DATA, true, BS_FILE, 1039);
        DebugData.SetSize(auiLogSize);
        bDebugEnabled = true;
    }
    DebugDataLock.Unlock();
}

void BGSImpactManager::ImpactDebugDataManager::Disable() {
    DebugDataLock.Lock();
    if (bDebugEnabled) {
        AutoMemContext tempMemContext(MC_DEBUG_DATA, true, BS_FILE, 1052);
        bDebugEnabled = false;
        DebugData.Clear(true);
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
