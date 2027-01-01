#pragma once
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bstarray.h"
#include "bsmain/bspointerhandle.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/aitimer.h"
#include "game/ai/combat/combataimcontroller.h"
#include "game/ai/combat/combatbehaviorcontext.h"
#include "game/ai/combat/combatbehaviorflowcontrol.h"
#include "game/ai/combat/combatevents.h"
#include "game/ai/combat/combatobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/tesforms/character/bgsequipindex.h"
#include "shared/tesforms/objects/bgsobjectinstance.h"
#ifdef BETAVERSION
class CombatMeleeDebugData;
#endif

class Actor;
class BGSAttackData;
class BGSLoadFormBuffer;
class BGSLoadGameBuffer;
class BGSSaveFormBuffer;
class BGSSaveGameBuffer;
class BSFixedString;
class BSTArrayHeapAllocator;
class CombatAttackData;
class CombatBehaviorAttack;
class CombatBehaviorContextMelee;
class CombatDebugText;
class CombatInventoryItem;
class CombatMotionStateChangeEvent;
template <int T, int U> class BSUntypedPointerHandle;

class CombatAttackData {
public:
    CombatAttackData(BGSAttackData * apAttackData);
    CombatAttackData();
    ~CombatAttackData();
    BGSAttackData * QAttackData() const { return pAttackData; }
    const NiPoint3 & QAttackVector() const { return AttackVector; }
    const NiPoint3 & QAttackTranslation() const { return AttackTranslation; }
    float QAttackDistance() const { return fAttackDistance; }
    float QAttackTime() const { return fAttackTime; }
    bool QMotionDriven() const { return fAttackDistance < 0.0f; }
    bool IsDirectionalAttack() const;
    bool IsValid() const;
    void SetAnimationData(float afAttackTime, float afAttackDistance, const NiPoint3 & arAttackVector, const NiPoint3 & arAttackTranslation);
    bool Check() const { return fAttackTime > 0.0f && RecoveryTimer.Check(); }
    void Executed();
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
protected:
    BGSAttackData * pAttackData;  // 0x0
    NiPoint3 AttackVector;  // 0x8
    NiPoint3 AttackTranslation;  // 0x14
    float fAttackDistance;  // 0x20
    float fAttackTime;  // 0x24
    AITimer RecoveryTimer;  // 0x28
};

enum MELEE_ATTACK_RESULT {
    MELEE_ATTACK_NONE,
    MELEE_ATTACK_CHECK_FAILED,
    MELEE_ATTACK_TOO_LONG,
    MELEE_ATTACK_NO_STAMINA,
    MELEE_ATTACK_ZERO_CHANCE,
    MELEE_ATTACK_RANDOM_CHANCE_INVALID,
    MELEE_ATTACK_LIMB_CRIPPLED,
    MELEE_ATTACK_INITIAL_STRIKE_ANGLE_INVALID,
    MELEE_ATTACK_TOO_FAR,
    MELEE_ATTACK_END_LOCATION_INVALID,
    MELEE_ATTACK_STRAIGHT_PATH_INVALID,
    MELEE_ATTACK_REACH_INVALID,
    MELEE_ATTACK_STRIKE_ANGLE_INVALID,
    MELEE_ATTACK_LOS_INVALID,
    MELEE_ATTACK_ANIMATION_FAILED,
    MELEE_ATTACK_SUCCESS,
    MELEE_ATTACK_HIT,
    MELEE_ATTACK_MISS,
    MELEE_ATTACK_DODGED,
    MELEE_ATTACK_RESULT_COUNT,
};

