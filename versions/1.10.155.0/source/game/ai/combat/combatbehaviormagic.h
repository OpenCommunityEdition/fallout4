#pragma once
#include "game/ai/aitimer.h"
#include "game/ai/combat/combataimcontroller.h"
#include "game/ai/combat/combatbehaviorcontext.h"
#include "game/ai/combat/combatmagiccaster.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/magic/magicsystemdefs.h"

class Actor;
class ActorMagicCaster;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class CombatBehaviorContextMagic;
class CombatDebugText;
class CombatInventoryItem;
class MagicItem;
template <class T> class CombatHandlePtrProxy;

class CombatBehaviorContextMagic : public CombatBehaviorContext<CombatBehaviorContextMagic> {
protected:
    CombatBehaviorContextMagic(CombatBehaviorContextMagic & apEquippedItem);
public:
    CombatBehaviorContextMagic(CombatInventoryItem * apEquippedItem);
    CombatBehaviorContextMagic() {}
    ~CombatBehaviorContextMagic();
    bool CastSpell(bool abDualCast) const;
    bool CheckReady() const;
    bool CheckFinished() const;
    bool CheckCasting() const;
    void ReadyCast() const;
    void ReleaseCast() const;
    void StopCast() const;
    CombatHandlePtrProxy<Actor> GetTarget() const;
    MagicSystem::CastingType GetCastingType() const;
    bool CheckStartCast() const;
    bool CheckStopCast() const;
    bool CheckRange() const;
    bool CheckDetection() const;
    bool CheckAim(float afMaxAngle) const;
    float CalcCastMagicChance() const;
    float CalcDualCastMagicChance() const;
    float CalcMagicHoldTime() const;
    bool CheckDualCastSpells() const;
    bool CheckDualCastCost() const;
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
protected:
    ActorMagicCaster * pMagicCaster;  // 0x0
    MagicItem * pMagic;  // 0x8
    NiPointer<CombatMagicCaster> spCaster;  // 0x10
    NiPointer<CombatProjectileAimController> spAimController;  // 0x18
};

class CombatBehaviorCastImmediateSpell : public CombatBehaviorContextAction<CombatBehaviorContextMagic> {
public:
    CombatBehaviorCastImmediateSpell(bool abDualCast = false) : bDualCast(abDualCast) {}
    void Enter();
    void Update();
    void Exit();
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void DisplayDebugText(const CombatDebugText & arDebugText) const;
protected:
    AITimer HoldTimer;  // 0x0
    bool bDualCast;  // 0x8
};

class CombatBehaviorCastConcentrationSpell : public CombatBehaviorContextAction<CombatBehaviorContextMagic> {
public:
    CombatBehaviorCastConcentrationSpell(bool abDualCast = false) : bDualCast(abDualCast) {}
    void Enter();
    void Update();
    void Exit();
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void DisplayDebugText(const CombatDebugText & arDebugText) const;
protected:
    AITimer CheckCastTimer;  // 0x0
    bool bDualCast;  // 0x8
};

class CombatBehaviorPrepareDualCast : public CombatBehaviorContextBranch<CombatBehaviorContextMagic> {
public:
    void Enter();
    void Update();
};
