#pragma once
#include <limits.h>
#include "game/ai/aitimer.h"
#include "game/ai/combat/combataimcontroller.h"
#include "game/ai/combat/combatbehaviorcontext.h"
#include "game/ai/combat/combatbehaviorflowcontrol.h"
#include "game/ai/combat/combatevents.h"
#include "game/ai/combat/combattacticalutilities.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/tesforms/character/bgsequipindex.h"
#include "shared/tesforms/objects/bgsobjectinstance.h"
#include "shared/tesforms/objects/tesobjectweap.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class CombatBehaviorContextGrenade;
class CombatInventoryItem;
class CombatSuppressiveFireRequest;

class CombatBehaviorContextGrenade : public CombatBehaviorContext<CombatBehaviorContextGrenade>, public CombatBehaviorEventSink<CombatBehaviorContextGrenade, CombatSuppressiveFireRequest> {
protected:
    CombatBehaviorContextGrenade(CombatBehaviorContextGrenade & apEquippedItem);
public:
    CombatBehaviorContextGrenade(const CombatInventoryItem * apEquippedItem);
    CombatBehaviorContextGrenade() : Weapon(0, 0), EquipIndex(UINT_MAX) {}
    bool StartThrow();
    void FinishThrow();
    bool CheckShouldThrow() const;
    bool CheckDetection() const;
    bool CheckRange() const;
    bool CheckAim() const;
    float CalcThrowChance() const;
    AITimeStamp QLastThrowTimeStamp() const { return fLastThrowTimeStamp; }
    BGSEquipIndex QEquipIndex() const { return EquipIndex; }
    const NiPointer<CombatProjectileAimController> & QAimController() const { return spAimController; }
    float QExplosionRadius() const { return fExplosionRadius; }
    void ProcessEvent(CombatSuppressiveFireRequest & arRequest);
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
protected:
    NiPointer<CombatProjectileAimController> spAimController;  // 0x8
    BGSObjectInstanceT<TESObjectWEAP> Weapon;  // 0x10
    BGSEquipIndex EquipIndex;  // 0x20
    float fExplosionRadius;  // 0x24
    AITimeStamp fLastThrowTimeStamp;  // 0x28
};

class CombatBehaviorGrenadeThrow : public CombatBehaviorContextAction<CombatBehaviorContextGrenade> {
public:
    void Enter();
    void Update();
    void Exit();
};

class CombatBehaviorGrenadeFlushTarget : public CombatBehaviorGrenadeThrow {
public:
    void Enter();
};

class CombatBehaviorGrenadeThrowAtGroup : public CombatBehaviorGrenadeThrow {
public:
    void Enter();
};
