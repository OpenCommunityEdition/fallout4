#include "game/ai/actor.h"
#include "game/ai/aitimer.h"
#include "game/ai/combat/combataiformulas.h"
#include "game/ai/combat/combataimcontroller.h"
#include "game/ai/combat/combatbehaviorequip.h"
#include "game/ai/combat/combatbehaviorflowcontrol.h"
#include "game/ai/combat/combatbehaviormelee.h"
#include "game/ai/combat/combatbehaviormelee.local.h"
#include "game/ai/combat/combatbehaviortree.h"
#include "game/ai/combat/combatblackboard.h"
#include "game/ai/combat/combatobject.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/ai/bgsattackdata.h"
#include "shared/misc/xgamesetting.h"

extern SettingT<GameSettingCollection> fCombatMeleeIdleTime;
extern SettingT<GameSettingCollection> fCombatMeleeIdleQuickTime;

CombatBlackboardKey<AITimeStamp> CombatLastAnimationDrivenAttackTimeStampKey("LastAnimationDrivenAttackTimeStamp");

namespace {

AutoRegisterCombatObject<CombatMeleeDebugData> registerCombatMeleeDebugData;

}  // namespace

CombatAttackData::CombatAttackData() {}

CombatAttackData::CombatAttackData(BGSAttackData *apAttackData) : pAttackData(apAttackData), AttackVector(NiPoint3::ZERO),
                                   AttackTranslation(NiPoint3::ZERO), fAttackDistance(0.0f), fAttackTime(0.0f) {}

CombatAttackData::~CombatAttackData() {}

void CombatAttackData::SetAnimationData(float afAttackTime, float afAttackDistance, const NiPoint3 &arAttackVector,
                                        const NiPoint3 &arAttackTranslation) {
    fAttackTime = afAttackTime;
    fAttackDistance = afAttackDistance;
    AttackVector = arAttackVector;
    AttackTranslation = arAttackTranslation;
}

void CombatAttackData::Executed() {
    RecoveryTimer.Reset(pAttackData->QRecoveryTime());
}

bool CombatAttackData::IsDirectionalAttack() const {
    return 0.0f != pAttackData->QAttackAngle();
}

bool CombatAttackData::IsValid() const {
    return 0.0f < fAttackTime && 0.0f < pAttackData->QAttackChance();
}

void CombatAttackData::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    RecoveryTimer.SaveGame(apSaveGameBuffer);
}

void CombatAttackData::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    RecoveryTimer.LoadGame(apLoadGameBuffer);
}

CombatBehaviorTreeMelee::CombatBehaviorTreeMelee() : CombatBehaviorTree("Melee") {}

void CombatBehaviorTreeMelee::Initialize() {
    CreateTree(
        AddNode("Melee Context",
            CreateContext<CombatBehaviorContextMelee>(CreateExpression<CombatBehaviorEquipContext>(&CombatBehaviorEquipContext::QEquippedItem),
                CombatBehaviorContextMelee::NORMAL_ATTACK))[
            AddNode("Attack Repeat", CreateObject<CombatBehaviorRepeat>())[
                AddNode("Attack Selector", CreateObject<CombatBehaviorFallbackSelector<NextChildSelector>>())[
                    AddRandomNode("Special Attack",
                        CreateExpression(CombatAIFormulas::CalcSpecialAttackChance, Attacker),
                        CreateObject<CombatBehaviorSpecialAttack>()),
                    AddRandomNode("Attack",
                        CreateExpression(CombatAIFormulas::CalcMeleeAttackChance, Attacker, Target),
                        CreateObject<CombatBehaviorAttack>()),
                    AddRandomNode("RetargetAttack",
                        CreateExpression(CombatAIFormulas::CalcMeleeRetargetAttackChance, Attacker),
                        CreateObject<CombatBehaviorRetargetAttack>()),
                    AddConditionalSelectorNode("Attack Idle",
                        CreateExpression<Actor>(&Actor::CanMeleeAttack),
                        CreateObject<CombatBehaviorIdle>(fCombatMeleeIdleTime.Float())),
                    AddNode("Attack Idle Quick", CreateObject<CombatBehaviorIdle>(fCombatMeleeIdleQuickTime.Float()))
                ]
            ]
        ]);
}

CombatBehaviorTreeMelee MeleeTree;

CombatBehaviorContextMelee::~CombatBehaviorContextMelee() {
}

void CombatBehaviorContextMelee::Enter() {
    GatherAttackData();
}
