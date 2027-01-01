#include <float.h>
#include "bscore/bsautolock.h"
#include "bscore/bscoremath.inl"
#include "bscore/bsreadwritelock.h"
#include "bscore/bstarray.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstset.h"
#include "bsmain/bshandlerefobject.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/setting.h"
#include "game/ai/actor.h"
#include "game/ai/aitimer.h"
#include "game/ai/combat/combatblackboard.h"
#include "game/ai/combat/combatdefs.h"
#include "game/ai/combat/combatgroup.h"
#include "game/ai/combat/combatgroup.local.h"
#include "game/ai/combat/combatobject.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/misc/enums.h"
#include "shared/misc/handlemanager.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/world/bgsworldlocation.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#ifdef BETAVERSION
#include "bsmain/xinisetting.h"
#endif

namespace { extern SettingT<GameSettingCollection> *pCombatSearchLocationScoreArray[4]; }
extern SettingT<GameSettingCollection> fCombatSearchLocationScoreMaxRadius;
extern SettingT<GameSettingCollection> fCombatSearchLocationScoreRadius;
extern SettingT<GameSettingCollection> fCombatGroupUpdateTime;
extern SettingT<GameSettingCollection> fCombatMusicGroupThreatRatioMax;
extern SettingT<GameSettingCollection> fCombatMusicGroupThreatRatioMin;
extern SettingT<GameSettingCollection> fCombatMusicGroupThreatRatioTimer;

#ifdef BETAVERSION
SettingT<INISettingCollection> bDebugCombatGroups("bDebugCombatGroups:Combat", false);

SettingT<INISettingCollection> bDebugCombatGroups2("bDebugCombatGroups2:Combat", false);

SettingT<INISettingCollection> bDebugCombatSearch("bDebugCombatSearch:Combat", false);

SettingT<INISettingCollection> bDebugCombatDetection("bDebugCombatDetection:Combat", false);
#endif

CombatBlackboardKey<BSTSet<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTScatterTableDefaultHashPolicy> > CombatGroupMemberKilledSetKey("CombatGroupMemberKilledSet");

namespace {

const unsigned short usCombatClusterShapeIDConst = static_cast<unsigned short>(CombatObjectBase::GenerateClassType("Combat Cluster Shape"));
AutoRegisterCombatObject<CombatCluster> registerCombatCluster;

}  // namespace

void CombatGroupDetectionListener::ClearCombatGroup() {
    pCombatGroup = 0;
}

void CombatActor::MergeData(const CombatActor &arCombatActor) {
    fWeightedDPS = BSMAX(fWeightedDPS, arCombatActor.fWeightedDPS);
    fCombatStrength = BSMAX(fCombatStrength, arCombatActor.fCombatStrength);
}

void CombatActor::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer, CombatGroup *) {
    apLoadGameBuffer->LoadFormID(hActor);
    apLoadGameBuffer->LoadData(&fWeightedDPS, 4);
    apLoadGameBuffer->LoadData(&fCombatStrength, 4);
    if (apLoadGameBuffer->GetVersion() >= 18)
        Flags.LoadGame(apLoadGameBuffer);
}

void CombatTarget::SetLost(bool abValue) {
    if ((Flags.QFlags() & 0x20000 ? true : false) != abValue) {
        SetFlag(0x20000, abValue);
        fLostTimeStamp = AITimeStamp(abValue ? AITimer::QTimer() : -FLT_MAX);
        SetFlag(0x10000, abValue ? false : Flags.QFlags() & 0x10000 ? true : false);
    }
}

void CombatMember::SaveGame(BGSSaveGameBuffer *apSaveGameBuffer, const CombatGroup *apGroup) const {
    const_cast<CombatMember *>(this)->CombatActor::SaveGame(apSaveGameBuffer, apGroup);
    CombatCluster *pCombatCluster = spCluster;
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer, pCombatCluster);
}