class CombatBehaviorContextMelee : public CombatBehaviorContext<CombatBehaviorContextMelee> {
public:
    enum ATTACK_TYPE {
        NORMAL_ATTACK,
        BASH_ATTACK,
    };
    CombatBehaviorContextMelee(const CombatInventoryItem * apEquippedItem, CombatBehaviorContextMelee::ATTACK_TYPE aeType);
    CombatBehaviorContextMelee();
    ~CombatBehaviorContextMelee();
    void Enter();
    const CombatAttackData * StartAttack(Actor & arAttacker, Actor & arTarget);
    const CombatAttackData * StartChargeAttack(Actor & arAttacker, Actor & arTarget);
    bool CheckAttack(Actor & arAttacker, Actor & arTarget, const CombatAttackData & arAttackData);
    bool CheckLimbCrippled(const CombatAttackData & arAttackData) const;
    bool CheckAttackRange() const;
    void FinishedAttack(const CombatAttackData * apAttackData);
    bool CanSpecialAttack() const { return eType == NORMAL_ATTACK; }
    CombatBehaviorContextMelee::ATTACK_TYPE QAttackType() const;
    const BGSObjectInstance & QEquippedItem() const { return Item; }
    BGSEquipIndex QEquipIndex() const { return EquipIndex; }
    const CombatAttackData * GetAttackData(const BSFixedString & arEvent) const;
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
protected:
    void GatherAttackData();
    void CalculateAnimationData();
    BSTArray<CombatAttackData, BSTArrayHeapAllocator> AttackDataArray;  // 0x0
    BSTArray<CombatAttackData, BSTArrayHeapAllocator> ChargeAttackDataArray;  // 0x18
    CombatBehaviorContextMelee::ATTACK_TYPE eType;  // 0x30
    float fReach;  // 0x34
    float fMinAttackDistance;  // 0x38
    float fMaxAttackDistance;  // 0x3c
    float fSpeedMult;  // 0x40
    SubgraphIdentifier CurrentEquipmentSet;  // 0x48
    BGSObjectInstance Item;  // 0x50
    BGSEquipIndex EquipIndex;  // 0x60
    NiPointer<CombatMeleeAimController> spAimController;  // 0x68
#ifdef BETAVERSION
    NiPointer<CombatMeleeDebugData> spDebugData;  // 0x70
#endif
};

class CombatBehaviorAttack : public CombatBehaviorContextAction<CombatBehaviorContextMelee>, public CombatBehaviorEventSink<CombatBehaviorAttack, CombatMotionStateChangeEvent> {
public:
    CombatBehaviorAttack() : pAttackData(0) {}
    void Enter();
    void Update();
    void Exit();
    void ProcessEvent(const CombatMotionStateChangeEvent & arEvent);
    void DisplayDebugText(const CombatDebugText & arDebugText) const;
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
protected:
    const CombatAttackData * pAttackData;  // 0x8
    AITimer Timer;  // 0x10
};

class CombatBehaviorSpecialAttack : public CombatBehaviorContextAction<CombatBehaviorContextMelee> {
public:
    void Enter();
    void Update();
};

class CombatBehaviorRetargetAttack : public CombatBehaviorAttack {
public:
    void Enter();
};

class CombatMeleeDebugData : public CombatObject {
public:
    struct AttackData {
        AttackData(const BSFixedString & arAttackName, const NiPoint3 & arLocation1, const NiPoint3 & arLocation2, const NiPoint3 & arRotation, float afDistance, MELEE_ATTACK_RESULT aeResult) :
            AttackName(arAttackName),
            Rotation(arRotation),
            fDistance(afDistance),
            eResult(aeResult) {
            LocationArray[0] = arLocation1;
            LocationArray[1] = arLocation2;
        }
        AttackData() {}
        BSFixedString AttackName;  // 0x0
        NiPoint3 LocationArray[2];  // 0x8
        NiPoint3 Rotation;  // 0x20
        float fDistance;  // 0x2c
        MELEE_ATTACK_RESULT eResult;  // 0x30
    };
    CombatMeleeDebugData(Actor * apAttacker, Actor * apTarget);
    CombatMeleeDebugData() {}
    virtual void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
    virtual unsigned int GetObjectType() const { return GetClassType(); }
    static unsigned int GetClassType() {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatMeleeDebugData");
        return uiclassType;
    }

#ifdef BETAVERSION
    void AddResult(const CombatMeleeDebugData::AttackData &arAttackData) { ResultArray.Add(arAttackData); }
    void AddResult(const CombatAttackData &arAttackData, MELEE_ATTACK_RESULT aeResult);
    void AddResult(const CombatAttackData &arAttackData, MELEE_ATTACK_RESULT aeResult, const NiPoint3 &arAttackEndLocation,
                   const NiPoint3 &arAnticipatedAttackerLocation, const NiPoint3 &arAnticipatedAttackerRotation,
                   const NiPoint3 &arAnticipatedTargetLocation, float afMaxDistance, float afReach);

    unsigned int QAttackCount() const { return ResultArray.QSize(); }
    BSPointerHandle<Actor> QTarget() const { return hTarget; }
    const NiPoint3 &QAttackerLocation() const { return AttackerLocation; }
    const NiPoint3 QAttackerRotation() const { return AttackerRotation; }
    const NiPoint3 &QTargetLocation() const { return TargetLocation; }
#endif

protected:
    NiPoint3 AttackerLocation;  // 0x10
    NiPoint3 AttackerRotation;  // 0x1c
    NiPoint3 TargetLocation;  // 0x28
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTarget;  // 0x34
    BSTArray<CombatMeleeDebugData::AttackData, BSTArrayHeapAllocator> ResultArray;  // 0x38
#ifdef BETAVERSION
public:
    const CombatMeleeDebugData::AttackData &QAttackData(unsigned int auiIndex) const;
#endif
};
