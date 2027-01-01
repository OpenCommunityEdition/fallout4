#include "game/ai/actor.h"
#include "game/ai/actorstate.h"
#include "game/ai/aitimer.h"
#include "game/ai/combat/combatbehavior.h"
#include "game/ai/combat/combatbehaviorflowcontrol.h"
#include "game/ai/combat/combatbehaviormisc.h"
#include "game/ai/combat/combatbehaviormovementtree.local.h"
#include "game/ai/combat/combatbehaviorresource.h"
#include "game/ai/combat/combatbehaviortree.h"
#include "game/ai/combat/combatblackboard.h"
#include "game/ai/combat/combatcontroller.h"
#include "game/ai/combat/combatinventory.h"
#include "game/ai/combat/combatstate.h"
#include "shared/misc/xgamesetting.h"

extern SettingT<GameSettingCollection> fCombatInitialMovementDelayTime;
bool IsEquippingItem(Actor *apActor);
bool HasInvalidLocation(Actor *apActor);
bool CheckShouldSearch(Actor *apActor);
extern SettingT<GameSettingCollection> fCombatRangedDistance;

BSFixedString CombatMovementResource("Movement");
CombatBlackboardKey<AITimeStamp> CombatOffNavmeshTimeStampKey("CombatOffNavmeshTimeStamp");

CombatBehaviorTreeMovement::CombatBehaviorTreeMovement() : CombatBehaviorTree("Movement") {}

void CombatBehaviorTreeMovement::Initialize() {
    CreateTree(
        AddNode("Movement Sequence", CreateObject<CombatBehaviorSequence>())[
            AddNode("Initial Movement Delay",
                CreateObject<CombatBehaviorIdle>(CreateExpression(GetGameSettingValue<float>, &fCombatInitialMovementDelayTime))),
            AddValueNode("Wait for Equip", !CreateExpression(IsEquippingItem, Attacker), CreateObject<CombatBehaviorWaitForCondition>()),
            AddNode("Movement Parallel", CreateObject<CombatBehaviorParallel>())[
                AddNode("Check Unreachable Target Link", CreateLink("CheckUnreachableTarget")),
                AddNode("Movement Request Link", CreateLink("MovementRequest")),
                AddNode("Acquire Object Link", CreateLink("AcquireObject")),
                AddNode("Acquire Movement Resource",
                    CreateObject<CombatBehaviorAcquireResource>(CombatMovementResource, CombatBehaviorResource::MEDIUM))[
                    AddNode("Movement Repeat", CreateObject<CombatBehaviorRepeat>())[
                        AddNode("!Movement Selector", CreateObject<CombatBehaviorDynamicSelector<ConditionalChildSelector>>(0.25f))[
                            AddValueNode("Cannot Move ",
                                !CreateExpression<Actor>(&Actor::CanMove),
                                CreateObject<CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorTrackTarget>>(10000.0f)),
                            AddValueNode("Flight Link",
                                CreateExpression<Actor>(&Actor::CanFly) ||
                                    (CreateExpression<Actor>(&ActorState::GetFlyState) != FLY_STATE_NONE),
                                CreateLink("Flight")),
                            AddValueNode("Find Valid Location Link",
                                CreateExpression(HasInvalidLocation, Attacker),
                                CreateLink("FindValidLocation")),
                            AddValueNode("Return to Combat Area Link",
                                !CreateExpression<CombatController>(&CombatController::CheckCombatArea, Attacker),
                                CreateLink("ReturnToCombatArea")),
                            AddValueNode("Flee Link",
                                CreateExpression<CombatState>(&CombatState::CheckShouldFlee) ||
                                    CreateExpression<Actor>(&Actor::IsInBleedout),
                                CreateLink("Flee")),
                            AddValueNode("Hide Link", CreateExpression<CombatState>(&CombatState::CheckShouldHide), CreateLink("Hide")),
                            AddValueNode("Search Link", CreateExpression(CheckShouldSearch, Attacker), CreateLink("Search")),
                            AddValueNode("Ranged Movement Link",
                                CreateExpression<CombatInventory>(&CombatInventory::QRawMaxRange) > fCombatRangedDistance.Float(),
                                CreateLink("RangedMovement")),
                            AddValueNode("Close Movement Link", 1, CreateLink("CloseMovement"))
                        ]
                    ]
                ],
                AddNode("Avoid Threat Link", CreateLink("AvoidThreat"))
            ]
        ]);
}

CombatBehaviorTreeMovement MovementTree;
