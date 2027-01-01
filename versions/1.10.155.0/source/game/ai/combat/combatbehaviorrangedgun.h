#pragma once
#include <limits.h>
#include "game/ai/actordef.h"
#include "game/ai/aitimer.h"
#include "game/ai/combat/combataimcontroller.h"
#include "game/ai/combat/combatbehaviorcontext.h"
#include "game/ai/combat/combatbehaviorflowcontrol.h"
#include "game/ai/combat/combatevents.h"
#include "game/ai/combat/combatpath.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/tesforms/character/bgsequipindex.h"
#include "shared/tesforms/objects/bgsobjectinstance.h"
#include "shared/tesforms/objects/tesobjectweap.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class CombatAnimationEvent;
class CombatBehaviorContextGun;
class CombatBehaviorGunReload;
class CombatDebugText;
class CombatInventoryItem;

class CombatBehaviorContextGun : public CombatBehaviorContext<CombatBehaviorContextGun> {
public:
    enum ATTACK_TYPE {
        FIRE,
        BURST_FIRE,
        FIRE_CHARGE,
    };
protected:
    CombatBehaviorContextGun(CombatBehaviorContextGun & apEquippedItem);
public:
    CombatBehaviorContextGun(const CombatInventoryItem * apEquippedItem);
    CombatBehaviorContextGun() : pCurrentAimController(0), Weapon(0, 0), EquipIndex(UINT_MAX) {}
    void Update();
    void Exit();
    CombatBehaviorContextGun::ATTACK_TYPE GetAttackType() const;
    GUN_STATE GetDesiredGunState() const;
    bool StartFiring();
    void StopFiring();
    bool StartCharge();
    bool CheckAmmo() const;
    bool CheckDetection() const;
    bool CheckRange() const;
    bool CheckAim() const;
    bool CheckShouldReload() const;
    bool StartSuppression();
    void StopSuppression();
    bool IsSuppressing() const;
    bool ShouldStartSuppression() const;
    bool ShouldStopSuppression() const;
    float CalcBurstFireTime() const;
    float CalcCooldownTime() const;
    float CalcFireWaitTime() const;
    float CalcFireChargeTime() const;
    float CalcSuppressiveFireTime() const;
    const BGSObjectInstanceT<TESObjectWEAP> & QWeapon() const { return Weapon; }
    BGSEquipIndex QEquipIndex() const { return EquipIndex; }
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
protected:
    AITimer TargetUpdateTimer;  // 0x0
    AITimer GunStateUpdateTimer;  // 0x8
    NiPointer<CombatProjectileAimController> spAimController;  // 0x10
    NiPointer<CombatProjectileAimController> spSuppressionAimController;  // 0x18
    CombatProjectileAimController * pCurrentAimController;  // 0x20
    BGSObjectInstanceT<TESObjectWEAP> Weapon;  // 0x28
    BGSEquipIndex EquipIndex;  // 0x38
};

class CombatBehaviorGunBurstFire : public CombatBehaviorContextAction<CombatBehaviorContextGun> {
public:
    void Enter();
    void Update();
    void Exit();
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void DisplayDebugText(const CombatDebugText & arDebugText) const;
protected:
    AITimer UpdateTimer;  // 0x0
    AITimer FireTimer;  // 0x8
    AITimer CooldownTimer;  // 0x10
};

class CombatBehaviorGunSuppressiveBurstFire : public CombatBehaviorGunBurstFire {
public:
    void Enter();
    void Exit();
};

class CombatBehaviorGunFire : public CombatBehaviorContextAction<CombatBehaviorContextGun> {
public:
    void Enter();
    void Update();
    void Exit();
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void DisplayDebugText(const CombatDebugText & arDebugText) const;
protected:
    AITimer WaitTimer;  // 0x0
};

class CombatBehaviorGunSuppressiveFire : public CombatBehaviorGunFire {
public:
    void Enter();
    void Exit();
};

class CombatBehaviorGunFireCharge : public CombatBehaviorGunFire {
public:
    void Enter();
    void Update();
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void DisplayDebugText(const CombatDebugText & arDebugText) const;
protected:
    AITimer ChargeTimer;  // 0x8
};

class CombatBehaviorGunSuppressiveFireCharge : public CombatBehaviorGunFireCharge {
public:
    void Enter();
    void Exit();
};

class CombatBehaviorGunReload : public CombatBehaviorContextAction<CombatBehaviorContextGun>, public CombatBehaviorEventSink<CombatBehaviorGunReload, CombatAnimationEvent> {
public:
    void Enter();
    void Update();
    void ProcessEvent(const CombatAnimationEvent & arEvent);
};

class CombatBehaviorGunReloadBehindCover : public CombatBehaviorGunReload {
public:
    CombatBehaviorGunReloadBehindCover() : StartLocation(NiPoint3::ZERO) {}
    void Enter();
    void Update();
    void Exit();
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void DisplayDebugText(const CombatDebugText & arDebugText) const;
protected:
    NiPointer<CombatPath> spPath;  // 0x8
    NiPoint3 StartLocation;  // 0x10
};
