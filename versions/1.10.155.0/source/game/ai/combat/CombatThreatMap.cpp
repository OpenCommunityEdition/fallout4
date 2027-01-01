#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "game/ai/actor.h"
#include "game/ai/aitimer.h"
#include "game/ai/combat/combatdefs.h"
#include "game/ai/combat/combatobject.h"
#include "game/ai/combat/combatthreatmap.h"
#include "game/ai/combat/combatthreatmap.local.h"
#include "game/ai/combat/projectile.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formulas/combatformulas.h"
#include "shared/misc/handlemanager.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/objects/bgsexplosion.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/tesforms/world/tesobjectrefr.h"

extern SettingT<GameSettingCollection> fCombatThreatExplosionMinimumDamage;
extern SettingT<GameSettingCollection> fCombatThreatExplosionMinimumRadius;

SettingT<INISettingCollection> bDebugCombatThreats("bDebugCombatThreats:Combat", false);

namespace {

AutoRegisterCombatObject<CombatThreatExplosion> registerCombatThreatExplosion;
AutoRegisterCombatObject<CombatThreatProjectile> registerCombatThreatProjectile;
AutoRegisterCombatObject<CombatThreatLOF> registerCombatThreatLOF;
AutoRegisterCombatObject<CombatThreatMelee> registerCombatThreatMelee;

}  // namespace

CombatThreatData::CombatThreatData(unsigned int auiThreatType, TESObjectREFR *apThreat, float afDamage, float afRadius, float afStartTime,
                                   float afEndTime, float afLength, float afHeight, float afAngle, float afGravity,
                                   unsigned int auiFlags) : uiThreatType(auiThreatType), pThreat(apThreat), fDamage(afDamage),
                                   fRadius(afRadius), fStartTime(afStartTime), fEndTime(afEndTime), fLength(afLength), fHeight(afHeight),
                                   fAngle(afAngle), fGravity(afGravity), uiFlags(auiFlags) {}

bool CombatThreat::Update() {
    bool bremove = false;
    NiPointer<TESObjectREFR> spthreat;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hThreatRef, spthreat);
    if (CheckValid(spthreat)) {
        CalculateLocationData(spthreat);
        UpdateCachedLinearVelocity(spthreat);
    } else if (CheckExpired())
        bremove = true;
    return bremove;
}

bool CombatThreat::CheckVelocityDirection(const NiPoint3 &arLocation) const {
    return (arLocation - ThreatLocation) * CachedLinearVelocity >= 0.0f;
}

bool CombatThreat::CheckValid(TESObjectREFR *apThreat) const {
    if (apThreat) {
        TESObjectCELL *inner = apThreat->GetParentCell();
        if (inner && inner->GetAttached()) {
            if (AITimer::QTimer() < fEndTimeStamp)
                return true;
        }
    }
    return false;
}

bool CombatThreat::CheckExpired() {
    return true;
}

void CombatThreat::CalculateLocationData(const TESObjectREFR *apThreat) {
    ThreatLocation = apThreat->GetLocationOnReference();
    ThreatAngle = apThreat->GetAngleOnReference();
}

float CombatThreat::GetThreatHeading() const {
    if (0.0f < fLength)
        return ThreatAngle.z;
    return CachedLinearVelocity.GetZAngleFromVector();
}

void CombatThreat::SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const {
    apSaveGameBuffer->SaveFormID(iThreatID, 0);
    apSaveGameBuffer->SaveFormID(hThreatRef, 0);
    apSaveGameBuffer->SaveData(&fRadius, sizeof(fRadius), 0);
    fStartTimeStamp.SaveGame(apSaveGameBuffer);
    fEndTimeStamp.SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveData(&fDamage, sizeof(fDamage), 0);
    apSaveGameBuffer->SaveData(&ThreatLocation, sizeof(ThreatLocation), 0);
    apSaveGameBuffer->SaveData(&ThreatAngle, sizeof(ThreatAngle), 0);
    apSaveGameBuffer->SaveData(&fLength, sizeof(fLength), 0);
    apSaveGameBuffer->SaveData(&fHeight, sizeof(fHeight), 0);
    apSaveGameBuffer->SaveData(&fAngle, sizeof(fAngle), 0);
    apSaveGameBuffer->SaveData(&fGravity, sizeof(fGravity), 0);
    apSaveGameBuffer->SaveData(&CachedLinearVelocity, sizeof(CachedLinearVelocity), 0);
    apSaveGameBuffer->SaveFormID(hOwner, 0);
    apSaveGameBuffer->SaveFormID(hTarget, 0);
    Flags.SaveGame(apSaveGameBuffer);
}

void CombatThreat::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    apLoadGameBuffer->LoadFormID(iThreatID);
    apLoadGameBuffer->LoadFormID(hThreatRef);
    apLoadGameBuffer->LoadData(&fRadius, 4);
    fStartTimeStamp.LoadGame(apLoadGameBuffer);
    fEndTimeStamp.LoadGame(apLoadGameBuffer);
    apLoadGameBuffer->LoadData(&fDamage, 4);
    apLoadGameBuffer->LoadData(&ThreatLocation, 12);
    apLoadGameBuffer->LoadData(&ThreatAngle, 12);
    apLoadGameBuffer->LoadData(&fLength, 4);
    apLoadGameBuffer->LoadData(&fHeight, 4);
    apLoadGameBuffer->LoadData(&fAngle, 4);
    apLoadGameBuffer->LoadData(&fGravity, 4);
    apLoadGameBuffer->LoadData(&CachedLinearVelocity, 12);
    apLoadGameBuffer->LoadFormID(hOwner);
    apLoadGameBuffer->LoadFormID(hTarget);
    Flags.LoadGame(apLoadGameBuffer);
}

bool CombatThreatMelee::CheckValid(TESObjectREFR *apThreat) const {
    if (apThreat) {
        TESObjectCELL *sub = apThreat->GetParentCell();
        if (sub) {
            if (sub->GetAttached()) {
                if (AITimer::QTimer() < fEndTimeStamp)
                    return apThreat->IsActor()->IsStartingMeleeAttack();
            }
        }
    }
    return false;
}

int SortThreatFunctor::operator()(const NiPointer<CombatThreat> &spThreat1, const NiPointer<CombatThreat> &spThreat2) const {
    return spThreat1->QDamage() > spThreat2->QDamage() ? -1 : 1;
}

float CombatThreatMap::CalculateExplosionThreatRadius(BGSExplosion *apExplosion) const {
    float fdamage = apExplosion->GetDamage();
    float fradius = fCombatThreatExplosionMinimumDamage.uValue.f;
    if (fdamage <= fradius)
        return -1.0f;
    float fValue = CombatFormulas::CalcExplosionDamageDistance(apExplosion->GetInnerRadius(), apExplosion->GetOuterRadius(), fdamage,
        fradius);
    if (fValue > fCombatThreatExplosionMinimumRadius.uValue.f)
        return fValue;
    return -1.0f;
}
