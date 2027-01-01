#include <float.h>
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/xinisetting.h"
#include "bspathfinding/bspathinglocation.h"
#include "bspathfinding/bspathingrequest.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/ai/actorstate.h"
#include "game/ai/aiprocess.h"
#include "game/ai/aitimer.h"
#include "game/misc/calendar.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "game/savegame/buffers/bgssaveloadbuffer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/bgsproceduresandbox.h"
#include "shared/ai/bgsproceduresandbox.local.h"
#include "shared/ai/iaiworldlocation.h"
#include "shared/ai/packagetarget.h"
#include "shared/formulas/aiformulas.h"
#include "shared/misc/handlemanager.h"
#include "shared/tesforms/character/tesquest.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#ifdef BETAVERSION
#include "shared/misc/enums.h"

namespace SandboxDebugStrings { extern const char *SitSleepStates[9]; }
#endif

SettingT<INISettingCollection> fStandingEnterOnlyWeightMultiplier("fStandingEnterOnlyWeightMultiplier:AI", 0.5f);
SettingT<INISettingCollection> bSandboxSmoothPathDebug("bSandboxSmoothPathDebug:AI", false);
SettingT<INISettingCollection> bSandboxStandingEnterDebug("bSandboxStandingEnterDebug:AI", false);
SettingT<INISettingCollection> bSandboxPathFailedDebug("bSandboxPathFailedDebug:AI", false);

namespace SandboxDebugStrings {

#ifdef BETAVERSION
const char *GetSitSleepString(SIT_SLEEP_STATE aeSitSleepStateC) {
    return SitSleepStates[aeSitSleepStateC];
}
#endif

}  // namespace SandboxDebugStrings

unsigned int BGSProcedureSandbox::GetNumParamsExpected() const {
    return 16;
}

SandBoxTarget::SandBoxTarget() {
    hTarget = 0;
    iBaseScore = 0;
    iCachedScore = 0;
    eProcedure = BGSSandbox::PROCEDURE_NONE;
    iFurnitureIndex = 0xFFFFFFFF;
}

void SandBoxTarget::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    apLoadGameBuffer->LoadDataEndian(&eProcedure, 4, 4);
    apLoadGameBuffer->LoadDataEndian(&iBaseScore, 4, 4);
    apLoadGameBuffer->LoadDataEndian(&iCachedScore, 4, 4);
    apLoadGameBuffer->LoadDataEndian(&iFurnitureIndex, 4, 4);
    apLoadGameBuffer->LoadFormID(hTarget);
}

SandboxFurnitureInfo::SandboxFurnitureInfo() : uiCurrentPathToEntryIndex(0), uiCurrentPathToMarkerID(0xFFFFFFFF), bHasWalkingEnter(false) {}

void SandboxFurnitureInfo::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    apSaveGameBuffer->SaveData(&uiCurrentPathToEntryIndex, 4, 0);
}

void SandboxFurnitureInfo::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    apLoadGameBuffer->LoadDataEndian(this, 4, 4);
}

void SandboxFurnitureInfo::SetPathRequest(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> &aspNewPathRequest) {
    spPathToRequest = aspNewPathRequest;
}

bool BGSProcedureSandboxExecState::IsActivityFinished(bool *abJustEndedTodayOut) {
    unsigned int iactivityEndDay = Calendar::QInstance().GetMidnightsPassed();
    float fthisHour = Calendar::QInstance().GetHour();
    bool bjustEndedToday = false;
    if (eActivity == BGSSandbox::ACTIVITY_NONE)
        return true;
    unsigned int ithisDay = iActivityStartDay;
    float factivityEndHour = fActivityDuration + fActivityStartHour;
    while (factivityEndHour >= 24.0f) {
        factivityEndHour += -24.0f;
        ++ithisDay;
    }
    if (iactivityEndDay == ithisDay) {
        if (!(fthisHour >= factivityEndHour))
            return false;
        bjustEndedToday = true;
    } else if (iactivityEndDay < ithisDay)
        return false;
    if (abJustEndedTodayOut)
        *abJustEndedTodayOut = bjustEndedToday;
    return true;
}

bool BGSProcedureSandboxExecState::CanPerformActivity() const {
    if (eActivity != BGSSandbox::ACTIVITY_SLEEP) {
        if (static_cast<unsigned int>(eActivity - 1) <= 2)
            return bChair;
        return false;
    }
    return bBed;
}

void BGSProcedureSandboxExecState::SetCannotPerformActivity() {
    if (eActivity != BGSSandbox::ACTIVITY_SLEEP) {
        if (static_cast<unsigned int>(eActivity - 1) <= 2)
            bChair = false;
    } else {
        bBed = false;
    }
}

bool BGSProcedureSandboxExecState::IsValidProcedure(BGSSandbox::PROCEDURE aeIdeal) const {
    return eProcedure == aeIdeal || (eProcedure == BGSSandbox::PROCEDURE_EAT && aeIdeal == BGSSandbox::PROCEDURE_EAT_SITTING);
}