float CombatSearchLocation::GetBaseScore() const {
    CombatSearchLocation::TYPE idx = eType;
    SettingT<GameSettingCollection> *ptr = pCombatSearchLocationScoreArray[idx];
    SettingT<GameSettingCollection> *target = ptr;
    return target->uValue.f;
}

float CombatSearchLocation::GetScore() const {
    float fValue = fTimeStamp;
    if (fTimeStamp.IsSet()) {
        if (fValue < FLT_MAX)
            return pCombatSearchLocationScoreArray[eType]->uValue.f - fTimeStamp.ElapsedTime();
        return -1.0f;
    }
    return -1.0f;
}

float CombatSearchLocation::GetModifiedScore(const BGSWorldLocation &arMemberWorldLoc) const {
    float fscore = fTimeStamp;
    float fsquaredLength;
    if (fTimeStamp.IsSet() && fscore < FLT_MAX)
        fsquaredLength = pCombatSearchLocationScoreArray[eType]->uValue.f - fTimeStamp.ElapsedTime();
    else
        fsquaredLength = -1.0f;
    float d = arMemberWorldLoc.GetDistanceSquared(WorldLoc);
    float m = fCombatSearchLocationScoreMaxRadius.uValue.f * fCombatSearchLocationScoreMaxRadius.uValue.f;
    if (d >= m)
        d = m;
    return fsquaredLength - d / (fCombatSearchLocationScoreRadius.uValue.f * fCombatSearchLocationScoreRadius.uValue.f);
}

void CombatSearchLocation::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    apLoadGameBuffer->LoadFormID(hActor);
    WorldLoc.LoadGame(apLoadGameBuffer);
    fTimeStamp.LoadGame(apLoadGameBuffer);
    apLoadGameBuffer->LoadData(reinterpret_cast<int *>(&eType), 4);
    apLoadGameBuffer->LoadData(&fRadius, 4);
    Flags.LoadGame(apLoadGameBuffer);
}

CombatSearchDoor::CombatSearchDoor() : ucFailedAttempts(0), bInvestigated(false), bReserved(false) {
}

void CombatCluster::Clear() {
    MemberArray.Clear();
    fHeading = FLT_MAX;
}

CombatCluster *CombatCluster::Clone() const {
    CombatCluster *pclone = new CombatCluster;
    MemberArray.CopyTo<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>(pclone->MemberArray);
    pclone->Box = Box;
    pclone->fHeading = fHeading;
    return pclone;
}

void CombatGroup::Update() {
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> writeLock(Lock);
    UpdateCounts();
    if (UpdateTimer.Check()) {
        UpdateAttackerCounts();
        UpdateTargets();
        UpdateMembers();
        UpdateClusters();
        UpdateTimer.SetTargetTime(fCombatGroupUpdateTime.uValue.f + AITimer::QTimer() - UpdateTimer.QStartTime());
    }
    UpdateStealthPoints();
    UpdateSearch();
    if (CombatStrengthTimer.QTargetTime() <= -FLT_MAX)
        UpdateCombatStrength();
    if (cCombatMusicState == -1) {
        if (CombatMusicUpdateTimer.QTargetTime() <= -FLT_MAX) {
            if (uiSearchCount <= 0)
                CombatMusicUpdateTimer.Reset(fCombatMusicGroupThreatRatioTimer.uValue.f);
        } else if (CombatMusicUpdateTimer.Check()) {
            cCombatMusicState = '\0';
            UpdateCombatStrength();
            if (fTargetCombatStrength > 0.0f) {
                float fRatio = fMemberCombatStrength / fTargetCombatStrength;
                if (fRatio > fCombatMusicGroupThreatRatioMin.uValue.f && fRatio < fCombatMusicGroupThreatRatioMax.uValue.f)
                    cCombatMusicState = 1;
            }
        }
    }
}

CombatTarget *CombatGroup::GetCombatTargetForActor(Actor *apActor) {
    if (apActor)
        return GetCombatTargetForActor(apActor->GetActorHandle());
    return 0;
}

void CombatGroup::CopyTargets(CombatGroup *apGroup) {
    apGroup->TargetArray.CopyTo(TargetArray);
}

bool CombatGroup::IsEmpty() const {
    return MemberArray.QEmpty();
}

bool CombatGroup::GetTargetLastSeenLocation(unsigned int auiIndex, BGSWorldLocation &arLastSeenLocation, float afMaxTime) const {
    const CombatTarget *pcombatTarget = GetCombatTarget(auiIndex);
    if (pcombatTarget && pcombatTarget->QLastSeenTimeStamp().ElapsedTime() < afMaxTime)
        arLastSeenLocation = pcombatTarget->QLastSeenLocation();
    else
        pcombatTarget = nullptr;
    return pcombatTarget != nullptr;
}

Actor *CombatGroup::FindMemberNearActor(Actor *apActor, float afRadius) const {
    return const_cast<CombatGroup *>(this)->FindMemberNearLocation(apActor->GetWorldLocation(), afRadius, apActor);
}

bool CombatGroup::IsFleeing() const {
    if (!uiNonFleeingMemberCount) {
        if (uiFleeingMemberCount)
            return true;
    }
    return false;
}

const CombatCluster *CombatGroup::GetMemberCluster(Actor &arMember) const {
    const CombatMember *pcombatMember = GetCombatMemberForActor(&arMember);
    if (pcombatMember)
        return pcombatMember->QCluster();
    return 0;
}

void CombatGroup::SetSearchingMember(Actor *apMember) {
    CombatGroup *pCombatGroup = this;
    if (apMember && !apMember->QRefCount()) {
        pCombatGroup->hSearchingMember = BSUntypedPointerHandle<21, 5>::hNull;
    } else {
        BSPointerHandle<Actor> hActor = BSPointerHandleManagerInterface<Actor, HandleManager>::CreateHandle(apMember);
        pCombatGroup->hSearchingMember = hActor;
    }
}

void CombatGroup::InvestigatedSearchDoor(TESObjectREFR *apDoor) {
    CombatSearchDoor *psearchDoor = GetCombatSearchDoor(apDoor);
    if (psearchDoor)
        psearchDoor->bInvestigated = true;
}

void CombatGroup::FailedToInvestigateSearchDoor(TESObjectREFR *apDoor) {
    CombatSearchDoor *psearchDoor = GetCombatSearchDoor(apDoor);
    if (psearchDoor) {
        ++psearchDoor->ucFailedAttempts;
        psearchDoor->bReserved = false;
    }
}

void CombatGroup::ReserveSearchDoor(TESObjectREFR *apDoor) {
    CombatSearchDoor *psearchDoor = GetCombatSearchDoor(apDoor);
    if (psearchDoor)
        psearchDoor->bReserved = true;
}

void CombatGroup::UnreserveSearchDoor(TESObjectREFR *apDoor) {
    CombatSearchDoor *psearchDoor = GetCombatSearchDoor(apDoor);
    if (psearchDoor)
        psearchDoor->bReserved = false;
}

ClusterMember::ClusterMember(CombatMember *apMember, const CombatCluster *apCluster, const NiPoint3 &arLocation) : pMember(apMember),
                             pCluster(apCluster), Location(arLocation) {}

CombatStrengthActorData::CombatStrengthActorData(CombatActor *apCombatActor, Actor *apActor) : pCombatActor(apCombatActor),
                                                 pActor(apActor) {
    fHealth = apActor->GetHealth();
}

void CombatGroup::ChangeMemberProcessLevel(Actor *apMember, PROCESS_TYPE aeOldLevel, PROCESS_TYPE aeNewLevel) const {
    if (!aeNewLevel)
        const_cast<CombatGroup *>(this)->AddDetectionListenerForMember(apMember);
}