void BGSProcedureSandboxExecState::SetUpNextActivity() {
    bool bjustEndedToday = false;
    if (!IsActivityFinished(&bjustEndedToday))
        return;
    unsigned int ibestDay = Calendar::QInstance().GetMidnightsPassed();
    float fbestDuration = Calendar::QInstance().GetHour();
    bool bresultFound = bjustEndedToday;
    float fbestStart = FLT_MAX;
    float fbestHoursFromNow = FLT_MAX;
    float fthisHour = FLT_MAX;
    float fduration = FLT_MAX;
    float fstart = FLT_MAX;
    unsigned int ithisDay = 0;
    BGSSandbox::ACTIVITY bestActivity = static_cast<BGSSandbox::ACTIVITY>(-2);
    bool bwouldStartTomorrow = false;
    for (int ibestActivity = 0; ibestActivity < 4; ++ibestActivity) {
        AiFormulas::ComputeRandomSandboxActivityStartAndDuration(ibestActivity, fbestStart, fbestHoursFromNow);
        bool bshouldOccurNow = fbestDuration >= fbestStart + fbestHoursFromNow;
        if (bresultFound && !bshouldOccurNow && ibestActivity == eActivity)
            continue;
        float fadjustedStart = (bshouldOccurNow ? fbestStart + 24.0f : fbestStart) - fbestDuration;
        bool startsNow = fadjustedStart <= 0.0f;
        if (startsNow || fadjustedStart < fthisHour) {
            fthisHour = fadjustedStart;
            bestActivity = static_cast<BGSSandbox::ACTIVITY>(ibestActivity);
            fduration = fbestStart;
            if (bshouldOccurNow)
                ithisDay = ibestDay + 1;
            else
                ithisDay = ibestDay;
            fstart = fbestHoursFromNow;
            bwouldStartTomorrow = true;
            if (startsNow)
                break;
        }
    }
    if (bwouldStartTomorrow) {
        fActivityStartHour = fduration;
        fActivityDuration = fstart;
        eActivity = bestActivity;
        iActivityStartDay = ithisDay;
    }
}

BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > BGSProcedureSandboxExecState::GetCurrentTargetObject() {
    return BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >(hCurrentTargetObject);
}

SandBoxRefEvalFilter::SandBoxRefEvalFilter(Actor &arActor, TESQuest *apQuest, BGSProcedureSandboxExecState *apPackData,
                                           const PackageTarget *apAllowedTargets, float afRadius, BSPathingLocation *apCenter,
                                           const IAIWorldLocation *apLoc) : rActor(arActor), pQuest(apQuest), pPackData(apPackData),
                                           pAllowedTargets(apAllowedTargets), fRadius(afRadius), pCenter(apCenter), pLoc(apLoc) {}

Actor &SandBoxRefEvalFilter::GetActor() {
    return rActor;
}

TESQuest *SandBoxRefEvalFilter::GetQuest() {
    return pQuest;
}

BGSProcedureSandboxExecState *SandBoxRefEvalFilter::GetSandBoxActorPackageData() {
    return pPackData;
}

float SandBoxRefEvalFilter::GetRadius() {
    return fRadius;
}

const IAIWorldLocation *SandBoxRefEvalFilter::GetLocation() const {
    return pLoc;
}

const PackageTarget *SandBoxRefEvalFilter::GetAllowedTargets() const {
    return pAllowedTargets;
}

bool BGSProcedureSandboxExecState::UpdateIsActorAtLocation(Actor &arActor) {
    AIProcess *pproc = arActor.GetCurrentAIProcess();
    NiPointer<TESObjectREFR> spfurn;
    if ((arActor.IsTryingToEnterFurniture() || arActor.IsInSittingSleepingState(false)) && pproc)
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(pproc->GetCurrentFurniture(), spfurn);
    bool bresult = const_cast<IAIWorldLocation *>(pLocation)->IsRefAt(&arActor);
    bool bfurnitureWithinSandbox = spfurn && const_cast<IAIWorldLocation *>(pLocation)->IsRefAt(spfurn);
    bool bAtLocation = bresult || bfurnitureWithinSandbox;
    if (bAtLocation && const_cast<IAIWorldLocation *>(pLocation)->IsSpherical() && !arActor.GetFlying() && !arActor.IsFloating()) {
        const NiPoint3 &rLocation = const_cast<IAIWorldLocation *>(pLocation)->GetLocationCoord();
        float frefHeight = arActor.GetLocationOnReference().z - rLocation.z;
        if (frefHeight > HeightUp || !(frefHeight >= HeightDown)) {
            bAtLocation = false;
            if (spfurn && bfurnitureWithinSandbox) {
                frefHeight = spfurn->GetLocationOnReference().z - rLocation.z;
                if (!(frefHeight > HeightUp) && frefHeight >= HeightDown)
                    bAtLocation = true;
            }
        }
    }
    if (!bAtLocation)
        AtLocationLongEnough.SetRemainingTime(1.0f);
    return bAtLocation;
}
